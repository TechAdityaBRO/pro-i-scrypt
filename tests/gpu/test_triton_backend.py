import unittest

from tools.triton.proisc_triton import (
    validate_block_size,
    validate_vector_shapes,
)


class TritonBackendValidationTests(unittest.TestCase):
    def test_equal_shapes_are_accepted(self):
        validate_vector_shapes((16, 32), (16, 32))

    def test_shape_mismatch_is_rejected(self):
        with self.assertRaises(ValueError):
            validate_vector_shapes((16, 32), (16, 31))

    def test_power_of_two_block_sizes_are_accepted(self):
        for size in (1, 128, 256, 1024, 2048):
            validate_block_size(size)

    def test_invalid_block_sizes_are_rejected(self):
        for size in (0, -1, 3, 1000):
            with self.subTest(size=size):
                with self.assertRaises(ValueError):
                    validate_block_size(size)


if __name__ == "__main__":
    unittest.main()
