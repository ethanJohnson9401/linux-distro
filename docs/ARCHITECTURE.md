# Forma Linux Architecture

## Current implementation

Forma is currently a Fedora bootc image project with a C++20 `forma/` core
library. The image is built from `quay.io/fedora/fedora-bootc:44`; the Containerfile
copies `system_files/` into the image and runs `build_files/build.sh`. The C++
library provides YAML configuration loading and validation, deterministic
planning, simulated/backend execution, recovery support, and read-only system,
CPU, and memory inspection. It is not yet wired to privileged OS services.

The Phase 0.3 image adds Fedora's maintained KDE desktop environment, Plasma Login Manager, NetworkManager integration, and a Forma wallpaper asset. Image and VM validation are being extended to check these services; a graphical service starting is not evidence of an interactive desktop. The image still has no installer, Forma Center, browser, or Forma-managed update workflow.

## Deployment layers

1. **Base image:** Fedora bootc supplies the host OS and image deployment model.
2. **Forma image customizations:** `Containerfile`, `build_files/`, and
   `system_files/` are the source of truth for packages, files, and systemd
   configuration embedded in an image.
3. **Disk artifacts:** Bootc Image Builder consumes the OCI image and the
   checked-in `disk_config/` configuration to produce VM or installer media.
4. **Forma Core:** the C++ library validates declarative intent and plans
   actions. It must remain separate from OS image deployment and only gain
   privileged service integration through an explicit, least-privilege API.
5. **Desktop and applications:** Fedora's `kde-desktop-environment` is the maintained package environment. Forma explicitly uses Fedora 44's `plasma-login-manager` and keeps desktop configuration in image-managed files. This remains an early preview; usability, accessibility, hardware and interactive login require real VM/user validation.

## Browser and privacy

Tor Browser is the intended default browser. It is not yet packaged or
configured. Provisioning must use an authenticated upstream distribution or
trusted package, preserve upstream update and signature verification, register
the desktop launcher and browser MIME defaults, and never silently fall back to
a non-Tor browser. Forma must not patch fingerprint-sensitive internals.
Browser Center should expose supported appearance, security level, and bridge
controls while explaining privacy tradeoffs.

## Image reproducibility and validation

Build a local OCI image from the repository's root with the documented build
tool, then run `bootc container lint` (already part of the Containerfile).
Bootable qcow2 and Anaconda ISO artifacts are produced separately by Bootc Image
Builder using `disk_config/`. Image build success does not establish successful
VM boot; boot validation must run in a disposable VM with a disposable disk.
Never point installer testing at a host disk.

## Decisions

- **Fedora bootc base:** retained as the distribution foundation; avoid an
  unrelated package-manager or kernel implementation.
- **KDE direction:** preferred candidate, not yet integrated. Validate on a
  real boot before declaring the desktop selected.
- **Tor Browser:** default-browser product requirement; implementation awaits a
  verifiable provisioning/update path.
- **Forma Core:** remains the configuration and planning layer; bootc handles
  immutable OS image deployment and rollback as a separate recovery layer.

## KDE integration decision (Phase 0.3)

Use Fedora's `kde-desktop-environment` DNF group rather than maintaining an incomplete hand-selected Plasma dependency list. Fedora 44 is moving KDE variants to Plasma Login Manager; the image explicitly installs `plasma-login-manager` and `kcm-plasmalogin`, force-enables `plasmalogin.service`, sets `graphical.target`, and enables NetworkManager. CI checks package/session presence and observes the graphical target plus login-manager startup under QEMU TCG. This validates system service startup only, not visual output or successful user login. The image includes a Forma SVG wallpaper asset; defaulting it for new graphical accounts remains a follow-up branding task.

References: [Fedora's bootc desktop build guide](https://fedoramagazine.org/building-your-own-atomic-bootc-desktop/), [Fedora KDE Plasma Login Manager change](https://fedoraproject.org/wiki/Changes/PlasmaLoginManager), [Fedora 44 Plasma Login Manager package](https://packages.fedoraproject.org/pkgs/plasma-login-manager/plasma-login-manager/fedora-44.html).
