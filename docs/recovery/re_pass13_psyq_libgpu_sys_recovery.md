# Pass 13 — Psy-Q libgpu SYS recovery

The Japanese 5.877 executable contains a contiguous Psy-Q `libgpu` system block immediately after the primitive helper run. This pass promotes the unambiguous portion from `0x8006F650` through `0x80070A7C`.

Identification is based on three independent signals: (1) the exact canonical libgpu SYS/P37 export order, (2) embedded Sony debug/function-name strings in this executable, and (3) implementation-level behavior such as DRAWENV/DISPENV copy sizes, rectangle validation, GPU command construction, and ordering-table submission.

| Address | Size | Symbol | Evidence |
|---:|---:|---|---|
| `0x8006F650` | `276` | `DumpDrawEnv` | Psy-Q libgpu P37/SYS; embedded draw-environment diagnostic strings and standard module order |
| `0x8006F764` | `172` | `DumpDispEnv` | Psy-Q libgpu P37/SYS; embedded display-environment diagnostic strings and standard module order |
| `0x8006F810` | `388` | `ResetGraph` | Psy-Q libgpu SYS; embedded ResetGraph diagnostic and standard SYS order |
| `0x8006F994` | `276` | `SetGraphReverse` | Psy-Q libgpu SYS; embedded SetGraphReverse diagnostic |
| `0x8006FAA8` | `100` | `SetGraphDebug` | Psy-Q libgpu SYS; embedded SetGraphDebug diagnostic |
| `0x8006FB0C` | `172` | `SetGraphQueue` | Psy-Q libgpu SYS; embedded SetGrapQue diagnostic; export name is SetGraphQueue |
| `0x8006FBB8` | `16` | `GetGraphType` | Psy-Q libgpu SYS; 16-byte getter in canonical SYS sequence |
| `0x8006FBC8` | `16` | `GetGraphDebug` | Psy-Q libgpu SYS; 16-byte getter in canonical SYS sequence |
| `0x8006FBD8` | `92` | `DrawSyncCallback` | Psy-Q libgpu SYS; embedded DrawSyncCallback diagnostic |
| `0x8006FC34` | `156` | `SetDispMask` | Psy-Q libgpu SYS; embedded SetDispMask diagnostic |
| `0x8006FCD0` | `108` | `DrawSync` | Psy-Q libgpu SYS; embedded DrawSync diagnostic |
| `0x8006FD3C` | `296` | `gpu_check_rect` | Psy-Q libgpu SYS local rectangle validator; emits %s:bad RECT diagnostic |
| `0x8006FE64` | `148` | `ClearImage` | Psy-Q libgpu SYS; calls rectangle validator with embedded ClearImage name |
| `0x8006FEF8` | `156` | `ClearImage2` | Psy-Q libgpu SYS; paired extended ClearImage variant in canonical SYS sequence |
| `0x8006FF94` | `100` | `LoadImage` | Psy-Q libgpu SYS; calls rectangle validator with embedded LoadImage name |
| `0x8006FFF8` | `100` | `StoreImage` | Psy-Q libgpu SYS; calls rectangle validator with embedded StoreImage name |
| `0x8007005C` | `196` | `MoveImage` | Psy-Q libgpu SYS; embedded MoveImage name and canonical SYS sequence |
| `0x80070120` | `184` | `ClearOTag` | Psy-Q libgpu SYS; embedded ClearOTag diagnostic |
| `0x800701D8` | `152` | `ClearOTagR` | Psy-Q libgpu SYS; embedded ClearOTagR diagnostic |
| `0x80070270` | `96` | `DrawPrim` | Psy-Q libgpu SYS; canonical position and GPU packet submission semantics |
| `0x800702D0` | `116` | `DrawOTag` | Psy-Q libgpu SYS; embedded DrawOTag diagnostic |
| `0x80070344` | `260` | `PutDrawEnv` | Psy-Q libgpu SYS; embedded PutDrawEnv diagnostic and DRAWENV command construction |
| `0x80070448` | `284` | `DrawOTagEnv` | Psy-Q libgpu SYS; embedded DrawOTagEnv diagnostic |
| `0x80070564` | `56` | `GetDrawEnv` | Psy-Q libgpu SYS; copies 0x5C-byte current DRAWENV and returns destination |
| `0x8007059C` | `1192` | `PutDispEnv` | Psy-Q libgpu SYS; builds display-mode GPU commands then copies 0x14-byte DISPENV to current environment |
| `0x80070A44` | `56` | `GetDispEnv` | Psy-Q libgpu SYS; copies 0x14-byte current DISPENV and returns destination |

Notable structural confirmations:

- `GetDrawEnv` copies exactly `0x5C` bytes from the current draw environment and returns the destination pointer.
- `GetDispEnv` copies exactly `0x14` bytes from the current display environment and returns the destination pointer.
- `PutDispEnv` constructs GPU display commands and snapshots the 0x14-byte `DISPENV` into the library current-environment state.
- `gpu_check_rect` is kept as a Sony-library local/helper name rather than being attributed to MotiveTime; its `%s:bad RECT` diagnostic directly exposes its role.
- The executable itself contains names such as `ResetGraph`, `SetGraphReverse`, `SetGraphDebug`, `SetGrapQue`, `DrawSyncCallback`, `SetDispMask`, `DrawSync`, `ClearImage`, `LoadImage`, `StoreImage`, `MoveImage`, `ClearOTag`, `DrawOTag`, `PutDrawEnv`, `DrawOTagEnv`, and `PutDispEnv`.

No Sony source implementation has been copied into the project. Exact assembly bytes are generated only from the user-supplied Japanese executable; external library inventories/documentation are used for identification and provenance.
