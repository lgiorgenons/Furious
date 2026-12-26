# HVR

External cheat for HVR (High Voltage Royale) running on top of [hyper-reV](https://github.com/noahware/hyper-reV). All memory operations go through CPUID hypercalls into the hypervisor — no driver, no handle, no API call the anti-cheat can intercept.

## Architecture

```
[ HVR cheat ]  ──hypercall──>  [ hyper-reV hypervisor ]  ──physical RAM──>  [ game process ]
  (userland)                     (below Windows)
```

- **hv/** — hypervisor communication layer. `hypercall.hpp` defines the CPUID channel, `hv_memory.hpp` implements page-coalesced batch reads over that channel.
- **cheat/game/** — game SDK and offset tables (Il2Cpp, BattleCharacter, Skeleton, Camera, Vehicles). Offsets are from the KittyHook dump, build 27503816.
- **cheat/features/** — ESP, aimbot, chams.
- **cheat/render/** — DirectX overlay, UI widgets, menu.
- **launcher/** — process launcher.

## Features

- **ESP** — box, name, health bar, distance, skeleton, loot, vehicles
- **Aimbot** — bone targeting, FOV circle, smoothing, silent aim
- **Chams** — model highlighting with custom materials
- **Anti-detect** — page-coalesced batch reads to minimize VM-exit count per frame

## Requirements

- Windows 10/11 x64
- Intel CPU with VT-x (or AMD with SVM)
- [hyper-reV](https://github.com/noahware/hyper-reV) loaded at boot
- Visual Studio 2022 (MSVC v143)

## Build

```
build.bat
```

Outputs go to `build/Release/`. The hypervisor (`hyperv-attachment.dll`, `uefi-boot.efi`) is built separately from the hyper-reV source.

## Boot

1. Run `load-hyper-reV.bat` as admin to chain the hypervisor into the boot sequence.
2. Reboot. Windows boots as a guest inside hyper-reV.
3. Launch the game, then run `sw3yx-launcher.exe`.

## Project Layout

```
HVR/
  hv/
    hypercall.hpp        CPUID hypercall interface
    hv_memory.hpp        memory backend (batch reads, kernel/PEB resolution)
    hc_stub.asm          hypercall stub (ring 3 cpuid)
  cheat/
    main.cpp             entry point, render loop
    game/
      sdk.hpp            game SDK (entity iteration, world-to-screen)
      offsets.hpp         offset tables per game build
    features/
      esp.hpp            ESP rendering
      aimbot.hpp         aimbot logic
      chams.hpp          chams / model highlight
    render/
      overlay.cpp        DirectX overlay window
      menu.cpp           imgui menu
      ui/                theme, widgets
    util/
      math.hpp           vector math, w2s
      proc.hpp           process utilities
  launcher/
    main.cpp             launcher entry
  build-hv.ps1           hypervisor build script
  build.bat              cheat build script
```
