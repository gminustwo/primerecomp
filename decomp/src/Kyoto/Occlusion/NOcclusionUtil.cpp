#include "Kyoto/Occlusion/NOcclusionUtil.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Occlusion/CQueryDataManager.hpp"
#include "rstl/algorithm.hpp"

namespace NOcclusion {

bool unique_data_type(EQueryDataUsage usage) { return uint(usage) < 3; }

bool verify_unique_data(EUniqueQueryDataCode code) { return code == kUQC_Success; }

bool verify_stream_data(EStreamQueryDataCode code) { return code == kSQC_Success; }

bool code_valid(EQueryCode code) { return code == kQC_Success; }

void init_occlusion_ids(const rstl::vector< TIdVector, TAllocator >& idsOfObjects, const TIndexVector& objects,
                        TIdVector& ids) {
  if (objects.empty()) {
    return;
  }
  ids.clear();
  for (TIndexVector::const_iterator it = objects.begin(); it != objects.end(); ++it) {
    const TIdVector& more = idsOfObjects[ulong(long(*it))];
    ids.insert_into(ids.end(), ulong(long(more.size())), more.begin());
  }
  rstl::sort(ids.begin(), ids.end());
}

TImplMatrix as_impl_matrix(const CMatrix4f& matrix) { return reinterpret_cast< TImplMatrix >(&matrix); }

CMatrix4f to_graphics_matrix(const SProjectionState& projection, const CTransform4f& xf) {
  SProjectionState state = projection;
  state.mNear += -100000000.0f;
  return CGraphicsMath::BuildProjectionMatrix(state) * CGraphicsMath::GetRetroToGfxSpaceTransform() * xf;
}

TImplVector as_impl_vecptr(const CVector3f& v) { return reinterpret_cast< TImplVector >(&v); }

const float (&as_impl_vector(const CVector3f& v))[3] { return *reinterpret_cast< TImplVector >(&v); }

// Takes the result's first two numbers for the pointer, as the game does. Nobody calls it.
const float* to_impl_vector(const CTransform4f& xf, const CVector3f& v) {
  const CVector3f moved = xf * v;
  const float* result;
  __builtin_memcpy(&result, &moved, sizeof(result));
  return result;
}

const CVector3f& to_retro_vector(const TImplVector& v) { return *reinterpret_cast< const CVector3f* >(v); }

} // namespace NOcclusion
