#ifndef HYBRID_GEOMETRY_PROJECTION_H
#define HYBRID_GEOMETRY_PROJECTION_H
/* Distinct negative markers, using the existing snapshot-compatible tag
 * representation. No reciprocal depth is implied by a repair-only tag. */
#define PC_GEOMETRY_LINK (-1.0)
#define PC_GEOMETRY_SATURATED (-2.0)
#define PC_GEOMETRY_NEAR_LINK (-3.0)
#define PC_GEOMETRY_MODEL_LINK (-4.0)
#define PC_GEOMETRY_FULL_ROOM_LINK (-5.0)
#define PC_GEOMETRY_BILLBOARD_LINK (-6.0)
#define PC_GEOMETRY_NEAR_Z_BASE (-1000000.0)
#define PC_GEOMETRY_COORD_LIMIT 8192
/* Model-only near metadata stores exact signed Q12 camera depth and focal
 * length as a negative, exactly representable integer double. x/y contain
 * homogeneous screen numerators; word remains the original SXY word.
 * Existing room tags occupy a disjoint range. No snapshot layout change. */
#define PC_MODEL_NEAR_BASE 2000000.0
#define PC_MODEL_NEAR_BIAS 268435456LL
#define PC_MODEL_NEAR_MAX (PC_MODEL_NEAR_BASE + 35184372088831.0)
static inline int pc_model_near_decode(double tag,double *z,unsigned *focal){
 if(!(tag<=-PC_MODEL_NEAR_BASE-1 && tag>=-PC_MODEL_NEAR_MAX))return 0;
 double packed=-tag-PC_MODEL_NEAR_BASE;
 uint64_t bits=(uint64_t)packed;
 if((double)bits!=packed || !(bits&65535u))return 0;
 int64_t depth=(int64_t)(bits>>16)-PC_MODEL_NEAR_BIAS;
 if(depth < -65535LL*4096 || depth > 65535LL*4096)return 0;
 *focal=(unsigned)(bits&65535u);*z=depth/4096.0;
 return *z < *focal/2+1;
}
static inline int pc_model_near_tag(double tag){double z;unsigned focal;return pc_model_near_decode(tag,&z,&focal);}
#endif
