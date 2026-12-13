# Forma Linux Design

## Direction

Forma's desktop uses KDE Plasma as its initial foundation. The visual system should feel calm, deliberate, accessible and customizable while retaining familiar KDE controls and settings. Prefer supported Plasma configuration and theme mechanisms over patches to desktop internals.

## Initial visual identity

The first preview uses a midnight-blue background, teal-to-blue flowing forms and a geometric Forma mark. The wallpaper source is `system_files/usr/share/backgrounds/forma/forma-horizon.svg`, installed at `/usr/share/backgrounds/forma/forma-horizon.svg`. Forma release identity and login messaging identify the preview as 0.2. This asset's presence does not yet mean it is selected as the default wallpaper.

## Design tokens (initial proposal)

- Deep background: `#101c35`
- Raised blue: `#17284a`
- Accent teal: `#35c9bd`
- Accent blue: `#77a9ff`
- Foreground: `#f3f7ff`

These are starting values for branding, not a complete accessibility-validated theme. Maintain contrast and respect Plasma's light/dark and system accessibility controls.

## Next design work

1. Validate the image and capture Plasma login/session output in a VM.
2. Select a supported Plasma Look-and-Feel/theme strategy and make the Forma wallpaper a deliberate default for newly created users.
3. Test readable contrast, scaling, keyboard navigation, screen reader compatibility and light/dark behavior.
4. Develop the skippable Forma Welcome experience after networking, accounts and essential desktop services are validated.
