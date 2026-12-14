# Forma Linux Roadmap

Status labels describe evidence: **Implemented** means code/config exists;
**Tested** means the named check passed; **Planned** means not implemented.

## Foundation

- **Implemented, tested:** C++20 configuration and action-planning core; 32
  CTest cases pass, including system, CPU, and memory inspection.
- **In progress:** minimal Fedora bootc-based Forma image with release branding.
- **Planned:** reproducible OCI build and disposable VM boot verification.

## Operating system preview

- **Verified:** Phase 0.2 Fedora bootc image built in GitHub Actions; QCOW2
  generated and QEMU TCG reached systemd targets (run 49152404062). This was a
  boot smoke test without a desktop.
- **Tested, incomplete:** Phase 0.3 Fedora KDE image builds and its QCOW2 boots
  under QEMU TCG; Plasma Login Manager starts with `graphical.target` requested
  (CI run 49169470946). Run 49180355683 did not create the screenshot because
  the live serial poll did not trigger the capture helper. The capture is now
  scheduled after the bounded wait, but still needs CI verification. Target
  completion and an interactive login have not been verified.
- **Next:** inspect the captured graphical output and complete an actual
  interactive Wayland login in a disposable VM; then verify desktop essentials,
  persistence, bootc status/update/rollback and recovery documentation.

## User experience and applications

5. Provision official Tor Browser with signature/source verification, default
   browser registration, and no automatic non-Tor fallback.
6. Implement a brief, skippable first-run experience and Forma Center, reusing
   validated Forma Core behavior.
7. Add optional developer and gaming profiles with explicit package and update
   semantics.

## Installation and releases

8. Validate installer media only in disposable VMs and test secure defaults.
9. Establish signed image publication, update channels, rollback tests, release
   notes, and support policy.

## Release gate

Do not call the image bootable until a real VM boot test passes. Do not call a
feature released based only on an interface, mock, or source-level assertion.
