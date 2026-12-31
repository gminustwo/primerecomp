#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CShadowProjectorMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Puts a shadow under the actor that it is connected to.
class CScriptShadowProjectorMP1 : public CActorMP1 {
public:
  CScriptShadowProjectorMP1(const CEntityInfoMP1& info, const CTransform4f& xf, float scale, const CVector3f& offset,
                            float zOffsetAdjust, float opacity, float opacityRecip, bool persistent, int textureSize);
  ~CScriptShadowProjectorMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;

private:
  float mScale;
  CVector3f mOffset;
  float mZOffsetAdjust;
  float mOpacity;
  float mOpacityRecip; // how much of it goes in a second
  TUniqueId mTarget;
  int mTextureSize;
  rstl::single_ptr< CShadowProjectorMP1 > mProjectedShadow;
  bool mPersistent : 1;
  bool mShadowInvalidated : 1;

  friend struct SScriptShadowProjectorMP1Layout;
};
CHECK_SIZEOF(CScriptShadowProjectorMP1, 0x240);

struct SScriptShadowProjectorMP1Layout {
  CHECK_OFFSETOF(CScriptShadowProjectorMP1, mScale, 0x1e8);
  CHECK_OFFSETOF(CScriptShadowProjectorMP1, mOpacity, 0x1fc);
  CHECK_OFFSETOF(CScriptShadowProjectorMP1, mTarget, 0x204);
  CHECK_OFFSETOF(CScriptShadowProjectorMP1, mTextureSize, 0x208);
  CHECK_OFFSETOF(CScriptShadowProjectorMP1, mProjectedShadow, 0x210);
};
