#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/CFluidPlaneMP1.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp" // after the trigger, for tools/check.py: it spells optional_object< CAABox, false >
#include "rstl/list.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CLavaRenderVolumeGOC;
class CWaterRenderVolumeGOC;

// Water, lava and the like: a trigger with a surface that ripples and splashes, and that can move
// to another trigger's place. What it looks like is up to a CWaterRenderVolumeGOC or a
// CLavaRenderVolumeGOC now.
class CScriptWaterMP1 : public CScriptTriggerMP1 {
public:
  typedef rstl::list< rstl::pair< TUniqueId, bool > > TWaterInhabitants;

  // Names are the GameCube game's; those of the link and the last one before the fluid's type
  // are guesses.
  CScriptWaterMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CVector3f& pos,
                  const CAABox& bounds, const CDamageInfoMP1& damage, const CVector3f& forceField,
                  uint triggerFlags, bool thermalCold, bool displaySurface,
                  NScriptMsg::EScriptLink volumeLink, float a11, float morphInTime,
                  float morphOutTime, CFluidPlaneMP1::EFluidType fluidType, bool a15, float alpha,
                  float xrayOpacity, const CColor4f& splashColor, const CColor4f& insideFogColor,
                  CObjectId splashParticle1, CObjectId splashParticle2, CObjectId splashParticle3,
                  CObjectId visorRunoffParticle, CObjectId unmorphVisorRunoffParticle,
                  CObjectId visorRunoffSfx, CObjectId unmorphVisorRunoffSfx, CObjectId splashSfx1,
                  CObjectId splashSfx2, CObjectId splashSfx3, float tileSize, float rippleIntensity,
                  float fogBias, float fogMagnitude, float fogSpeed, const CColor4f& fogColor,
                  float alphaInTime, float alphaOutTime);
  ~CScriptWaterMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  CAABox GetSortingBounds(const CStateManager& mgr) const override;
  void TestCameraPositionImpl(CStateManager& mgr) override;

  void SetCoverageOn(bool recompute);
  void UpdateCoverage(const CStateManager& mgr, int count);
  bool IsPointInsideCoverage(const CVector3f& point) const;
  int GetPatchState(int x, int y) const;
  void SetMorphing(CStateManager& mgr, bool morphing);
  const CScriptWaterMP1* GetWaterMorphTarget(const CStateManager& mgr) const;
  void UpdateSplashInhabitants(CStateManager& mgr);
  void DeleteSplashInhabitants(CStateManager& mgr);
  void AddCollider(CStateManager& mgr, const CVector3f& pos, float scale) const;
  void UpdateLavaHighlight(CStateManager& mgr, float dt);
  void UpdateSurfaceTransform(CStateManager& mgr);
  bool GetAllowUseAsSortPlane(const CStateManager& mgr) const;
  CLavaRenderVolumeGOC* LavaRenderVolume(CStateManager& mgr) const;
  const CLavaRenderVolumeGOC* GetLavaRenderVolume(const CStateManager& mgr) const;
  CWaterRenderVolumeGOC* WaterRenderVolume(CStateManager& mgr) const;
  const CWaterRenderVolumeGOC* GetWaterRenderVolume(const CStateManager& mgr) const;

  int GetSplashIndex(float scale) const;
  const rstl::optional_object< TLockedToken< CGenDescription > >& GetSplashEffect(float scale) const;
  CObjectId GetSplashSound(float scale) const;
  float GetSplashEffectScale(float scale) const;

  static const float kSplashScales[6];

  // The names are the GameCube game's.
  inline CFluidPlaneMP1& FluidPlane() const { return *mFluidPlane; }
  inline const CColor4f& GetSplashColor() const { return mSplashColor; }
  inline const CColor4f& GetInsideFogColor() const { return mInsideFogColor; }
  inline bool IsMorphing() const { return mMorphing; }
  inline float Get_x588() const { return x588_; }
  inline const rstl::optional_object< TLockedToken< CGenDescription > >& GetVisorRunoffEffect() const {
    return mVisorRunoffEffect;
  }
  inline const rstl::optional_object< TLockedToken< CGenDescription > >& GetUnmorphVisorRunoffEffect() const {
    return mUnmorphVisorRunoffEffect;
  }
  inline CObjectId GetVisorRunoffSfx() const { return mVisorRunoffSfx; }
  inline CObjectId GetUnmorphVisorRunoffSfx() const { return mUnmorphVisorRunoffSfx; }

private:
  CFrustumPlanes mFrustum;
  rstl::single_ptr< CFluidPlaneMP1 > mFluidPlane;
  CVector3f mPositionMorphed;
  CVector3f mExtentMorphed;
  float mMorphInTime;
  CVector3f mPositionOrig;
  CVector3f mExtentOrig;
  float mDamageOrig;
  float mDamageMorphed;
  float mMorphOutTime;
  float mMorphFactor;
  TWaterInhabitants mWaterInhabitants;
  float mFogBias;
  float mFogMagnitude;
  float mOrigFogBias;
  float mOrigFogMagnitude;
  float mFogSpeed;
  CColor4f mFogColor;
  CObjectId mSplashParticle1;
  CObjectId mSplashParticle2;
  CObjectId mSplashParticle3;
  CObjectId mVisorRunoffParticle;
  rstl::optional_object< TLockedToken< CGenDescription > > mVisorRunoffEffect;
  CObjectId mUnmorphVisorRunoffParticle;
  rstl::optional_object< TLockedToken< CGenDescription > > mUnmorphVisorRunoffEffect;
  CObjectId mVisorRunoffSfx;
  CObjectId mUnmorphVisorRunoffSfx;
  rstl::reserved_vector< rstl::optional_object< TLockedToken< CGenDescription > >, 3 > mSplashEffects;
  rstl::reserved_vector< CObjectId, 3 > mSplashSounds;
  CColor4f mSplashColor;
  CColor4f mInsideFogColor;
  float mAlphaInTime;
  float mAlphaOutTime;
  float mAlphaInRecip;
  float mAlphaOutRecip;
  float mAlpha;
  float mHighlightAmount; // of the lava, where the ball is in it; the name is a guess
  float mXRayOpacity;     // like the last one
  float mTileSize;
  int mGridDimX;
  int mGridDimY;
  int mGridCellCount;
  int mPatchDimX;
  int mPatchDimY;
  rstl::single_ptr< char > mTileIntersects;
  rstl::single_ptr< bool > mVertIntersects;
  rstl::single_ptr< signed char > mPatchIntersects; // 0: all clear, 1: all intersect, 2: some do
  int mComputedGridCellCount;
  NScriptMsg::EScriptLink mVolumeLink;
  float x588_;
  uchar x58c_0_ : 1;
  uchar mMorphIn : 1;
  uchar mMorphing : 1;
  uchar mRecomputeCoverage : 1;
  uchar mAlphaIn : 1;
  uchar mAlphaOut : 1;
  uchar mCameraSubmerged : 1;

  friend struct SScriptWaterMP1Layout;
};
CHECK_SIZEOF(CScriptWaterMP1, 0x5c0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptWaterMP1Layout {
  CHECK_OFFSETOF(CScriptWaterMP1, mFrustum, 0x270);
  CHECK_OFFSETOF(CScriptWaterMP1, mFluidPlane, 0x340);
  CHECK_OFFSETOF(CScriptWaterMP1, mWaterInhabitants, 0x390);
  CHECK_OFFSETOF(CScriptWaterMP1, mFogBias, 0x3b8);
  CHECK_OFFSETOF(CScriptWaterMP1, mVisorRunoffEffect, 0x41c);
  CHECK_OFFSETOF(CScriptWaterMP1, mUnmorphVisorRunoffEffect, 0x448);
  CHECK_OFFSETOF(CScriptWaterMP1, mSplashEffects, 0x484);
  CHECK_OFFSETOF(CScriptWaterMP1, mSplashSounds, 0x4dc);
  CHECK_OFFSETOF(CScriptWaterMP1, mAlpha, 0x540);
  CHECK_OFFSETOF(CScriptWaterMP1, mTileIntersects, 0x568);
  CHECK_OFFSETOF(CScriptWaterMP1, mVolumeLink, 0x584);
};
#pragma clang diagnostic pop
