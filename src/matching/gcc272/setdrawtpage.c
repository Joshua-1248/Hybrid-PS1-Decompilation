typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u32 tag; u32 code; } DR_TPAGE;
void SetDrawTPage(DR_TPAGE *p, int dfe, int dtd, int tpage)
{
    ((u8 *)&p->tag)[3] = 1;
    p->code = 0xe1000000u
            | (dtd ? 0x200 : 0)
            | (dfe ? 0x400 : 0)
            | (tpage & 0x9ff);
}
