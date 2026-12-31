#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CAABox2i;
class CCameraSceneNode;
struct SProjectionState;

namespace NRenderDebugDefaults {
extern const uint skLevelOfDetailMinForHandheld;
}

// Models that are far away are drawn with less detail.
namespace NModelLod {
uint GetPixelThreshold(uint level);

// What the choice of the level of detail depends on. The names of the fields are guesses.
class CPickParams {
public:
  CPickParams(const CTransform4f& camera, const SProjectionState& projection, uint viewportHeight);
  ~CPickParams();

  void BuildProjectivePixelThresholds(const SProjectionState& projection, uint viewportHeight);

  inline CVector3f GetCameraPosition() const { return mCamera.GetTranslation(); }

  CTransform4f mCamera;
  // For each level but the last the square of how many times its radius a model has to be away to be smaller than that
  // many pixels. None for cameras without perspective.
  rstl::reserved_vector< float, 3 > mDistances;
  uint mBias; // added to the level
  uint mMinLevel;
  float mDistanceScale;
};
CHECK_SIZEOF(CPickParams, 0x4c);

CPickParams BuildParamsFromCameraAndContext(const CCameraSceneNode& camera);
CPickParams BuildParamsFromCameraAndViewport(const CCameraSceneNode& camera, const CAABox2i& viewport);
CPickParams BuildParamsFromProjectionAndViewport(const CTransform4f& camera, const SProjectionState& projection,
                                                 const CAABox2i& viewport);
} // namespace NModelLod
