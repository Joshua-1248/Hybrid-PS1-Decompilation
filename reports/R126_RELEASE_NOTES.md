# R126 — Ordinary visible-room integration and GTE optimization

- 21 ordinary visible-room blocks (244 original instruction sites); native coverage 199/219 blocks and 1,922/1,942 instruction sites. Remaining 20 arithmetic trap sites retain original AOT/micro behavior. Guarded fallback retained.
- Support delayed-load pairs 31578→31580 (r2) and 31794→3179c (r3). Original GTE and store provenance, scheduler boundaries and instruction charges preserved.
- GTE: guarded host leading-zero count, ordinary MVMVA path uses shared matrix-vector helper without a temporary unpacked matrix, constant-row matrix evaluation. Special matrix and far-color behavior unchanged.
- Existing OpenGL backend and settings unchanged. Both normal executables relinked using freshly compiled native/runtime/GTE/frontend/main components and retained unchanged objects.
- 2,944 exact-state room comparisons per compiler/reference mode (11,776 combined), 223 rejection checks per mode (892 combined). Trap fallback and previous room/model/subdivision regressions passed.
- 372,738 GTE comparisons per compiler (745,476 combined) against unchanged R125 GTE test-only source, covering 22 documented commands, 262,144 depth/focal pairs and 65,538 leading-bit cases per compiler. Independent depth/UNR, ordering, MAC, NCLIP and command regressions passed.
- Six retail configurations, 3 passes of 24 frames each, 432 frames total. R125 reference display/RAM/VRAM hashes and timing match. 17 new adapters active, 1,728 calls and 24,608 instructions per 24 frames, plus 56 newly active previous wall-grid calls (896 instructions).
- Total 244 native graphics blocks, 3,515 original sites; 65,466 calls and 1,723,676 instruction executions per tested 24 frames. Historical byte-matching unchanged.
- GTE timing samples include timer overhead and do not establish whole-game speedup. Physical GPU FPS and coverage outside this checkpoint remain unverified.
- Private development build only. Credits and provenance retained; no external renderer code or retail assets incorporated. Public-release rights review outstanding.
