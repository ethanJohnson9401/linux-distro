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
- Phase 0.2 workflow source has been added to build and inspect the actual OCI
  image, generate a QCOW2 with osbuild's current Image Builder CLI, and boot it
  under QEMU TCG with an isolated qcow2 snapshot. The GitHub workflow has not
  run yet; no OCI build, QCOW2 output, or VM boot is claimed as successful.

## Current limitations

- No desktop, installer, browser, update UI, or first-run experience.
- KDE is a candidate only; existing disk configs include KDE/ GNOME variants
  inherited from the image template.
- Tor Browser provisioning and secure update policy remain unimplemented.
- Image validation needs a pushed `dev/windows-laptop` commit to trigger CI.
  Workflow artifact permissions are limited to `contents: read`; no image is
  published. Logs and diagnostics are retained for seven days.

## Next milestone

Push the Phase 0.2 workflow commit to `dev/windows-laptop` and run
`Forma bootc image validation` from GitHub Actions. Review the OCI metadata
checks, qcow2 generation, QEMU serial log, and retained diagnostics. Only if
the workflow observes systemd reaching a boot target should the image be
described as boot verified. Then begin KDE integration.
