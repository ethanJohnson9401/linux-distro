# Forma Linux Roadmap

Status labels describe evidence: **Implemented** means code/config exists;
**Tested** means the named check passed; **Planned** means not implemented.

## Foundation

- **Implemented, tested:** C++20 configuration and action-planning core; 32
  CTest cases pass, including system, CPU, and memory inspection.
- **In progress:** minimal Fedora bootc-based Forma image with release branding.
- **Planned:** reproducible OCI build and disposable VM boot verification.

## Operating system preview

1. Build and lint the minimal image on CI or a Linux host with Podman/Docker.
2. Produce qcow2 via Bootc Image Builder and boot a disposable VM.
3. Verify persistence, systemd startup, bootc status/update/rollback, and
   recovery documentation.
4. Integrate KDE Plasma as a separate, tested image layer and apply Forma
   branding and accessible default settings.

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
