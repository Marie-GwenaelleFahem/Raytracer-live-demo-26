# ADR 0005 — Use stb_image_write for JPEG output

## Context

The client wants the renderer to save images as JPEG, because the preview tool only opens JPEG files. The project already saves PNG using LodePNG, a single-file header-only library fetched via CMake `FetchContent`. A new library is needed to write JPEG.

Alternatives considered:

- **libjpeg** (Independent JPEG Group): The original reference implementation. Well-tested C API, available as a system package (`libjpeg-dev`). Requires installing an apt package in the dev container, changing `devcontainer.json`, and writing a `find_package` recipe — changes that ripple across the whole toolchain setup.

- **libjpeg-turbo**: A SIMD-accelerated drop-in replacement for libjpeg. Faster, but the same integration effort. Provides a higher-level `TurboJPEG` API, which is not needed here — quality and speed are not bottlenecks for a student renderer.

- **stb_image_write (nothings/stb)**: A single-header public-domain library by Sean Barrett. Writes JPEG via `stbi_write_jpg(path, w, h, channels, data, quality)`. Same single-file philosophy as LodePNG. Fetched via CMake `FetchContent` without touching the dev container. The same repository contains `stb_image.h`, which the test suite uses to read the file back and verify round-trip correctness.

- **TinyJPEG (serge-rgb/tinyJPEG)**: Another single-header JPEG encoder. Less widely adopted and not paired with a decoder, making read-back tests harder.

## Decision

Use **stb_image_write** from the `nothings/stb` repository, fetched via CMake `FetchContent`. The implementation is activated by defining `STB_IMAGE_WRITE_IMPLEMENTATION` in one translation unit (`src/output/stb_impl.cpp`). `stb_image.h` from the same fetch is used in tests to read the JPEG back and verify that the file is valid and that pixel values survive the round trip.

## Status

Accepted

## Consequences

- **Good:** No changes to the dev container — the same FetchContent pattern used for LodePNG and Catch2 handles the dependency automatically.
- **Good:** Consistent design: a new `JpegSaver` class mirrors the existing `PngSaver`, both implementing the `ImageSaver` interface.
- **Good:** `stb_image` from the same fetch gives the test a read-back path without an extra dependency.
- **Bad:** JPEG is a lossy format; the test pixel-equality tolerance must be wider than the tolerance used for PNG tests (~5/255 per channel rather than exact).
- **Bad:** `stb_image_write` does not support progressive JPEG or precise control over Huffman tables. Those features are not needed here.
