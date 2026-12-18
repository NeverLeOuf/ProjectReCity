<div align="center">

<img src="assets/logo.svg" alt="Project ReCity logo" width="160">

# Project ReCity

**The next big open-world city, rebuilt natively for the PC — from the copy you already own.**

A static recompilation of Grand Theft Auto VI (Xbox Series, v1.0.2.1) into a native Windows program with a Vulkan
renderer. You bring the game. ReCity brings the toolchain.

[![CI](https://github.com/pixl27/ProjectReCity/actions/workflows/ci.yml/badge.svg)](https://github.com/pixl27/ProjectReCity/actions/workflows/ci.yml)
[![Runtime](https://github.com/pixl27/ProjectReCity/actions/workflows/runtime.yml/badge.svg)](https://github.com/pixl27/ProjectReCity/actions/workflows/runtime.yml)
[![No game data](https://github.com/pixl27/ProjectReCity/actions/workflows/no-game-data.yml/badge.svg)](https://github.com/pixl27/ProjectReCity/actions/workflows/no-game-data.yml)
![License: GPL-3.0-or-later](https://img.shields.io/badge/license-GPL--3.0--or--later-blue)
![Status: pre-boot](https://img.shields.io/badge/status-pre--boot-orange)

[Play it today](#-play-it-today-recity) · [Quick start](#-quick-start) · [Where we are](#-where-we-are) · [Roadmap](ROADMAP.md) · [Changelog](CHANGELOG.md) ·
[Building in depth](docs/BUILDING.md) · [Contribute](#-join-in)

</div>

---

## 🎮 Play it today: ReCity

The recompilation below does not boot yet. To play now, use **[ReCity](https://github.com/pixl27/recity)**, our
fork of [LarpCity (`larp`)](https://github.com/larpcity/larp) that runs your own copy of the Xbox Series build on
Windows. It is built for **frame generation that feels right on a mid-range PC**:

- DLSS and XeSS frame generation on RTX 20/30 cards (2x to 4x, *Auto* picks the multiplier), FSR on any card.
- Frame pacing fixed with VSync off: 84-87 % of frame gaps within 3 ms of the ideal.
- Lower frame-generation latency: ~122 ms → ~105 ms (*Reduced*, default) → ~97 ms (*Minimal*), controller to
  screen, XeSS 3x.
- Reflex 2 Frame Warp without the smeared edge strip; rain that falls and keeps its streaks under DLSS.
- A launcher (`ReCity.exe`) that sets the game up, tracks sessions and screenshots, and updates itself.

Measured on a Ryzen 5 5500, RTX 3060 Ti (8 GB), 16 GB RAM, 1080p 100 Hz: roughly 20-25 fps walking around the city,
about 60-85 frames shown with frame generation. Details in [ReCity's README](https://github.com/pixl27/recity#tested-on).

**[Download the latest release](https://github.com/pixl27/recity/releases/latest)** (mirror:
[git.gtahub.st](https://git.gtahub.st/pixl27/recity/releases)). No game files are included: you need your own copy.

## 🌆 The idea

Consoles and PCs now speak the same CPU language. The Xbox Series runs x86-64, so the game's machine code does not
need an emulator: ReCity loads it like any Windows program and swaps the console's system libraries for its own.
What *does* need translating is the graphics: every precompiled AMD RDNA2 GPU program in the game is rewritten as
SPIR-V and handed to Vulkan, and the console's flavour of Direct3D 12 is rebuilt on top of Vulkan.

```mermaid
flowchart LR
    A[Your Xbox Series package] --> B{make_game.py}
    B --> C[Shaders<br/>RDNA2 ➜ SPIR-V]
    B --> D[Assets<br/>models · textures · audio]
    B --> E[Runtime<br/>gta6rt loader + shims]
    C --> F[Pipeline cache<br/>for your GPU]
    E --> G((Native PC build<br/>Documents\ReCity))
    D --> G
    F --> G
```

Everything happens locally. Nothing from the game is in this repository, nothing is downloaded, and nothing the build
produces should ever leave your machine.

> [!WARNING]
> **ReCity contains no game files, no keys and no executable, and it will not tell you how to obtain them.** It only
> reads a package whose files are already plain on disk; it does not decrypt anything or bypass any protection. The
> shaders, assets and saves it generates come from *your* copy — keep them to yourself.

## 📍 Where we are

**The game does not boot yet.** Everything that can be prepared without the game's executable is prepared, so the
first real boot attempt can start the day a developer has one.

This table includes the upstream Leonida work merged on 2026-11-24 (Leonida `2d53a80`, 2026-11-23; see
[License and credits](#license-and-credits)).

| Area | Progress | Notes |
|---|---|---|
| 🔍 Copy detection & checks | ![100%](https://img.shields.io/badge/-done-brightgreen) | v1.0.2.1, every file's size and SHA-256 |
| 🎨 Shader extraction | ![100%](https://img.shields.io/badge/-26%2C503%2F26%2C503-brightgreen) | carve → unpack → disassemble |
| 🧠 Shader translation (RDNA2 → SPIR-V) | ![100%](https://img.shields.io/badge/-26%2C503%2F26%2C503-brightgreen) | all translated with LLVM 23 (Linux and Windows); all pass `spirv-val` since `dcd8ecf` fixed the last two (Leonida's reruns) |
| 🌊 Wave64 on NVIDIA / Intel | ![partial](https://img.shields.io/badge/-partial-yellow) | compute & mesh exact via emulation; VS/PS/GS cross-half ops approximate |
| 🧪 Translator on real GPUs | ![partial](https://img.shields.io/badge/-30%2B%20GPU%2Fdriver%20combos-yellow) | NVIDIA Turing→Blackwell, AMD GCN3→RDNA4, Intel, Apple M1, llvmpipe |
| 🧱 Models | ![mostly](https://img.shields.io/badge/-382%2C781%20decoded-yellowgreen) | OBJ with names, UVs, materials; zero decode failures over ten archives; full `levels.rpf` OBJ export pending |
| 🖼️ Textures | ![mostly](https://img.shields.io/badge/-mostly-yellowgreen) | DDS export; clean-room BCPack decoder for BC1–BC7; chunks that need a history table are recorded, not guessed |
| 🔊 Audio | ![100%](https://img.shields.io/badge/-done-brightgreen) | lossless Ogg Opus, PCM WAV, XMA2 via ffmpeg |
| 📻 Radio & music data | ![partial](https://img.shields.io/badge/-measured-yellow) | 1,589 records with exact durations; no per-track offsets |
| ⚙️ Loader & system shims | ![partial](https://img.shields.io/badge/-stand--in%20only-yellow) | runs a test executable end to end; controllers through GameInput on SDL3; `--trace-d3d12`; Leonida's contributors report boot attempts reaching the 13th known stop ([docs/retail_boot_chain.md](docs/retail_boot_chain.md)), not reproduced here |
| 🖥️ Xbox D3D12 → Vulkan | ![partial](https://img.shields.io/badge/-in%20progress-orange) | resources, root signatures, pipelines and draws run on Vulkan; `PresentX` wired; console list tail and descriptor-table records still open |
| 🌐 Ray tracing (BVH) | ![partial](https://img.shields.io/badge/-in%20progress-orange) | BLAS/TLAS built on the GPU in the console's BVH4 layout; serialization not done |
| 🧩 Mods | ![partial](https://img.shields.io/badge/-early-yellow) | `Mods.bat` manager, archetype swaps and first-person camera loaded; they take effect once the game's lookup is hooked |
| 🎮 Playable | ![no](https://img.shields.io/badge/-not%20yet-red) | not through this recompilation; [ReCity](#-play-it-today-recity) plays today |

The full breakdown, with the evidence behind every line, lives in [ROADMAP.md](ROADMAP.md). To measure the state of
your own checkout, run `python -I tools/progress_dashboard.py --out <folder outside the repo>`
([notes](docs/progress_dashboard.md)).

## 🚀 Quick start

You need your own copy of the Xbox Series package (v1.0.2.1), a Windows 10/11 PC and roughly **400 GB** of scratch
space (as Windows Explorer counts it; `--work` puts it on another drive).

```powershell
git clone --recursive https://github.com/pixl27/ProjectReCity
cd ProjectReCity
.\Build.bat
```

`Build.bat` hunts for your game folder (Downloads, Desktop, Documents, Games, your home folder and every drive root),
checks the tools below, and writes the result to `Documents\ReCity`. Interrupted? Run it again — it picks up where it
stopped.

<details>
<summary><b>Tools to install first</b></summary>

| Tool | Why |
|---|---|
| [Python 3.12+](https://www.python.org/downloads/) | runs the build (tick *Add python.exe to PATH*) |
| [.NET 8 SDK](https://dotnet.microsoft.com/download/dotnet/8.0) | asset exporter |
| [Vulkan SDK](https://vulkan.lunarg.com/) | `spirv-as`, `spirv-val` |
| LLVM 21+ **with the AMDGPU target** | shader disassembly — `scripts\build_llvm_mc.ps1` builds one for you |
| Visual Studio 2022 (C++ workload, Windows SDK 10.0.26100+) | compiles the runtime |
| [ffmpeg](https://ffmpeg.org/download.html) *(optional)* | XMA2 audio and `--wav` |

</details>

Command-line options, Linux, Wine/Proton and the wave64 switch are covered in
**[docs/BUILDING.md](docs/BUILDING.md)**.

## 🗺️ Find your way around

| You want to… | Go to |
|---|---|
| build or tweak the build | [docs/BUILDING.md](docs/BUILDING.md) |
| understand the shader translator's contract | [docs/design.md](docs/design.md) |
| follow the D3D12 → Vulkan work | [docs/d3d12_vulkan.md](docs/d3d12_vulkan.md) |
| read up on a file format | [docs/README.md](docs/README.md) |
| hack on the loader | [`runtime/`](runtime/README.md) |
| see what's planned | [ROADMAP.md](ROADMAP.md) |

| Folder | What lives there |
|---|---|
| `make_game.py`, `Build.bat` | the one-click build |
| `Mods.bat`, `mods/` | the mod manager and example mods ([docs/modding.md](docs/modding.md)) |
| `tools/` | shader carving, translation, asset indexing, research helpers (Python, stdlib only) |
| `tools/rpf9dump/` | bulk asset exporter (.NET) |
| `runtime/` | `gta6rt`: PE loader, system shims, D3D12 → Vulkan layer, tests |
| `game/` | per-version file manifests |
| `viewer/` | browser map viewer for the exported world |
| `ports/` | another runtime kept side by side as a separate program: xcl (GPL-2.0-only) ([ports/README.md](ports/README.md)) |
| `tests/` | ~3,000 unit tests that need no game data |

## ❓ FAQ

**Can I play it?** Not yet. See [Where we are](#-where-we-are).

**Will you share a ready-made build?** No. ReCity is built on your PC from your copy, and its output must stay there.

**Why Xbox and not PlayStation?** The Xbox Series CPU and executable format are close enough to Windows that the game
code can run natively; only the system libraries and the GPU need rebuilding.

**Which GPUs?** Anything with a modern Vulkan driver. AMD runs 64-wide shader waves natively; NVIDIA and Intel use the
built-in wave64 emulation, switched on automatically.

**What is actually in this repository?** Tooling only: build scripts, the shader translator, asset readers and the
runtime. It holds no code or assets from the game, needs your own copy to do anything, and is not affiliated with
the game's publisher.

## 🤝 Join in

The most valuable work right now: the first frame on screen through D3D12 → Vulkan (milestones M0–M2), wave64
cross-half code on 32-wide GPUs, and the model layouts the decoder still rejects.

1. Pick something from [ROADMAP.md](ROADMAP.md) and claim it in [issue #1](https://github.com/pixl27/ProjectReCity/issues/1).
2. Read [CONTRIBUTING.md](CONTRIBUTING.md) (and [AGENTS.md](AGENTS.md) if an AI helps you).
3. Run the GPU tests and post your card's results in [issue #2](https://github.com/pixl27/ProjectReCity/issues/2).

Never attach game files, extracted assets or generated shaders to an issue or pull request.

---

## License and credits

Project ReCity is free software under the **GNU General Public License v3.0 or later**; see [LICENSE](LICENSE).
Third-party code keeps its own license.

- **Leonida** by ItsNotRexed and its 650+ contributors (GPL-3.0-or-later). Project ReCity is derived from it and has
  been modified since 2026-11-22; [CHANGELOG.md](CHANGELOG.md) lists the changes. Leonida's history up to `2d53a80`
  (2026-11-23) is merged here, every commit with its original author, date and message, so `git log` and
  `git blame` show who wrote what. Commits after 2026-11-22 have new ids here (Leonida's `2d53a80` is `8678255`): a
  Microsoft SDK cache committed by mistake was removed from the history (see the CHANGELOG). The original repository
  (`ItsNotRexed/Leonida`) is no longer on GitHub; references such as "Leonida #313" in the docs are its issue and
  pull-request numbers.
- [GTA6-PC-Port-Archive](https://github.com/Guernica4u/GTA6-PC-Port-Archive) by Guernica4u: the preserved copy of
  Leonida's history the merge was taken from.

Another runtime ships in [`ports/`](ports/README.md) as a **separate program**, with its full history, its
authors and its own licence. ReCity's own files (`runtime/`, `tools/`, `scripts/`, …) contain none of its code;
what may be taken from it is in [docs/related_projects.md](docs/related_projects.md):

- [xcl](https://github.com/ivall/xcl) by ivall and 60 contributors, in `ports/xcl`: an Xbox Series compatibility
  layer for Windows, in Rust, that translates RDNA2 shaders to DXIL. **GPL-2.0-only**, which cannot be combined with
  this project's licence: it stays a separate work next to ReCity, and only facts it measured are reused.

Third-party code and references:

- [rpf9-explorer](https://github.com/breadbbbb/rpf9-explorer) by breadbbbb: the RPF9 model, texture-pool and AWC
  decoders used by `tools/rpf9dump` (git submodule).
- [Mesa](https://gitlab.freedesktop.org/mesa/mesa) (MIT): GFX10 resource-descriptor layout
  (`tools/gfx10_formats.json`) and ACO/RADV reference rules.
- [libHttpClient](https://github.com/microsoft/libHttpClient) (MIT) by Microsoft: XTaskQueue/XAsync in
  `third_party/xtaskqueue`.
- [LLVM](https://llvm.org/) (AMDGPU disassembler) and [SPIRV-Tools](https://github.com/KhronosGroup/SPIRV-Tools)
  (assembly and validation).

Grand Theft Auto and all related names are trademarks of their owners. This project is not affiliated with or
endorsed by them.
