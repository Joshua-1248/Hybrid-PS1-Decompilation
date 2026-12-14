/*
 * Small-data / $gp compiler fingerprint.
 * Keep this C89-compatible for old PSX GCC frontends.
 */
typedef unsigned int u32;

u32 probe_small_word;

void probe_small_reset(void)
{
    probe_small_word = 0;
}

u32 probe_small_get(void)
{
    return probe_small_word;
}
