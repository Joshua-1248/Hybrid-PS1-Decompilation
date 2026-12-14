typedef unsigned char u8;
extern volatile u8 gGpByte8009E60C;
extern volatile u8 gGpByte8009E60D;
extern volatile u8 gGpByte8009E60E;
void auto_leaf_80045064(u8 a, u8 b, u8 c)
{
    gGpByte8009E60C = a;
    gGpByte8009E60D = b;
    gGpByte8009E60E = c;
}
