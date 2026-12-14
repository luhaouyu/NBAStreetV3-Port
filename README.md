# NBA Street V3 — Native Android ARM64 Port

Unofficial native Android ARM64 (**Vulkan 1.1+**) static recompilation port of **NBA Street V3 (USA, Original Xbox, XDK 5849, Title ID `0x45410058`)**, running directly on Android hardware without an Xbox emulator.

## Features
- **Native ARM64 Recompilation:** 24,079 statically recompiled x86 functions via `XboxXBE-Recomp` (`XDK 5849`) targeting `arm64-v8a`.
- **Vulkan 1.1+ HD Renderer:** Square-pixel widescreen render targets (`4:3`, `16:9`, and seamless `Fill` mode), configurable Render Scale (`50%`–`200%`), full `D3DFMT_P8` palette support, FXAA, Anisotropic Filtering, and optional post-processing (`Sharpen`, `Vivid`, `CRT`).
- **True Pause & Background Freeze:** Opening the settings overlay, layout editor, or switching apps cleanly freezes both gameplay simulation and audio playback with zero speed-up bursts on resume.
- **Minimalist Black & Red Console UI:** In-game modal settings (`PERFORMANCE`, `CONTROLS`, `AUDIO`, `CHEATS`, `SYSTEM`, `LOGS`, `ABOUT`) navigable by touch or physical Bluetooth/USB gamepads.
- **Dual Virtual Gamepad Styles + Custom Streetball Icons:** Switch between **Minimalist** and **Iwak** gothic metallic styles with custom high-resolution basketball action icons (**Rebound**, **Shoot/Dunk**, **Trick/Crossover**, **Pass**) + drag-and-resize Layout Editor.
- **Built-in Native Cheats (`CHEATS` tab):** **Unlimited Turbo**, **Instant Gamebreaker**, **Max Trick Points**, and **Infinite SP Points**.
- **Game-Specific Stability & HLE Fixes:** Mapped `D3DDevice_SetPalette`, `D3DDevice_BeginPush`/`EndPush`, `D3DDevice_SetBackBufferScale`, DirectSound HLE guards, EA audio manager null/vtable race guard, native CRT `fmod`, EA `STRM` ring-buffer guard, and offline Xbox Live menu handling.

## Compatibility & Requirements
- **Device:** Any 64-bit Android (`arm64-v8a`) device supporting **Vulkan 1.1+** (Qualcomm Adreno, ARM Mali / Immortalis, Samsung Xclipse, PowerVR — Android 9+).
- **Game Copy:** Your own legal NTSC-U dump of **NBA Street V3** (`default.xbe` SHA-1: `d7676ac8f729c056d5b24dfda3a42aec103599f1`).
- **Setup:** Place `NBA Street V3.iso` in `/storage/emulated/0/NBAS3/` on your Android device and grant storage access on first launch.

## Building
```bash
# Local Android APK build (Android NDK 28 + JDK 17)
./build.sh "/storage/emulated/0/NBAS3/NBA Street V3.iso"
```
For GitHub Actions CI builds, encrypt `assets/default.xbe` into `ci/default.xbe.enc` and set the `XBE_KEY` repository secret (see [build.yml](.github/workflows/build.yml)).

## Contributors
- **carmenestar** — Project creator, Android port maintainer, UI/icon art direction, hardware testing & QA
- **Antigravity (Google DeepMind)** — AI engineering co-author (static recompilation bring-up, XDK/D3D8/DSound debugging, Vulkan HD widescreen & UI implementation)

## Credits & Technologies Used
- **XboxXBE-Recomp** — Static Xbox `.xbe` x86-to-C++ recompiler toolchain & XDK 5849 HLE runtime SDK
- **SDL3** — Cross-platform Android windowing, lifecycle, gamepad input, and low-latency audio stream backend
- **Vulkan 1.1+ & DirectX Shader Compiler (DXC)** — Native mobile GPU graphics backend and HLSL-to-SPIR-V shader compilation
- **sBananz/nbastreet3** — Community reference notes for NBA Street V3 NTSC runtime quirks (`fmod`, EA `STRM` teardown, offline menu behavior)
- **Android NDK / Gradle / GitHub Actions** — Cross-compilation and automated signed ARM64 APK build pipeline
- **EA Sports BIG** — Original creators of *NBA Street V3* (2005). *This repository contains no copyrighted game files or assets; users must provide their own legally owned ISO.*
