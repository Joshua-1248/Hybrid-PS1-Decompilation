#include "game/fx.h"

/* JP 0x800334A8. Excellent historical-compiler probe. */
void fx_deactivate_candidate(HybridFX *fx)
{
    fx->type = 0;
}
