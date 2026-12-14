# Ports: other runtimes, side by side

ReCity's own runtime is `runtime/` (`gta6rt`, C++). This folder holds another open-source runtime for the same
Xbox Series package, kept here **as a separate program** so it can be built, compared and studied from one checkout.
It is a whole Rust workspace with its own build, tests, licence and authors; nothing in ReCity links to it, and
none of its code is copied into ReCity's own files.

| Folder | Project | Upstream | Licence | Imported |
|---|---|---|---|---|
| [`xcl/`](xcl/README.md) | **xcl**, an Xbox Series X\|S → Windows compatibility layer (Wine-style: the title's x64 code runs natively, the console libraries are reimplemented, RDNA2 shaders are translated to DXIL) | [ivall/xcl](https://github.com/ivall/xcl) by ivall and contributors | **GPL-2.0-only** ([`xcl/LICENSE`](xcl/LICENSE), [`xcl/THIRD_PARTY.md`](xcl/THIRD_PARTY.md)) | `main` at `e50836bdf`, 2026-11-24 |

It was imported with its full git history, so `git log -- ports/xcl` and `git blame` show every original
author.

## The licence line

xcl is **GPL-2.0-only** and ReCity is GPL-3.0-or-later. The two cannot be combined into one program, so xcl lives
here as a separate work next to ReCity (GPL-2.0 §2, "mere aggregation"), under its own licence:

- Do not copy xcl code, tables or comments into ReCity's files (`runtime/`, `tools/`, `scripts/`, …), and do not
  link or compile xcl into `gta6rt`. Facts xcl measured are fine to reimplement independently; see
  [docs/related_projects.md](../docs/related_projects.md).
- Changes to `ports/xcl/` stay GPL-2.0-only.

## Building

The port is not part of `Build.bat`. It needs a Rust toolchain ([rustup](https://rustup.rs/)) and the Visual Studio
C++ build tools; read its README for its other requirements (DXC, the D3D12 Agility SDK, settings files).

```powershell
cd ports\xcl
cargo build --release --workspace          # target\release\xcl.exe
cargo test --workspace
```

The same rules as the rest of ReCity apply here: no game files, keys or anything extracted from the game in a commit,
issue or pull request, and nothing online. xcl sends crash minidumps through the game's own crash reporter unless
it runs with `XCL_NETWORK=0`.

## Updating a port

The history comes from upstream with `git subtree`, so a later update is a merge:

```powershell
git fetch https://github.com/ivall/xcl.git main
git subtree merge --prefix=ports/xcl FETCH_HEAD
```

VIctory (`ports/victory`) and the NVIDIA patches for it (`ports/victory-nvidia`) were removed on 2026-12-14.
