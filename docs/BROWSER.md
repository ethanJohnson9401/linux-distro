# Browser and Privacy

## Product requirement

Tor Browser is intended to be Forma Linux's primary/default browser. It is not yet installed or configured in the image. Do not claim otherwise.

## Integration requirements

- Use official Tor Browser distribution channels and verify downloads using upstream-supported signatures or trusted packaging.
- Preserve upstream update and security behavior; test updates and launcher/URL integration.
- Make Tor the default browser only after working installation and registration are tested. Never silently fall back to an ordinary browser when Tor cannot connect.
- Do not imply that Tor Browser routes other applications through Tor or guarantees anonymity.
- Keep fingerprinting defenses enabled. Do not patch security-sensitive internals, silently change `about:config`, or install arbitrary extensions. Prefer upstream-supported appearance and accessibility options, and explain fingerprinting tradeoffs.
- Provide supported security-level, bridge and connection troubleshooting access.

## Status

Provisioning source, signature verification, update ownership, launcher/MIME defaults and browser customization remain unimplemented. Select and document an update strategy before packaging the browser.
