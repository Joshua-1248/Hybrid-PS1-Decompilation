typedef signed short s16;
extern volatile s16 gRuntimeHalfword800F5428;
void SsSetStereo(void)
{
    gRuntimeHalfword800F5428 = 0;
}
