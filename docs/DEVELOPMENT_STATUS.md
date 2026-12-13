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

- CMake build succeeded and all 32 CTest tests passed.
- GitHub Actions run [49152404062](https://github.com/ethanJohnson9401/linux-distro/actions/runs/49152404062), commit `52a13439fd543b72aea3204b9b81078aaf4752b4`, completed successfully on `ubuntu-24.04`.
- CI built the Forma bootc OCI image, checked Forma identity and metadata, generated a QCOW2 disk image, and booted it under QEMU TCG. The serial console reached systemd's multi-user and graphical targets and displayed the Fedora 44 login prompt. This is a successful boot smoke test; no graphical desktop was tested.
- CI uploaded build and boot diagnostics as `forma-image-diagnostics-49152404062` (70,848 bytes; expires 2026-12-20). No OS image was published.
- Docker image build and VM boot remain unavailable in this WSL environment; those validations ran on hosted Linux CI.

## Current limitations

- No desktop, installer, browser, update UI, or first-run experience.
- KDE is a candidate only; existing disk configs include KDE/ GNOME variants
  inherited from the image template.
- Tor Browser provisioning and secure update policy remain unimplemented.
- Workflow permissions are read-only for repository contents; it does not publish the image. CI logs and diagnostics are retained for seven days.

## Next milestone

Integrate KDE Plasma for Forma Linux Developer Preview 0.2, then build a graphical image and validate its graphical login in a disposable VM.
