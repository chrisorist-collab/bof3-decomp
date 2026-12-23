# Changelog

All notable changes to the decompilation are documented here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/2.0.0/), and versions follow
[Semantic Versioning](https://semver.org/spec/v2.0.0.html).

This project is source-only and does not publish tagged releases. Notable changes are recorded
under `Unreleased`; consumers such as Classic, Enhanced, and OpenBOF pin commits from `main`
or the `enhanced` integration branch.

## [Unreleased]

### Changed

- Retired the tag-triggered draft-release workflow. The manual packaging workflow now builds
  verified disc-free source archives without creating GitHub releases.
- Added the shared git-cliff configuration and changelog baseline.
