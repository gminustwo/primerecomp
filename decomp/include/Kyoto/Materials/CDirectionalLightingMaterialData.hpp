#pragma once

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Materials/CLightMaterialData.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Materials/CShadowMaterialData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"

class CLightSceneNode;

// A directional light's shadow map for the shader. The names of the fields are guesses.
struct SDirectionalLightShadowMapData {
  static const int kMaxCascades = 4;

  SDirectionalLightShadowMapData();

  ulong mTexture;
  ulong x8_;
  CVector4f mRect;
  CVector4f mCascadeRanges;
  CMatrix4f mViewToShadowMap0;
  CMatrix4f mViewToShadowMap1;
  CMatrix4f mViewToShadowMap2;
  CMatrix4f mViewToShadowMap3;
  CVector2f mDecayRange;
  ulong x138_;
  CColor4f mColor;
};
CHECK_SIZEOF(SDirectionalLightShadowMapData, 0x150);

// The directional lights of a view, with and without shadow maps.
class CDirectionalLightingMaterialData : public CMaterialData {
public:
  typedef CLightMaterialData::SCachedLight SCachedLight;

  struct SDirectionalLights {
    SDirectionalLights();

    rstl::vector< const CLightSceneNode* > mNodes;
    rstl::vector< SCachedLight > mLights;
  };
  struct SDirectionalShadowMapLights {
    SDirectionalShadowMapLights();
    SDirectionalShadowMapLights(SDirectionalShadowMapLights&& other) = default;
    ~SDirectionalShadowMapLights();

    SDirectionalShadowMapLights& operator=(SDirectionalShadowMapLights&& other);

    rstl::vector< const CLightSceneNode* > mNodes;
    rstl::vector< SCachedLight > mLights;
    rstl::vector< SDirectionalLightShadowMapData > mShadowMapData;
    rstl::vector< rstl::auto_ptr< CShadowMaterialData > > mShadows;
    rstl::ncrc_ptr< CGraphicsTextureToken > mDitherTexture;
    rstl::ncrc_ptr< CGraphicsTextureToken > mSharedTexture;
    rstl::rc_ptr< CGraphicsTextureSampler > mSharedSampler;
  };

  CDirectionalLightingMaterialData(EMaterialDataId id);
  CDirectionalLightingMaterialData(CDirectionalLightingMaterialData&& other);
  ~CDirectionalLightingMaterialData() override;

  CDirectionalLightingMaterialData& operator=(CDirectionalLightingMaterialData&& other);

  const SDirectionalLights& GetDirectionalLights() const;
  void SetDirectionalLights(SDirectionalLights&& lights);
  const SDirectionalShadowMapLights& GetDirectionalShadowMapLights() const;
  void SetDirectionalShadowMapLights(SDirectionalShadowMapLights&& lights);

private:
  SDirectionalLights mLights;
  SDirectionalShadowMapLights mShadowMapLights;
};
CHECK_SIZEOF(CDirectionalLightingMaterialData, 0xa0);
