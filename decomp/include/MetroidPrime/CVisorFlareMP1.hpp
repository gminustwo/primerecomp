#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CStreamedGeometrySceneNodeMPTProxy.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CActorMP1;
class CGameRenderCommandState;
class CStateManager;
class CTransform4f;
class CVector3f;

// Glares around a light, drawn over what the visor shows.
class CVisorFlareMP1 {
public:
  enum EBlendMode {
    kBM_Additive = 0,
    kBM_Blend = 1,
  };
  // The names of the values are guesses.
  enum EThermalMode { kTM_Draw, kTM_Never, kTM_ColdScale };
  enum ECombatMode { kCM_Draw, kCM_Never };

  class CFlareDefMP1 {
  public:
    // The tag of the texture has both ids.
    CFlareDefMP1(const CObjectId& owner, const CObjectId& texture, float pos, float scale,
                 CColor4f color);
    inline const CColor4f& GetColor() const { return mColor; }
    inline float GetPosition() const { return mPosition; }
    inline float GetScale() const { return mScale; }
    inline const rstl::optional_object< CToken >& GetTexture() const { return mTexture; }

  private:
    float mPosition;
    float mScale;
    CColor4f mColor;
    rstl::optional_object< CToken > mTexture;
  };

  CVisorFlareMP1(const CObjectId& area, EBlendMode blendMode, bool distanceScaled, float fadeTime,
                 float angularFalloff, float rotationScale, EThermalMode thermalMode,
                 ECombatMode combatMode, const rstl::vector< CFlareDefMP1 >& flares);

  void Update(float dt, const CVector3f& pos, const CActorMP1* actor, CStateManager& mgr);
  void Render(const CVector3f& pos, const CStateManager& mgr) const;

private:
  bool BeginRenderFlare(const CFlareDefMP1& flare, const CTransform4f& xf) const;
  void RenderFlareInThermal(float sin, float cos, CColor4f color, const CTransform4f& xf,
                            const CStateManager& mgr) const;
  void RenderFlareNormal(float sin, float cos, CColor4f color, const CTransform4f& xf,
                         const CStateManager& mgr) const;
  void EndRenderFlare(CGameRenderCommandState& state) const;

  EBlendMode mBlendMode;
  rstl::vector< CFlareDefMP1 > mFlareDefs;
  bool mDistanceScaled;
  float mFadeTime;
  float mAngularFalloff;
  float mRotationScale;
  float mIntensity;
  float mOcclusionTime;
  EThermalMode mThermalMode;
  ECombatMode mCombatMode;
  CObjectId mAreaId;
  rstl::single_ptr< CStreamedGeometrySceneNodeMPTProxy, NSceneNodeProxy::graveyard_traits > mProxy;
};
CHECK_SIZEOF(CVisorFlareMP1, 0x50);
CHECK_SIZEOF(CVisorFlareMP1::CFlareDefMP1, 0x2c);
