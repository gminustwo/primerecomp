#pragma once

#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CLightSceneNode;

// A piece of the picture and the lights that reach it. The names of the fields are guesses.
struct SRenderPass_Deferred_LightTile {
  CFrustumPlanes mFrustum;
  rstl::vector< const CLightSceneNode* > mLights;
};
CHECK_SIZEOF(SRenderPass_Deferred_LightTile, 0xe0);
