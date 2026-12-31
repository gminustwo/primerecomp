#pragma once

#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CTransform4f;
class CVector3f;
struct SProjectionState;

namespace NOcclusion {

// The parts of the sun's shadow map. Only their number is ever set.
class CCascadeData {
public:
  CCascadeData();
  ~CCascadeData();

  void Initialize(const rstl::vector< CTransform4f >& transforms, const rstl::vector< SProjectionState >& projections,
                  const CVector3f& cameraPosition);
  bool IsValid() const;
  void SetCount(int count);
  int GetCount() const;
  const CTransform4f* const* Data() const;

private:
  enum { kMaxCascades = 4 };

  int mCount;
  rstl::reserved_vector< rstl::single_ptr< CTransform4f >, kMaxCascades > mTransforms;
  rstl::reserved_vector< const CTransform4f*, kMaxCascades > mPointers;
};
CHECK_SIZEOF(CCascadeData, 0x58);

} // namespace NOcclusion
