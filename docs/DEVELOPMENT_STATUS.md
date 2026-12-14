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
- Phase 0.3 CI run [49169470946](https://github.com/ethanJohnson9401/linux-distro/actions/runs/49169470946) passed all 32 CTest cases, the Fedora bootc OCI build and content checks, QCOW2 generation, and QEMU TCG startup. The VM log contains the requested `graphical.target` kernel argument and reports Plasma Login Manager started. Run [49180355683](https://github.com/ethanJohnson9401/linux-distro/actions/runs/49180355683) passed image construction and reached the same service-start messages, but the live serial polling loop did not invoke screen capture before timing out. Run [49183527205](https://github.com/ethanJohnson9401/linux-distro/actions/runs/49183527205) invoked the monitor helper after the wait, but QEMU did not create the requested PPM file. The helper works against a disposable local mock Unix-socket monitor; the actual QEMU monitor response will be included in the next diagnostic run. No visible or interactive login is verified. Earlier runs exposed and fixed QEMU option, Plymouth argument, and Qt Quick TCG issues. Image build/lint reports two runtime-directory warnings.

## Limitations

- The WSL environment cannot currently build/run the container image or QEMU VM; use GitHub Actions for those validations.
- Installer, Forma Center, Tor Browser, update/recovery UI, default Forma desktop theme/wallpaper configuration, and first-run setup remain unimplemented.
- A successful Plasma login-manager service start in headless QEMU would not establish visible display output or a successful interactive user login; those require a graphical VM validation step.

## Next milestone

Use the QEMU monitor response to fix the screen dump, inspect the resulting artifact, and complete an interactive Wayland login in a disposable VM before marking the desktop usable. Continue to track why systemd does not log graphical-target completion.
