typedef int s32;
typedef signed short s16;
typedef struct { unsigned char pad[0x28]; s32 value28; } HybridEvtValueSource;
extern volatile s16 gEvtHandler068Value;
s32 evt_handler_068(HybridEvtValueSource *src)
{
    s32 value = src->value28;
    gEvtHandler068Value = (s16)value;
    return value;
}
