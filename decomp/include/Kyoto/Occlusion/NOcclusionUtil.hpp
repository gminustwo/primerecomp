#pragma once

#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Occlusion/COcclusionQuery.hpp"

namespace NOcclusion {

typedef const float (*TImplMatrix)[4]; // the names are guesses: how the library takes them
typedef const float (*TImplVector)[3];

bool code_valid(EQueryCode code);
// All ids that belong to those objects, in order.
void init_occlusion_ids(const rstl::vector< TIdVector, TAllocator >& idsOfObjects, const TIndexVector& objects,
                        TIdVector& ids);
TImplMatrix as_impl_matrix(const CMatrix4f& matrix);
CMatrix4f to_graphics_matrix(const SProjectionState& projection, const CTransform4f& xf);
TImplVector as_impl_vecptr(const CVector3f& v);
const float (&as_impl_vector(const CVector3f& v))[3];
const float* to_impl_vector(const CTransform4f& xf, const CVector3f& v);
const CVector3f& to_retro_vector(const TImplVector& v);

} // namespace NOcclusion
