# Level runtime link records

Japanese retail code at `0x80062C00` proves a 64-entry runtime array at
`0x800A5E88`. The index is shifted left by 3 (8-byte stride), then the code
writes a halfword at `+0`, a halfword at `+2`, and a word at `+4`. The same
loop compares the incremented index against literal `0x40`. The next known
object begins exactly at `0x800A6088`, so the range is exactly
`0x200 = 64 * 8` bytes. Retail initializes all 512 bytes to zero.

The record's higher-level semantic role is kept neutral pending further use-site
analysis.
