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
- Workflow YAML parses, `build_files/build.sh` passes `bash -n`, and `git diff --check` passes.
- The last confirmed OCI/QCOW2/QEMU boot was the Phase 0.2 base image in GitHub Actions [run 49152404062](https://github.com/ethanJohnson9401/linux-distro/actions/runs/49152404062), commit `52a13439fd543b72aea3204b9b81078aaf4752b4`. It reached systemd targets but had no desktop.
- Phase 0.3 image package/content checks and QCOW2 generation passed in CI runs 49154482028, 49156676134 and 49159031174. Run 49154482028 timed out before graphical target; run 49156676134 did not start QEMU due to a malformed QEMU option. Run 49159031174 booted but exposed invalid comma-separated Plymouth masks and a Qt Quick render-thread segfault under TCG. The CI-only blueprint is being updated with individually repeated systemd masks, Plymouth disabled, and Qt Quick software rendering. No Plasma login service startup or interactive login is verified.

## Limitations

- The WSL environment cannot currently build/run the container image or QEMU VM; use GitHub Actions for those validations.
- Installer, Forma Center, Tor Browser, update/recovery UI, default Forma desktop theme/wallpaper configuration, and first-run setup remain unimplemented.
- A successful Plasma login-manager service start in headless QEMU would not establish visible display output or a successful interactive user login; those require a graphical VM validation step.

## Next milestone

Re-run Phase 0.3 GitHub Actions after fixing CI kernel arguments and the emulated Qt Quick renderer; inspect serial boot output and fix any remaining guest boot issue. If the VM reaches `graphical.target` and starts Plasma Login Manager, record only that service-start result. Then arrange graphical output and interactive Wayland login validation in a disposable VM before marking the desktop usable.
