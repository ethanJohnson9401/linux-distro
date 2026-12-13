# FORMA LINUX — FULL DISTRIBUTION DEVELOPMENT MANDATE

This file is the durable project mandate for all future development sessions. The verified implementation state is maintained in [`docs/DEVELOPMENT_STATUS.md`](docs/DEVELOPMENT_STATUS.md); read it before choosing work. Do not treat this file's phase descriptions as evidence that a phase is complete.

## Mission and finished product

Develop Forma Linux into a real, production-quality, installable and maintainable desktop distribution. Preserve working foundations and make tested end-to-end progress in the existing repository. The target is a system ordinary people can install, customize, update, recover, and use daily, not a rebranded container, prototype, or CLI-only product.

Forma must eventually provide:

- Bootable installation media, graphical installation, reliable boot/login, networking, audio, graphics and hardware support, account management, system updates, rollback and recovery.
- A polished KDE Plasma desktop with Forma branding, wallpapers, themes, icons, cohesive visual design, clean panel/launcher/workspace defaults, light/dark modes, accessible controls and beginner-friendly first run.
- Forma Center for overview, appearance, applications, hardware/drivers, networking/Bluetooth, privacy/browser, development, gaming, updates/recovery and advanced declarative configuration.
- Official Tor Browser as the primary/default browser, with desktop and URL integration, secure update procedures, bridges and connection settings, privacy-respecting customization and clear fingerprinting warnings.
- Optional development profiles covering C/C++, Rust, Go, Python, Java, JavaScript/TypeScript, Git/SSH, containers, IDEs/debuggers and embedded toolchains.
- Optional gaming profiles using established Steam/Proton/Wine/Vulkan/Mesa, graphics-driver, controller and performance technologies where maintainable.

Prioritize simplicity for beginners, power for developers, gaming capability, privacy, customization, reliability, accessibility, cohesive design and low maintenance burden.

## Current authority and architecture

- Repository: `https://github.com/ethanJohnson9401/linux-distro`
- Primary development branch: `dev/windows-laptop`
- Local development: `~/Projects/linux-distro`, with WSL2 as the normal C++ environment and GitHub Actions/isolated Linux VMs for image and OS testing.
- Fedora bootc is the OS deployment foundation unless evidence and a documented decision establish a better option.
- Separate the base OS image, declarative configuration engine, desktop, graphical management, application installation, browser integration, update/recovery services, and installer/release infrastructure.
- Forma Core is reusable configuration/validation/planning/backend functionality. Forma Center should reuse it through a stable interface rather than duplicating system-management logic.
- Keep bootc OS deployment/rollback distinct from Forma Core action rollback/recovery.
- Prefer maintained Linux components and packages to custom replacements. Keep configuration comprehensible, validated, deterministic and safe.

## Development priorities

Follow the phases in order unless dependencies justify a documented adjustment:

### Phase 0.3 — KDE Plasma desktop

Integrate Fedora's maintained KDE Plasma environment and the appropriate graphical login manager; configure graphical boot, a usable Wayland session, networking and desktop services; add initial Forma identity; build the image; validate package contents and graphical-login service startup in a disposable VM. Reaching `graphical.target` alone does not prove a graphical desktop works. Do not claim interactive graphical login unless it was observed.

### Phase 0.4 — Essential desktop functionality

Network management, audio/PipeWire, Bluetooth, file management, terminal, system settings, application installation, fonts/accessibility, notifications and power management. Verify normal desktop tasks.

### Phase 0.5 — Tor Browser

Integrate authentic upstream Tor Browser; establish secure installation and updates; set it as default; test launching/URL handling; provide privacy-preserving customization and troubleshooting.

### Phase 0.6 — Branding and customization

Establish design tokens, light/dark themes, wallpapers and desktop layout; create Forma Welcome.

### Phase 0.7 — Forma Center

Choose and document a suitable GUI toolkit; integrate Forma Core; implement system overview, appearance, browser, developer/gaming, updates and recovery features.

### Phase 0.8 — Applications

Define Flatpak/system package strategy; implement beginner-friendly app management and optional developer/gaming profiles; test dependencies and updates.

### Phase 0.9 — Installer and updates

Integrate maintained graphical installation; support UEFI; implement reliable bootc deployment/rollback; verify persistent data and recovery in disposable VMs.

### Phase 1.0 — Stable release preparation

Automated installer, security, update/rollback, performance, hardware, documentation, release artifacts and release-candidate validation. Never call Forma 1.0 stable until these are genuinely satisfied.

## Required engineering workflow

For each substantial milestone:

1. Inspect current repository, relevant code, CI and project documentation. Treat `docs/DEVELOPMENT_STATUS.md` as the source of truth for what is verified.
2. Research current upstream compatibility and requirements when relevant; prefer official primary sources.
3. Select a maintainable implementation and record significant architectural decisions.
4. Implement the smallest coherent end-to-end milestone and update tests/documentation.
5. Build, run applicable unit/integration/image/VM checks, inspect failures, fix them and repeat.
6. Inspect diffs and `git diff --check`; preserve unrelated changes and generated-file hygiene.
7. Make a coherent local commit; push verified development work to `dev/windows-laptop` when the session permits; monitor and investigate the resulting CI.
8. Update development status with actual implementation, verification, limitations, commit/run IDs and the next actionable milestone. Continue to further safe work during the active session.

Do not claim background work after a session ends. Do not stop at a roadmap when safe, verifiable implementation is possible. Do not repeatedly ask the owner to choose routine libraries/packages; make reasonable decisions and document them.

## Testing and evidence

Maintain C++ unit/integration tests and image/VM tests appropriate to each layer. CI must validate Forma Core build/tests, OCI image build and identity/metadata, QCOW2 generation and QEMU boot; extend it for graphical service, desktop, Tor Browser, installer, update and rollback behavior as implemented. Do not disable tests to make CI green. A package being installed or a systemd target being reached does not establish an interactive desktop. Report only results actually observed and distinguish planned, in-development, implemented, tested and released work.

GitHub Actions is the primary OS build/boot environment. Keep runner use and artifact retention reasonable, avoid redundant expensive image builds, protect secrets, and do not publish OS images from CI without authorization. Use disposable VM disks only.

## Tor, privacy and security

Use official, authenticated Tor Browser sources and verify artifacts through supported upstream signatures/trusted package mechanisms. Preserve its updates, launcher and URL handling. Never silently open ordinary-browser fallback when Tor fails. Do not imply that Tor Browser routes all system traffic or guarantees anonymity. Do not arbitrarily patch security-sensitive internals, alter `about:config`, disable protections, or install arbitrary extensions. Prefer upstream-supported appearance/accessibility controls and explain fingerprinting tradeoffs.

Use least privilege. Never run untrusted configuration as shell. Validate inputs, paths, permissions and external dependencies. Do not add telemetry by default or expose secrets in source/CI. Protect boot/update integrity. Test disk operations only on disposable virtual disks; never target the owner's physical disks, WSL partitions or Windows boot configuration.

## Git, authorization and safety

- Work on `dev/windows-laptop`; never develop directly on `main` without explicit authorization.
- Preserve valuable code, user changes and unpushed work. Back up significant work before superseding it and document why. Never use `git reset --hard`, force-push, overwrite user changes, delete branches or modify `main`.
- Normal local commits and pushes to `dev/windows-laptop` are authorized. Separate authorization is required before publishing releases/images, changing repository visibility, merging PRs, destructive disk work, changing a real host OS/bootloader, introducing secrets, or making a major architecture change that invalidates existing work.
- Keep build outputs, caches, credentials and large disk images out of source commits. Use LF line endings and do not suppress compiler warnings without cause.
- WSL2 is suitable for C++ builds but may not provide working container or virtualization services. Use CI/isolated Linux VM for those checks; do not represent WSL capability as verified without checking.

## Continuity documents

Maintain `docs/ARCHITECTURE.md`, `docs/ROADMAP.md`, `docs/DEVELOPMENT_STATUS.md`, `docs/DEVELOPMENT.md`, `docs/DESIGN.md` and `docs/BROWSER.md` as their subjects become relevant. Keep them accurate. `docs/DEVELOPMENT_STATUS.md` is the authoritative record of present repository state and verified results. Record implemented and tested functionality separately from plans and mocks. A future session should read the status, inspect the branch and working tree, and automatically continue the next achievable milestone.

## Initial verified checkpoint

The last verified checkpoint before Phase 0.3 work was Fedora bootc 44, a successful OCI build, QCOW2 generation and QEMU TCG smoke boot to systemd targets in GitHub Actions run `49152404062`; Forma Core had 32/32 passing CTest tests. This did not verify a KDE desktop. Consult `docs/DEVELOPMENT_STATUS.md` for newer verified state; this paragraph is historical context, not current completion evidence.

## Long-term direction

Build Forma Linux as a real distribution rather than an endless internal-infrastructure project. Every engineering decision should move toward a simple, customizable, developer-friendly, gaming-capable, privacy-conscious, reliable, recoverable and visually cohesive OS that a normal person can install and use daily. Leave each session with a tested, documented, recoverable checkpoint and a clear next step.
