typedef unsigned int u32;
typedef int s32;

extern volatile u32 gCdTestParmnum;

void CD_set_test_parmnum(s32 value) __attribute__((section(".text.cd_set_test_parmnum")));
void CD_set_test_parmnum(s32 value)
{
    gCdTestParmnum = (u32)value;
}
