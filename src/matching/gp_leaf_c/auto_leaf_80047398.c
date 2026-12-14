typedef unsigned char u8;
extern volatile u8 gGpByte8009E61C;
extern volatile u8 gGpByte8009E61D;
extern volatile u8 gGpByte8009E61E;
void auto_leaf_80047398(u8 a, u8 b, u8 c)
{
    gGpByte8009E61C = a;
    gGpByte8009E61D = b;
    gGpByte8009E61E = c;
}
