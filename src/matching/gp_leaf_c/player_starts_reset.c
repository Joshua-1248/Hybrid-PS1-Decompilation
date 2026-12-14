typedef int s32;
extern volatile s32 gPlayerStartCount;
void player_starts_reset(void)
{
    gPlayerStartCount = 0;
}
