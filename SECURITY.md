# Security and responsible use policy

## Legal by design

EkoOS is built for learning and for testing devices you own. The project
therefore does **not** ship, and will not accept:

- Jammers or any feature intended to block or disrupt radio communication.
- WiFi deauthentication or similar denial-of-service features.
- Brute-forcing of rolling codes, access systems or other people's credentials.
- Features that raise transmit power above the limits in [docs/legal.md](docs/legal.md).

Transmit features are restricted to ISM bands and to the power levels allowed
for short-range devices.

## Reporting a vulnerability

If you find a security problem in EkoOS (for example a crash from a malformed
file on the SD card or a way to bypass transmit limits), please report it
privately using GitHub's "Report a vulnerability" (private security advisory)
on this repository. Do not open a public issue for it.

Please include:

- EkoOS version or commit
- Board (ISMus One or ISMus Pro)
- Steps to reproduce

We aim to acknowledge reports within 7 days.

## Supported versions

Only the latest release and the `main` branch receive fixes.
