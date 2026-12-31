#pragma once

#include "GuiSys/CGuiMorphSpriteRenderCommands.hpp"
#include "GuiSys/CGuiMorphSpriteSceneNodeProxy.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CPlayerMP1;

// Marks what can be scanned: a ring with four brackets around it, which turns into a window that shows
// what is behind it, larger, during a scan. The names of the fields are guesses.
class CReticleScanTarget : public NGuiReticlesMP1::CReticle {
public:
  CReticleScanTarget();
  ~CReticleScanTarget() override;
  void Touch(IObjectStore& store, const CObjectId& area,
             const rstl::ncrc_ptr< CSceneProxy >& scene) override;
  void Update(float dt, const CStateManager& mgr, NGuiReticlesMP1::SUpdateData& data) override;
  void Draw(const CMatrix3f& rotation, const CStateManager& mgr,
            const NGuiReticlesMP1::SUpdateData& data) const override;

private:
  friend struct SReticleScanTargetLayout;
  typedef rstl::single_ptr< CGuiMorphSpriteSceneNodeProxy, NSceneNodeProxy::graveyard_traits > TSpritePtr;

  // Some of the vertices of a sprite.
  struct SVertexRange {
    inline SVertexRange() {}
    inline SVertexRange(uint first, uint count) : mFirst(first), mCount(count), x8_(0), xc_(0) {}

    uint mFirst;
    uint mCount;
    uint x8_;
    uint xc_;
  };

  void AnimateBracketClamps(const CStateManager& mgr, float dt);
  void UpdateMorphValues(float morph, float alpha);
  inline void Reset(const CPlayerMP1& player);

  NGuiReticlesMP1::SModelData mRing;
  NGuiReticlesMP1::SModelData mBracket;
  float mMorph; // from the ring, 0, to the window, 1
  float mMoveLeft; // of the way from the last target to this one
  float mScanTime;
  CVector3f mTargetPosition;
  CVector3f mLastPosition;
  CVector3f mCursorPosition;
  TUniqueId mTarget;
  TUniqueId mLastTarget;
  rstl::reserved_vector< CVector3f, 4 > mBracketOffsets;
  rstl::reserved_vector< CVector3f, 4 > mBracketScales;
  TSpritePtr mInnerRing;
  TSpritePtr mMiddleRing;
  TSpritePtr mSpikeBase;
  TSpritePtr mLightShaft;
  TSpritePtr mDarkShaft;
  TSpritePtr mZoom;
  NGuiMorphSpriteRender::SRenderData mInnerRingData;
  NGuiMorphSpriteRender::SRenderData mMiddleRingData;
  NGuiMorphSpriteRender::SRenderData mLightShaftData;
  NGuiMorphSpriteRender::SRenderData mDarkShaftData;
  NGuiMorphSpriteRender::SRenderData mZoomData;
  float mAngle; // in degrees; only counted
  rstl::vector< SVertexRange > mLightShaftRanges; // never drawn
  rstl::vector< SVertexRange > mDarkShaftRanges;
  rstl::vector< CVector4f > mSpikePositions; // on the ring and on the window
};
CHECK_SIZEOF(CReticleScanTarget, 0x4e0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SReticleScanTargetLayout {
  CHECK_OFFSETOF(CReticleScanTarget, mMorph, 0xe0);
  CHECK_OFFSETOF(CReticleScanTarget, mTarget, 0x110);
  CHECK_OFFSETOF(CReticleScanTarget, mInnerRing, 0x180);
  CHECK_OFFSETOF(CReticleScanTarget, mInnerRingData, 0x1b0);
  CHECK_OFFSETOF(CReticleScanTarget, mAngle, 0x4a8);
};
#pragma clang diagnostic pop
