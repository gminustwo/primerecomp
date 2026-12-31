#pragma once

#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CTransform4f;
struct SProjectionState;

namespace NOcclusion {

// Where the questions are asked from.
class CQueryCamera {
public:
  CQueryCamera();
  CQueryCamera(const CTransform4f& xf, const SProjectionState& projection); // doesn't look at them
  ~CQueryCamera();

  void Initialize(const CTransform4f& xf, const SProjectionState& projection);
  const CVector3f& GetCameraPosition() const;
  const uchar* GetCameraTransformImpl() const;

private:
  CMatrix4f mWorldToScreen;
  CVector3f mPosition;
  rstl::single_ptr< uchar > mImpl; // stands for the library's transform, never made
};
CHECK_SIZEOF(CQueryCamera, 0x58);

} // namespace NOcclusion
