# Release Notes — MPV with AC-4, NVIDIA nvJPEG2000 & VVdeC (v1.8.0)

## Overview
Release **v1.8.0** introduces native NVIDIA GPU Power Management Mode control directly integrated into the `jpeg2000_nvjpeg` decoder via NVAPI DRS (Driver Settings), replacing external Python and Lua helpers with a zero-overhead C implementation, adding verified status logging, and updating component documentation and badges.

---

## What's New & Improvements

### 1. Native NVAPI Power Management Control in `nvjpeg2kdec`
- **Dynamic NVAPI DRS Runtime Loading**:
  - Dynamically loads `nvapi64.dll` strictly from `System32` at runtime without external SDK dependencies.
  - Binds the driver profile (`FFmpeg nvjpeg2k - <exe>`) by **executable filename** (e.g., `mpv.exe`) rather than full directory path, so moving or renaming the player folder preserves the power-mode profile from the first launch.
  - Searches by full executable path first, then executable filename, and creates/updates the profile if missing, calling `SaveSettings` and verifying the resolved setting in a fresh DRS session.
- **Early High-Performance P-State Triggering**:
  - Elevates the GPU Power Management Mode to **"Prefer Maximum Performance"** (`Mode 1`, setting `0x1057EB71`) once per process **before** `cuInit` so CUDA initialization runs under the configured profile.
- **Persistent Profile & Optional Restore (`nvapi_restore`)**:
  - By default (`nvapi_restore=0`), the profile setting is preserved on decoder close (`decode_close`) instead of resetting back to Adaptive on every exit.
  - Setting `nvapi_restore=1` restores the previous setting (or removes the setting if none existed) upon decoder shutdown.
- **AVOption Interface**:
  - `-nvapi_pstate <int>`:
    - `1`: Prefer Maximum Performance (default).
    - `0`: Adaptive / Normal.
    - `-1`: Disabled (bypasses NVAPI control).
  - `-nvapi_restore <0|1>`:
    - `0`: Keep profile setting on close (default).
    - `1`: Restore previous setting on close.

### 2. Enhanced Terminal & Console Status Logging
- Added clear, verified status tags in terminal and console logs:
  - `[OK]`: Logged only after confirming the power mode in a new DRS session for the running executable path.
  - `[WARN]`: Logged when NVAPI is unavailable, disabled, or when the written setting could not be verified for the executable path.
  - `[ERR]`: Logged on driver API failure with explicit status codes.

### 3. Component Documentation & Release Badges
- Updated `README.md` with official release badge for **NVIDIA nvJPEG2000 v0.12.0** (`nvjpeg2k_0.dll` v0.12.0.58).
- Updated project build status badge to **v1.8.0**.

---

## Checksums & Package Details
- **Distribution Package**: `MPV-AC4-nvJPEG2000-Windows-1.8.0-x64.zip`
- **SHA-256**: `EF2992F962520BCEC3FF0F29A66506DAC83952DB9F5E38746ABDF202864E6581`
- **Inner Directory**: `MPV-AC4-nvJPEG2000-Windows-x64/`
- **Integrated Components**:
  - `mpv`: `v0.42.0-dev` (`bb4823e`)
  - `FFmpeg`: `n9.0.2` (`Lei`) with Dolby AC-4 & nvJPEG2000
  - `nvJPEG2000`: `v0.12.0` (`0.12.0.58`)
  - `VVdeC`: `v3.4.0-dev`
  - `libplacebo`: `v7.387.0`
  - `yt-dlp`: `2026.11.23`
