/* Compiler-sensitive constant-division fingerprint from game_rand16. */
typedef signed int s32;
typedef signed short s16;

s32 probe_rand_step(s32 seed_a, s32 seed_b)
{
    s32 a = (seed_a * 219) % 32749;
    s32 b = (seed_b * 160) % 32143;
    s32 result = a - b;
    if (result <= 0)
        result += 32748;
    return (s16)result;
}
