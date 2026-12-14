#include "game/random.h"

/*
 * Source-oriented reconstruction of JP 0x80032DD4.
 * The retail compiler strength-reduces both constant modulus operations into
 * multiply-high sequences; these constants reproduce the observed arithmetic.
 */
extern s32 g_RandSeedA;
extern s32 g_RandSeedB;

s16 game_rand16_candidate(void)
{
    s32 a = (g_RandSeedA * 219) % 32749;
    s32 b = (g_RandSeedB * 160) % 32143;
    s32 result;

    g_RandSeedA = a;
    g_RandSeedB = b;
    result = a - b;
    if (result <= 0)
        result += 32748;

    return (s16)result;
}
