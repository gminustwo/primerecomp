#pragma once

#include "rstl/optional_object.hpp"
#include "types.h"

class CBakedLightingManager;
class CGraphicsDeviceContext;
class CScene;
class CTransform4f;

namespace NBakedLighting {

// The scene's lighting while a frame is drawn. The name of the field is a guess.
class CBakedLightingFrameDataCache {
public:
  CBakedLightingFrameDataCache(CGraphicsDeviceContext& context, CScene& scene, const CTransform4f& camera,
                               const rstl::optional_object< uchar >& group);

  inline CBakedLightingManager* GetManager() const { return mManager; }

private:
  CBakedLightingManager* mManager; // none when the baked light is off
};
CHECK_SIZEOF(CBakedLightingFrameDataCache, 0x8);

} // namespace NBakedLighting
