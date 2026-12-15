# Compile-time seams

Game code includes `platform/platform.h` for platform declarations. The PS1 build uses the original
headers and link layout. Native consumers select one compatibility target for the whole game and
supply definitions at the final link. Only the standalone smoke executable links generated stubs.

| Interface          | PS1 default                               | Native consumer                                                                                                                         |
| ------------------ | ----------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------- |
| `platform/sdk.h`   | `platform/psx/sdk.h`                      | Classic uses `platform/native/sdk.h` with the target's include path. A host may select a replacement header with `PLATFORM_SDK_HEADER`. |
| `platform/types.h` | PS1 integer and pointer widths            | Native compiler widths or host-supplied types                                                                                           |
| `platform/mem.h`   | Direct addresses and scratchpad task cell | Classic maps addresses through `PSX_ADDR` and `PSX_GUEST_ADDR`.                                                                         |
| `hooks/runtime.h`  | Original loop, movie and timing           | Classic supplies frame, resume and movie callbacks.                                                                                     |
| `hooks/overlay.h`  | Original transfer and overlay references  | Classic tracks loading. The native generator binds overlay references.                                                                  |
| `hooks/gameplay.h` | Retail gameplay behavior                  | Optional host fix seams (for example battle item rollback).                                                                             |
| `hooks/viewport.h` | Retail bounds                             | Enhanced can select extended horizontal bounds (`DECOMP_FEATURE_WIDESCREEN`).                                                           |
| `hooks/mods.h`     | Identity value and zero event defaults    | Core value/event hooks on `main`; extended mod/QoL hook table (`config/hooks.toml`) on `enhanced` ([mod hooks](mod-hooks.md)).          |
