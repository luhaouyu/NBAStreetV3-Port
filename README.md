# NBA Street V3 — Native Android ARM64 Port

Unofficial native Android ARM64 (Vulkan 1.1+) static recompilation port of **NBA Street V3 (USA, Original Xbox, XDK 5849, Title ID `0x45410058`)** built on the `XboxXBE-Recomp` SDK + SDL3/Vulkan host engine.

## Features
- Native ARM64 execution (no Xbox emulator) via `XboxXBE-Recomp` (`XDK 5849`, 24,079 statically recompiled functions)
- Vulkan 1.1+ renderer with HLSL->SPIR-V shader compiler, resolution scaling, widescreen, FXAA, filters, and smart 30/60 FPS pacing
- Minimalist Black & Red in-game settings modal (Touch + Physical Gamepad)
- Dual virtual gamepad styles: **Minimalist** (wireframe) & **Iwak** (custom gothic metallic PNG atlas) + drag & resize Layout Editor
- Native NBA Street V3 cheats (`CHEATS` tab): **Unlimited Turbo**, **Instant Gamebreaker**, **Max Trick Points**, and **Infinite SP Points**
- Game-specific stability fixes: native CRT `fmod`, EA `STRM` ring-buffer guard, and offline main-menu Xbox Live dimming

## Requirements
- Your own NTSC-U copy of **NBA Street V3** (`default.xbe` SHA-1: `d7676ac8f729c056d5b24dfda3a42aec103599f1`)
- Place `NBA Street V3.iso` in `/storage/emulated/0/NBAS3/` on Android and grant All files access

## Building
```bash
# Local build (with Android NDK 28 + JDK 17)
./build.sh "/storage/emulated/0/NBAS3/NBA Street V3.iso"
```
For GitHub Actions CI builds, encrypt `assets/default.xbe` to `ci/default.xbe.enc` and set the `XBE_KEY` repository secret (see `.github/workflows/build.yml`).
