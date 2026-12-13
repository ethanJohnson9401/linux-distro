# Development

## Forma Core

From `forma/`, configure and test the C++20 project:

```sh
cmake -S . -B cmake-build-debug-wsl -G Ninja
cmake --build cmake-build-debug-wsl --target all
ctest --test-dir cmake-build-debug-wsl --output-on-failure
```

## OS image

The Containerfile and `build_files/build.sh` are the image build source. Build
from the repository root using a Fedora bootc capable container engine and
follow its official bootc image build procedure. Do not assume a successful C++
build implies a successful OS image build. The current WSL environment lacks
container daemon access and VM acceleration; use a Linux host or CI for image
and boot tests. Use disposable qcow2 disks for all installer testing.

Disk conversion configuration is under `disk_config/`. Bootc Image Builder is
the existing artifact path for qcow2 and installer ISO outputs.

## CI image validation

`.github/workflows/forma-image-validation.yml` runs CMake/CTest, builds the
Forma OCI image with rootful Podman on `ubuntu-24.04`, validates image labels and
in-image identity files, then creates a QCOW2 with the pinned osbuild
`image-builder-cli` container. A CI-only blueprint adds a serial kernel console
and a disposable account. QEMU uses TCG software emulation, a per-run copy of
UEFI variables, and qcow2 snapshot mode; it expects the serial log to show systemd reaching `graphical.target` and starting Plasma Login Manager. This is a headless service-start smoke test, not proof of visible UI or interactive login.

The workflow never pushes the image or stores the disk image as an artifact.
Build/QEMU diagnostics are retained for seven days. The local `dev/windows-laptop`
branch must be pushed to trigger its branch push event; a manual dispatch is
also available once the workflow file is present on GitHub.
