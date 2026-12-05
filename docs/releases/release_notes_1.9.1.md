## v1.9.1 — AC-4 Robustness & AV2 Decoder/Parser Fixes

### Bug Fixes

#### AC-4 Decoder (`ac4`)
- Fixed `abort()` crashes (`av_assert2`) in `scale_spec()` and `spectral_reordering()` when decoding truncated or bit-corrupted packets; out-of-bounds indices now return `AVERROR_INVALIDDATA`.
- Fixed infinite loops (hangs) on short/truncated packets (`8..16` bytes) and bit-corrupted streams by adding `get_bits_left()` and array-bounds checks in `asf_section_data()`, `prgmbndy_bit`, `variable_bits()`, and the arithmetic decoder denormalization loop.
- Verified zero regressions against `baseline.json` (bit-exact SHA256 match on `Lady_GaGa_Bloody_Mary_AC4.mp4` and DEE 5.2.1 IMS streams) and `0` crashes / `0` hangs across 974 fuzzing cases (`fuzz_driver.py`).

#### AV2 Decoder & Parser (`libdav2d` / `av2_parser`)
- Fixed silent loss of film grain in `libdav2d` when `AV_CODEC_EXPORT_DATA_FILM_GRAIN` is requested (e.g. by `mpv`): `apply_grain` now defaults to `1` until `AVFilmGrainParams` side-data export is implemented.
- Added `FF_CODEC_CAP_INIT_CLEANUP` to `ff_libdav2d_decoder.caps_internal` to prevent context leaks if `dav2d_get_frame_delay()` fails during `libdav2d_init()`.
- Removed unused headers (`cpu.h`, `film_grain_params.h`, `hdr_dynamic_metadata.h`) from `libdav2d.c`.
- Added explicit `#include <limits.h>` in `av2_parser.c` and moved `obu_size` bounds validation before keyframe detection so truncated/corrupt OBUs are not marked as keyframes.
- Verified `libdav2d` allocator alignment (`128`-pixel alignment, `DAV2D_PICTURE_ALIGNMENT == 64`) against upstream `dav2d` `picture.h` / `picture.c`.

#### Verification
- **AC-4 Fuzzing (`dee_hf`, 974 cases)**: `876 OK`, `98 LOUD`, `0 CRASH`, `0 HANG`, `0 BAD_OUTPUT` (down from 4 crashes and 5 hangs).
- **AC-4 Regression**: Bit-exact match with `baseline.json` on `Lady_GaGa_Bloody_Mary_AC4.mp4` and DEE IMS `chid`.
- **AV2 Samples**: `avm_bus_352x288.ivf`, `test_av2_10s.ivf`, `test_av2_10s.mkv`, and `test_av2_10s.mp4` all decode cleanly (`rc=0`) in `ffmpeg` and `mpv`.

### Component Versions
- **mpv**: v0.42.0-dev (commit `bb4823e`)
- **FFmpeg**: n9.0.2 ("Lei") — `libavcodec 63.1.102`
- **VVdeC**: 3.4.0-dev (Fraunhofer HHI)
- **libplacebo**: v7.387.0
- **libass**: 0.17.4
- **yt-dlp**: 2026.11.23
