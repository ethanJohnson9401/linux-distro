# Development Status

Updated: 2026-12-13

## Verified environment

- Development is on `dev/windows-laptop` in Ubuntu 26.04 WSL2.
- GCC 15.2, CMake 4.2.3, Ninja 1.13.2, clangd 21 are available.
- Docker CLI is installed, but its daemon socket is inaccessible from this WSL
  session. Podman cannot initialize its runtime directory. QEMU and `/dev/kvm`
  are unavailable here.

## Implemented

- Forma Core YAML configuration, validation/diagnostics, planning, execution
  backends, rollback/recovery support, and structured execution reports.
- Read-only system, CPU, and memory inspection.
- Fedora bootc 44 is the configured base for a minimal Forma-branded image.
- Image contains a preview release identity and a login message.

## Verification

- Last CMake build succeeded and all 32 CTest tests passed after memory
  inspection was integrated.
- Docker image build and VM boot have **not** been verified in this WSL
  environment. Do not describe the current source as a boot-confirmed OS.
- Static image checks in the Containerfile assert Forma identity files exist;
  these checks execute only during an image build.

## Current limitations

- No desktop, installer, browser, update UI, or first-run experience.
- KDE is a candidate only; existing disk configs include KDE/ GNOME variants
  inherited from the image template.
- Tor Browser provisioning and secure update policy remain unimplemented.
- Existing Git workspace contains staged and unstaged inspector work. Preserve
  both layers when preparing a checkpoint.

## Next milestone

Build the root Containerfile on a Linux host or CI runner with a working
container engine. Run image lint, produce a qcow2 with Bootc Image Builder,
boot it in a disposable VM, and record serial/console evidence. Only after that
baseline, add and validate the KDE desktop layer.
