typedef unsigned int u32;
void CatPrim(u32 *p0, u32 *p1)
{
    p0[0] = (p0[0] & 0xff000000u) | ((u32)p1 & 0x00ffffffu);
}
