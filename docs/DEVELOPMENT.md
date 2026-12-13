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
