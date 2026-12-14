#ifndef HYBRID_PC_MUSIC_H
#define HYBRID_PC_MUSIC_H
#include <stdint.h>
#include <stddef.h>
/* Original CD track numbers, not zero-based indices. */
int music_track_path(const char *root, unsigned track, char *out, size_t cap);
int music_probe(const char *path, uint64_t *frames);
int music_check(const char *root);
#endif
