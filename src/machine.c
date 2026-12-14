/* Machine-level reset used for the guest's LoadExec soft reset. */
#include "runtime.h"
#include "gpu_window.h"
#include "audio.h"
#include "pad.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

void bios_reset(void);
static char exe_path[4096];

void machine_set_exe(const char *path) { snprintf(exe_path, sizeof exe_path, "%s", path); }

/* Power-on state with the same authenticated executable. Host settings
 * (audio sink, controller input, disc root) are kept. */
int machine_reset(H *h)
{
    gpu_native_sync(h);
    cdrom_free(h);
    bios_reset();
    audio_reset();
    pad_reset();
    memset(h, 0, sizeof *h);
    if (!exe_path[0] || !load_exe(h, exe_path))
        return 0;
    h->timing_active = 1;
    h->limit = UINT64_MAX;
    return 1;
}
