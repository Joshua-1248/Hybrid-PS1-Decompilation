/* C89-compatible leaf probes recovered from Japanese retail patterns. */
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;

typedef struct ProbeScriptEntry {
    s16 value;
    s16 param;
} ProbeScriptEntry;

typedef struct ProbeECDSubset {
    unsigned char pad00[0x0c];
    const ProbeScriptEntry *anim_cursor;
    s16 anim_timer;
    unsigned char pad12[0x16];
    const ProbeScriptEntry *anim_start;
    unsigned char pad2c[0x20];
    s16 anim_value;
} ProbeECDSubset;

s32 probe_distance_squared_2d(s32 x1, s32 z1, s32 x2, s32 z2)
{
    s32 dx = x2 - x1;
    s32 dz = z2 - z1;
    return dx * dx + dz * dz;
}

void probe_set_anim_script(ProbeECDSubset *ecd, const ProbeScriptEntry *script)
{
    ecd->anim_start = script;
    ecd->anim_cursor = script;
    ecd->anim_value = script->value;
    ecd->anim_timer = script->param;
}
