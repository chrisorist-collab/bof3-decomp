# CI runners

CI runs on the self-hosted Linux x64 runner selected by `SELF_HOSTED_LINUX_RUNNER`. GitHub-hosted
runners are only a fallback for untrusted fork pull requests.

## Runner policy

- Trusted runs (`push`, `workflow_dispatch`, reusable `workflow_call`) use
  `vars.SELF_HOSTED_LINUX_RUNNER`. An unset variable skips the job; it never falls back silently
  to GitHub-hosted.
- Pull requests from forks run on `ubuntu-24.04` and never run on self-hosted runners.
- Third-party actions stay pinned to a full commit SHA.

## Self-hosted environment

The self-hosted image already provides CMake, Ninja, ccache, `uv`/`uvx`, Python 3.12+, and
dprint, with persistent caches. Workflows skip `astral-sh/setup-uv`,
`dprint/check`, and ccache cache actions on `runner.environment == 'self-hosted'`, and use the
preinstalled tools and persistent ccache instead. `HEAVY_JOBS=2` matches the runner's CPU and memory
limits.

Toolchain downloads and the `~/.cache/bof3-cc` caches still use `actions/cache` so they survive
on the ephemeral self-hosted workspace.

## Workflows

| Workflow      | Runner selection                                       | Coverage                                                         |
| ------------- | ------------------------------------------------------ | ---------------------------------------------------------------- |
| `ci.yml`      | `SELF_HOSTED_LINUX_RUNNER`; fork PRs on `ubuntu-24.04` | disc-free checks, docs-only classification                       |
| `pr.yml`      | `SELF_HOSTED_LINUX_RUNNER`; fork PRs on `ubuntu-24.04` | PR title/body rules                                              |
| `release.yml` | `SELF_HOSTED_LINUX_RUNNER`                             | manual source verification and packaging (no release publishing) |

The retail-disc `check` target is still local-only; CI runs the disc-free checks.
