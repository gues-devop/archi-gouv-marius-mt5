# 0007 — Use libjpeg-turbo for JPEG Encoding

## Context

The preview tool accepts JPEG files, so the renderer needs a way to encode its
RGB images as JPEG.

Alternatives considered:

- **libjpeg-turbo** — a maintained, widely deployed implementation of the
  standard libjpeg API, available through CMake's `FindJPEG` module.
- **stb_image_write** — a convenient single-header writer, but adds a separate
  vendored/fetched header and does not provide the standard JPEG API used by
  other tools.
- **OpenCV** — can encode JPEG, but brings a much larger dependency than this
  small renderer needs.

## Decision

Use libjpeg-turbo through its compatible libjpeg API. Require it with
`find_package(JPEG)` and link the JPEG saver to `JPEG::JPEG`. Add its
development package to the Dev Container so the same build works in the
project's standard environment.

## Status

Proposed

## Consequences

**Positive:**

- Produces standard JPEG files from the renderer's existing RGB pixel data.
- CMake's `FindJPEG` keeps the build configuration portable across platforms
  with a compatible libjpeg implementation.
- The saver can be tested by decoding its output with the same standard API.

**Negative:**

- Native builds need libjpeg-turbo development files or a compatible JPEG
  library installed.
- JPEG is lossy, so decoded pixel values are not expected to match exactly.
