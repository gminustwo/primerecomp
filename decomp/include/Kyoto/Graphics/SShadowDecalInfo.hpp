#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/Graphics/NCustomRender.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class ISceneNodeHandle;

enum EShadowDecalMode { kSDM_Unknown0, kSDM_Unknown1, kSDM_ScreenSpace };

// What a shadow decal shows, and where. The names of the fields are guesses, most after CShadowDecalSceneNode's functions.
struct SShadowDecalInfo {
  typedef rstl::reserved_vector< rstl::rc_ptr< ISceneNodeHandle >, 2 > TCasters;

  SShadowDecalInfo();
  SShadowDecalInfo(EShadowDecalMode mode, const COBBox& shadowBox, float opacity, float fadeOutStart, float depthBiasPush,
                   const NCustomRender::SShadowMapLodParams& lodParams, TCasters&& casters, const CAABox& casterBox,
                   const COBBox& casterOBBox, float xcc, bool xd0, bool xd1, bool xd2);

  EShadowDecalMode mMode;
  COBBox mShadowBox;
  float mOpacity;
  float mFadeOutStart;
  float mDepthBiasPush;
  NCustomRender::SShadowMapLodParams mLodParams;
  TCasters mCasters;
  CAABox mCasterBox;
  COBBox mCasterOBBox;
  float xcc_;
  bool xd0_;
  bool xd1_;
  bool xd2_;
};
CHECK_SIZEOF(SShadowDecalInfo, 0xd8);
