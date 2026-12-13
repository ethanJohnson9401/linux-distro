# Development Status

Updated: 2026-12-13

## Verified environment

- Development is on `dev/windows-laptop` in Ubuntu 26.04 WSL2.
- GCC 15.2, CMake 4.2.3, Ninja 1.13.2, and clangd 21 are available.
- Docker is installed but its daemon is inaccessible in this WSL session. Podman cannot initialize its runtime directory. QEMU and `/dev/kvm` are unavailable locally.

## Implemented

- Forma Core C++20 configuration loading/validation, planning, backend execution and recovery, structured reports, and read-only system/CPU/memory inspection.
- Fedora bootc 44 image with Forma release identity and a login message.
- Phase 0.3 KDE integration changes are in development: Fedora KDE environment, Plasma Login Manager, Wayland session packages, NetworkManager, graphical target, and a Forma wallpaper asset. The CI checks are being extended to validate image contents and login-manager startup.
- Root `AGENTS.md` records the project mandate; `docs/DEVELOPMENT_STATUS.md` remains the source of truth for verified state.

## Verification

- Current Forma Core build succeeds and all 32/32 CTest tests pass.
- Workflow YAML and the CI TOML blueprint parse, `build_files/build.sh` passes `bash -n`, and the QEMU PPM validator's four unit cases pass.
- The Phase 0.2 base image first passed OCI/QCOW2/QEMU boot validation in GitHub Actions [run 49152404062](https://github.com/ethanJohnson9401/linux-distro/actions/runs/49152404062), commit `52a13439fd543b72aea3204b9b81078aaf4752b4`. It reached systemd targets but had no desktop.
- Phase 0.3 CI run [49169470946](https://github.com/ethanJohnson9401/linux-distro/actions/runs/49169470946) passed all 32 CTest cases, the Fedora bootc OCI build and content checks, QCOW2 generation, and QEMU TCG startup. The VM log contains the requested `graphical.target` kernel argument and reports Plasma Login Manager started. The guest still does not log target completion; this run has no captured display evidence, and visible or interactive login is not verified. The current uncommitted CI change adds a loopback-only VNC display, captures a QEMU HMP screenshot, and checks it is a nonblank PPM image. Its four unit cases and local syntax checks pass; capture behavior still needs CI validation. Earlier runs exposed and fixed QEMU option, Plymouth argument, and Qt Quick TCG issues. Image build/lint currently reports two upstream/runtime-directory warnings.

## Limitations

- The WSL environment cannot currently build/run the container image or QEMU VM; use GitHub Actions for those validations.
- Installer, Forma Center, Tor Browser, update/recovery UI, default Forma desktop theme/wallpaper configuration, and first-run setup remain unimplemented.
- A successful Plasma login-manager service start in headless QEMU would not establish visible display output or a successful interactive user login; those require a graphical VM validation step.

## Next milestone

Validate and inspect the captured QEMU VNC framebuffer around Plasma Login Manager startup. Then complete an interactive Wayland login in a disposable VM before marking the desktop usable. Continue to track why systemd does not log graphical-target completion.
