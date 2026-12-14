/* Self-contained compiler-fingerprint probe; no SDK/libc headers required. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

s8 probe_read_s8(const u8 **p)
{
    s8 v = (s8)**p;
    *p += 1;
    return v;
}

u8 probe_read_u8(const u8 **p)
{
    u8 v = **p;
    *p += 1;
    return v;
}

s16 probe_read_s16le(const u8 **p)
{
    const u8 *s = *p;
    s16 v = (s16)((u16)s[0] | ((u16)s[1] << 8));
    *p = s + 2;
    return v;
}

u16 probe_read_u16le(const u8 **p)
{
    const u8 *s = *p;
    u16 v = (u16)((u16)s[0] | ((u16)s[1] << 8));
    *p = s + 2;
    return v;
}

u32 probe_read_u32le(const u8 **p)
{
    const u8 *s = *p;
    u32 v = (u32)s[0] | ((u32)s[1] << 8) |
            ((u32)s[2] << 16) | ((u32)s[3] << 24);
    *p = s + 4;
    return v;
}
