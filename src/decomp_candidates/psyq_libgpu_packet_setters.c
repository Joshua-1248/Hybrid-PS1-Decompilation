/*
 * Source-oriented reconstructions of the small Psy-Q LIBGPU primitive packet
 * initializers.  The packet pointer is volatile to preserve the SDK's
 * header-byte write order exactly; the source write order matches the retail SDK behavior.  Current Clang 17
 * preserves the instruction order but allocates the immediate temporary in $at
 * rather than retail's $v0, so these remain non-matching candidates.
 */
typedef unsigned char u8;

#define PACKET_SETTER(fn, sec, len, code) \
    void fn(volatile u8 *p) __attribute__((section(".text." sec))); \
    void fn(volatile u8 *p) { p[3] = (u8)(len); p[7] = (u8)(code); }

PACKET_SETTER(SetPolyF3,  "setpolyf3",  4, 0x20)
PACKET_SETTER(SetPolyFT3, "setpolyft3", 7, 0x24)
PACKET_SETTER(SetPolyG3,  "setpolyg3",  6, 0x30)
PACKET_SETTER(SetPolyGT3, "setpolygt3", 9, 0x34)
PACKET_SETTER(SetPolyF4,  "setpolyf4",  5, 0x28)
PACKET_SETTER(SetPolyFT4, "setpolyft4", 9, 0x2c)
PACKET_SETTER(SetPolyG4,  "setpolyg4",  8, 0x38)
PACKET_SETTER(SetPolyGT4, "setpolygt4", 12, 0x3c)
PACKET_SETTER(SetSprt8,   "setsprt8",   3, 0x74)
PACKET_SETTER(SetSprt16,  "setsprt16",  3, 0x7c)
PACKET_SETTER(SetSprt,    "setsprt",    4, 0x64)
PACKET_SETTER(SetTile1,   "settile1",   2, 0x68)
PACKET_SETTER(SetTile8,   "settile8",   2, 0x70)
PACKET_SETTER(SetTile16,  "settile16",  2, 0x78)
PACKET_SETTER(SetTile,    "settile",    3, 0x60)
PACKET_SETTER(SetLineF2,  "setlinef2",  3, 0x40)
PACKET_SETTER(SetLineG2,  "setlineg2",  4, 0x50)
