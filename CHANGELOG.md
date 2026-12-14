# Changelog

What Project ReCity has changed, newest first. The state of every subsystem is in [ROADMAP.md](ROADMAP.md).

## 2026-12-14 — Release v2026.12.14, VIctory removed

- `ports/victory` (VIctory) and `ports/victory-nvidia` (the NVIDIA patches for it) are removed, with every mention of
  them in the README, AGENTS.md, ports/README.md and docs/related_projects.md. VIctory's upstream repository and its
  fork network are no longer available on GitHub. `ports/` now holds only xcl.
- The work below (Leonida merged, the runtime building again, xcl in `ports/`) reaches `main` as one commit on top of
  the previous `main`. The per-commit history and authorship stay with their upstreams: Leonida's in the
  [GTA6-PC-Port-Archive](https://github.com/Guernica4u/GTA6-PC-Port-Archive) copy and xcl's in
  [ivall/xcl](https://github.com/ivall/xcl). The commit ids quoted in the entries below are from those histories.
- xcl in `ports/xcl` carries local changes (about 2,000 lines) to its D3D12 layer (`hle/d3d12x`: present,
  sparse resources, VRAM, async pipelines), DirectStorage, kernel, GameInput, loader, exception handling and DXC
  recompiler.
- The entries of 2026-11-24 and 2026-11-25 about VIctory are kept as a record; the code they describe is gone.

## 2026-11-25 — VIctory updated again

- `ports/victory` is now [VIctory](https://github.com/Marvisak/VIctory) `main` at `70564ae08` (241 commits; 28
  since `ffe310eb2`). Upstream now draws and shows the world of the first mission's intro (unlit, 1-2 s per
  frame). Among the changes: title memory read by shaders through a page table, FidelityFX on host and console
  paths, 64-bit image atomics, lane masks spilled and combined in compute programs, one host texture per texture
  memory, rectangle lists, shader warm-up and pipeline pre-build from the shader pack (`translate --cache`).
- Same rewrite without `crates/victory-formats/src/bcpack-tables.bin`; the merge base is the tip merged on
  2026-11-24 (`b739b8396`).

## 2026-11-24 — VIctory updated

- `ports/victory` is now [VIctory](https://github.com/Marvisak/VIctory) `main` at `ffe310eb2` (213 commits, 49
  authors; 131 commits since the first import at `d2a4bae1f`). Among them: shaders (waterfall loops over per-lane
  descriptors, `image_sample_o`, packed inline constants, half-float conversions), GPU (CPU-written textures
  uploaded before copies, null vertex buffer slots, 2^18 dynamic descriptor slots), XGameSave and XAsync results.
- Same rewrite as the import: the history comes without `crates/victory-formats/src/bcpack-tables.bin`, and the
  rewritten `d2a4bae1f` is the commit merged the first time (`b2b439c34`), so this is an ordinary merge on top of it.
  [ports/README.md](ports/README.md) now gives the commands.

## 2026-11-24 — Microsoft SDK files removed from the merged history

- One merge in Leonida's history (`e7358e6`, 2026-11-22, "Merge upstream/main into real-bvh-core") committed a
  local `.xwin-cache`: 642 files, 407 MiB of Microsoft's Visual C++ runtime and Windows SDK packages, which their
  licence does not allow us to redistribute. The next commit deleted them, but they stayed in the history.
- Before this branch was first published, `.xwin-cache` was removed from every commit with `git filter-branch`.
  The final tree is byte-identical, and every commit keeps its author, date and message. About 3,000 commits get new
  ids: that merge and its descendants, plus 622 commits GitHub had signed (the rewrite drops their signatures, so
  they and their descendants change too). Leonida's tip `2d53a80` is `8678255` here; the hashes this changelog and
  the README quote from Leonida are its original ones, as in the archive.

## 2026-11-24 — The runtime builds again

Leonida's `2d53a80` did not compile (`gta6rt` and every target with the Xbox device proxy failed). Fixed here:

- `d3d12_xs_device.cpp` called `rt::d3d12::create_console_descriptor_heap` directly, but it is also built into tests
  without the Vulkan layer. Slot 14 now goes through a handler the Vulkan device registers
  (`set_console_descriptor_heap_handler`), like slot 133's; `create_console_descriptor_heap` used a private member and
  a const state.
- That console-heap path is **opt-in, `RECITY_XS_CONSOLE_HEAPS=1`**: the proxy reads 16 bytes past the PC description
  to find a console address, and for PC-shaped callers those are stack bytes. Always on, it crashed
  `d3d12_vulkan_device`, `d3d12_descriptor`, `d3d12_present` and `d3d12_f16_halves`
  ([docs/retail_boot_chain.md](docs/retail_boot_chain.md)).
- `d3d12_console_descriptor_heap_test` did not compile, called the heap proxy's slot 9 with the PC convention instead
  of the Xbox one, and released the device twice. It passes now.
- `runtime/shims/acphal.cpp`: `SHAPE_XMA_CONTEXT` and `SHAPE_PCM_CONTEXT` were 4 bytes short of the sizes their
  `static_assert`s state. Padded at the end; only `sizeof` is used, and where the missing word belongs is unknown.
- `runtime/test/shader_library_test.cpp`: the rebrand had changed the text a precomputed zlib stream decodes to;
  it is "hello hello hello leonida" again, as the stream encodes.

Tested on Windows 11, RTX 3060 Ti, Visual Studio 2022 Build Tools, Release: 258 of 264 ctests pass (`loader` timed
out under `-j4` and passes alone). Still failing: `root_sig`, `d3d12_com`, `d3d12_execute_indirect_validation` and
`d3d12_depth_resolve`, which fail the same way on Leonida's code with these fixes, and `d3d12_vulkan_device`
(`GetResourceTiling` reports a tile count other than 1 for an 8×8 reserved texture), not compared with Leonida.

## 2026-11-24 — xcl and VIctory in `ports/`

- [xcl](https://github.com/ivall/xcl) (`main` at `e50836bdf`, 589 commits, 60 authors) is in `ports/xcl` and
  [VIctory](https://github.com/Marvisak/VIctory) (`main` at `d2a4bae1f`, 82 commits, 20 authors) in `ports/victory`,
  both imported with `git subtree` and their full history. They stay separate programs with their own builds and
  licences; nothing in ReCity's own files links to them or copies them. [ports/README.md](ports/README.md) explains
  the licence line and how to build each.
- xcl is GPL-2.0-only and cannot be combined with ReCity's GPL-3.0-or-later code, so it sits next to it as a
  separate work.
- VIctory's history was rewritten without `crates/victory-formats/src/bcpack-tables.bin` (BCPack constant tables that
  VIctory's own asset policy says are not its authors' work and not under its licence). Its `.gitignore` now keeps
  that file out, and the port needs a local copy to build.
- `scripts/check_no_game_data.py` and the extension check of the No Game Data workflow pass with both ports.

## 2026-11-24 — Upstream Leonida merged

- Leonida's history up to `2d53a80` (2026-11-23), 9,627 commits by more than 650 authors, is merged into ReCity
  with every author kept. The original repository is no longer on GitHub; the history comes from the
  [GTA6-PC-Port-Archive](https://github.com/Guernica4u/GTA6-PC-Port-Archive) copy (branch `leonida/main`).
- What it brings, among others: root signatures, pipelines, draws and `PresentX` on the D3D12 → Vulkan layer, a GPU
  BVH builder for ray tracing, a clean-room BCPack decoder (BC1–BC7), 382,781 models decoded, a mod manager
  (`Mods.bat`, [docs/modding.md](docs/modding.md)), a progress dashboard
  ([docs/progress_dashboard.md](docs/progress_dashboard.md)) and translated quick starts in `docs/i18n/`.
- The imported tree follows the ReCity names: `RECITY_*` variables, the `recity::` namespace, `recity_*` file names
  (`tools/recity_mods.py`, `tools/recity_tui.py`, `runtime/xma_decoder/recity_xma2_decoder.h`). Links to the
  deleted repository's issues and pull requests are kept as text ("Leonida #313"); links to its commits point here.
- Both sides had fixed the same two bugs: `gta6rt` with more than one mode flag, and `tools/save_keys.py` warnings
  without the file name. Leonida's versions are kept, with ReCity's tests on top.
- The name is one letter shorter than Leonida's, and four fixed-size strings depended on it: `tools/awc_opus.py`
  and `tools/opus_tags.py` keep their Ogg Opus vendor string 8 bytes long (`recity` plus two spaces) as their length
  field and `tests/test_opus_tags.py` expect; the
  GameInput aggregate device id in `runtime/shims/gameinput.cpp` gets one more `\0` so its 32-byte copy no longer
  reads past the literal; the default package identifier stays 32 characters
  (`ReCityPackageIdentifier000000000`).
- The Arabic quick start linked to two README sections that only Leonida's README had; it now links to
  [Where we are](README.md#-where-we-are) and the Linux part of [docs/BUILDING.md](docs/BUILDING.md#linux).
- Known: 28 of the 454 Python test files fail on Windows here, and fail the same way on Leonida's `2d53a80`
  without the merge (directory permissions under Windows, tests out of step with their tools). They are not
  caused by the merge and are left for follow-up.
- The README credits Leonida's contributors, the archive, and two related projects whose research is cited, with no
  code taken: [xcl](https://github.com/ivall/xcl) (GPL-2.0-only) and [VIctory](https://github.com/Marvisak/VIctory)
  (GPL-3.0). [docs/related_projects.md](docs/related_projects.md) gains a VIctory entry.

## 2026-11-22 — New README and build guide

- The README is rewritten from scratch: a short pitch, a pipeline diagram, a progress table, a three-line quick
  start, a map of the repository, a FAQ and how to join in. CI badges show the state of `main`.
- The detailed build instructions moved to a new guide, [docs/BUILDING.md](docs/BUILDING.md): the five stages, every
  option, wave64, getting an `llvm-mc` with AMDGPU, the runtime build with or without Ninja, Linux and Wine, and
  troubleshooting.

## 2026-11-22 — Project ReCity

### Identity

- New name, Project ReCity, and a new logo (`assets/logo.svg`).
- Environment variables are now `RECITY_*` (for example `RECITY_GAME_DIR`, `RECITY_W64_EMULATE`,
  `RECITY_VK_VALIDATION`), the C++ namespace is `recity::`, and CMake options are `RECITY_SDL3`,
  `RECITY_SDL3_FETCH` and `RECITY_D3D12_SHIM_TESTS`.
- The build output defaults to `Documents\ReCity`; the saves and `llvm-mc` helper folders moved to
  `%LOCALAPPDATA%\ReCity`.
- README, contributing guide, agent guide and issue templates point to this repository, with a roadmap
  ([ROADMAP.md](ROADMAP.md)) and this changelog.

### Fixes

- `gta6rt` accepted several mode flags together: `--dry-run --run <exe>` initialised the modules and called the
  entry point, the opposite of a dry run. It now requires exactly one of `--dry-run`, `--init` and `--run` and
  prints the usage otherwise. New ctests: `gta6rt_rejects_two_modes`, `gta6rt_rejects_init_and_run`.
- `tools/save_keys.py`: the warnings for a truncated or lying JSAV header did not say which file they were about,
  so a batch over a saves folder could not tell the broken save apart. Each warning now starts with the file path.
  New tests in `tests/test_save_keys.py`.

### Documentation

- The Windows runtime build works without Ninja, using the Visual Studio generator (see [AGENTS.md](AGENTS.md)).
