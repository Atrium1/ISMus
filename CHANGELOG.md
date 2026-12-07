# Changelog

All notable changes to this project are documented here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the project uses
[Semantic Versioning](https://semver.org/).

## [Unreleased]

### Added

- Repository scaffolding: READMEs (English and Turkish), licenses (REUSE),
  contribution guidelines, security policy.
- Documentation skeleton: pinout for ISMus One and Pro, build guides, legal
  and LiPo safety notes, dated cost tables.
- Bills of materials for ISMus One and Pro with Turkish suppliers
  (prices dated 2026-12-07).
- CI workflows: firmware build for both boards, host tests, REUSE lint,
  docs lint, asset freshness, KiCad and enclosure checks.
- EkoOS skeleton (ESP-IDF): board definitions, HAL, services, UI shell, app
  registry, Eko animation service with placeholder frames.
- `tools/eko_export.py` for Eko sprite generation.
