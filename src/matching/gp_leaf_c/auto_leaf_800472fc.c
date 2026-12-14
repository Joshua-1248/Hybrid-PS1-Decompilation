typedef unsigned char u8;
extern volatile u8 gGpByte8009E618;
extern volatile u8 gGpByte8009E619;
extern volatile u8 gGpByte8009E61A;
void auto_leaf_800472fc(u8 a, u8 b, u8 c)
{
    gGpByte8009E618 = a;
    gGpByte8009E619 = b;
    gGpByte8009E61A = c;
}
