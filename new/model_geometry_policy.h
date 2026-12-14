#ifndef HYBRID_MODEL_GEOMETRY_POLICY_H
#define HYBRID_MODEL_GEOMETRY_POLICY_H
#include <stdlib.h>
/* R104: model silhouette recovery is not the same operation as joining
 * room surfaces. Preserve the original model coverage by default. The
 * old experimental model-hole behavior remains available for diagnosis,
 * with an explicit process-start opt-in. */
static inline int pc_legacy_model_hole_repair(void){
 static int cached=-1;
 if(cached<0){const char *s=getenv("HYBRID_LEGACY_MODEL_HOLES");cached=s&&s[0]=='1'&&!s[1];}
 return cached;
}
#endif
