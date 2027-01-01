"""Optional Triton GPU kernels for Pro I Scrypt.

The module imports cleanly on CPU-only machines. PyTorch remains usable when
Triton is absent; GPU kernel execution is strictly optional.
"""

from __future__ import annotations


def validate_vector_shapes(x_shape: tuple[int, ...], y_shape: tuple[int, ...]) -> None:
    """Reject shape mismatches before dispatching to either CPU or GPU."""
    if tuple(x_shape) != tuple(y_shape):
        raise ValueError(f"vector shapes differ: {tuple(x_shape)} != {tuple(y_shape)}")


def validate_block_size(block_size: int) -> None:
    """Triton launch blocks must be a positive power of two."""
    if block_size <= 0 or (block_size & (block_size - 1)) != 0:
        raise ValueError("block_size must be a positive power of two")


try:
    import torch
except ImportError:
    torch = None

try:
    import triton
    import triton.language as tl
except ImportError:
    triton = None
    tl = None

_vector_add_kernel = None
if torch is not None and triton is not None:
    @triton.jit
    def _vector_add_kernel(
        x_ptr,
        y_ptr,
        out_ptr,
        element_count,
        BLOCK_SIZE: tl.constexpr,
    ):
        offsets = tl.program_id(0) * BLOCK_SIZE + tl.arange(0, BLOCK_SIZE)
        mask = offsets < element_count
        x = tl.load(x_ptr + offsets, mask=mask, other=0)
        y = tl.load(y_ptr + offsets, mask=mask, other=0)
        tl.store(out_ptr + offsets, x + y, mask=mask)


def is_available() -> bool:
    """Return true only when Triton and a compatible GPU runtime are available."""
    return (
        torch is not None
        and triton is not None
        and torch.cuda.is_available()
    )


def vector_add(x, y, *, min_gpu_elements: int = 4096, block_size: int = 1024):
    """Add equal-shaped tensors, preferring Triton for sufficiently large GPU work.

    CPU tensors and small workloads use PyTorch's regular addition. If Triton
    is missing or the dtype is not supported by this kernel, PyTorch is used.
    """
    if torch is None:
        raise RuntimeError("vector_add requires PyTorch; install a compatible PyTorch build")

    if not isinstance(x, torch.Tensor) or not isinstance(y, torch.Tensor):
        raise TypeError("x and y must be PyTorch tensors")

    validate_vector_shapes(tuple(x.shape), tuple(y.shape))
    validate_block_size(block_size)

    if x.device != y.device:
        raise ValueError("x and y must be on the same device")
    if x.dtype != y.dtype:
        raise TypeError("x and y must have the same dtype")
    if min_gpu_elements < 0:
        raise ValueError("min_gpu_elements cannot be negative")

    if x.numel() == 0:
        return torch.empty_like(x)

    use_triton = (
        x.is_cuda
        and is_available()
        and x.numel() >= min_gpu_elements
        and x.dtype in (torch.float16, torch.float32, torch.bfloat16)
    )
    if not use_triton:
        return x + y

    output = torch.empty_like(x)
    element_count = x.numel()
    grid = (triton.cdiv(element_count, block_size),)
    _vector_add_kernel[grid](
        x,
        y,
        output,
        element_count,
        BLOCK_SIZE=block_size,
    )
    return output
