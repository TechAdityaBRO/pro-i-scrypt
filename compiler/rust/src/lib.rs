//! Pro I Scrypt's small runtime core.
//!
//! This crate owns backend-neutral policy and shared runtime data. Language
//! front ends and IR implementations belong to the Blood and Rattle layers;
//! GPU kernel compilation is delegated to the optional Triton backend.

use std::fmt;

/// A half-open byte range in one source file: [start, end).
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct SourceSpan {
    start: usize,
    end: usize,
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum SpanError {
    Reversed { start: usize, end: usize },
    OutOfBounds { end: usize, source_len: usize },
}

impl fmt::Display for SpanError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::Reversed { start, end } => {
                write!(f, "span start {start} exceeds end {end}")
            }
            Self::OutOfBounds { end, source_len } => {
                write!(f, "span end {end} exceeds source length {source_len}")
            }
        }
    }
}

impl std::error::Error for SpanError {}

impl SourceSpan {
    /// Construct a span after validating it against the source byte length.
    pub fn new(start: usize, end: usize, source_len: usize) -> Result<Self, SpanError> {
        if start > end {
            return Err(SpanError::Reversed { start, end });
        }
        if end > source_len {
            return Err(SpanError::OutOfBounds { end, source_len });
        }
        Ok(Self { start, end })
    }

    pub fn start(self) -> usize {
        self.start
    }

    pub fn end(self) -> usize {
        self.end
    }

    pub fn len(self) -> usize {
        self.end - self.start
    }

    pub fn is_empty(self) -> bool {
        self.start == self.end
    }
}

#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum Severity {
    Error,
    Warning,
    Note,
}

/// A structured diagnostic. Rendering is owned by the host CLI.
#[derive(Clone, Debug, Eq, PartialEq)]
pub struct Diagnostic {
    pub severity: Severity,
    pub code: String,
    pub message: String,
    pub span: Option<SourceSpan>,
}

impl Diagnostic {
    pub fn new(
        severity: Severity,
        code: impl Into<String>,
        message: impl Into<String>,
        span: Option<SourceSpan>,
    ) -> Self {
        Self {
            severity,
            code: code.into(),
            message: message.into(),
            span,
        }
    }

    pub fn error(
        code: impl Into<String>,
        message: impl Into<String>,
        span: Option<SourceSpan>,
    ) -> Self {
        Self::new(Severity::Error, code, message, span)
    }
}

/// Execution destination selected by the runtime core.
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub enum ComputeBackend {
    Cpu,
    TritonGpu,
}

/// Runtime facts supplied by device discovery; no GPU is assumed to exist.
#[derive(Clone, Copy, Debug, Eq, PartialEq)]
pub struct ComputeCapabilities {
    pub triton_available: bool,
    pub gpu_available: bool,
    /// Minimum element count at which dispatch may consider GPU execution.
    pub min_gpu_elements: usize,
}

/// Conservative dispatch: use CPU for empty/small work or unavailable devices.
pub fn select_compute_backend(
    elements: usize,
    capabilities: ComputeCapabilities,
) -> ComputeBackend {
    if elements > 0
        && elements >= capabilities.min_gpu_elements
        && capabilities.triton_available
        && capabilities.gpu_available
    {
        ComputeBackend::TritonGpu
    } else {
        ComputeBackend::Cpu
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn accepts_normal_and_empty_half_open_spans() {
        let normal = SourceSpan::new(2, 5, 8).unwrap();
        assert_eq!((normal.start(), normal.end(), normal.len()), (2, 5, 3));
        let empty = SourceSpan::new(4, 4, 8).unwrap();
        assert!(empty.is_empty());
    }

    #[test]
    fn rejects_reversed_span() {
        assert_eq!(
            SourceSpan::new(5, 2, 8),
            Err(SpanError::Reversed { start: 5, end: 2 })
        );
    }

    #[test]
    fn rejects_span_past_source_end() {
        assert_eq!(
            SourceSpan::new(2, 9, 8),
            Err(SpanError::OutOfBounds {
                end: 9,
                source_len: 8
            })
        );
    }

    #[test]
    fn diagnostic_keeps_code_message_and_location() {
        let span = SourceSpan::new(1, 3, 4).unwrap();
        let diagnostic = Diagnostic::error("E0001", "unexpected token", Some(span));
        assert_eq!(diagnostic.severity, Severity::Error);
        assert_eq!(diagnostic.code, "E0001");
        assert_eq!(diagnostic.message, "unexpected token");
        assert_eq!(diagnostic.span, Some(span));
    }

    fn gpu_caps() -> ComputeCapabilities {
        ComputeCapabilities {
            triton_available: true,
            gpu_available: true,
            min_gpu_elements: 4096,
        }
    }

    #[test]
    fn empty_and_small_work_stay_on_cpu() {
        assert_eq!(select_compute_backend(0, gpu_caps()), ComputeBackend::Cpu);
        assert_eq!(
            select_compute_backend(4095, gpu_caps()),
            ComputeBackend::Cpu
        );
    }

    #[test]
    fn large_work_uses_triton_only_when_both_gpu_and_triton_exist() {
        assert_eq!(
            select_compute_backend(4096, gpu_caps()),
            ComputeBackend::TritonGpu
        );
        let no_gpu = ComputeCapabilities {
            gpu_available: false,
            ..gpu_caps()
        };
        assert_eq!(select_compute_backend(9000, no_gpu), ComputeBackend::Cpu);
        let no_triton = ComputeCapabilities {
            triton_available: false,
            ..gpu_caps()
        };
        assert_eq!(select_compute_backend(9000, no_triton), ComputeBackend::Cpu);
    }
}
