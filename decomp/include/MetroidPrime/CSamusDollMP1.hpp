#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CDependencyGroup;
class CElementGen;
class CGameRenderCommandState;
class CGenDescription;
class CGuiRenderCommandState;
class CModel;
class CModelDataMP1;
class CModelSceneNodeProxyMP1;
class CRandom16;
class CSceneProxy;
class CStateManager;

// Samus as the inventory screen shows her, in her suit or as the Morph Ball. The names are the GameCube game's.
class CSamusDollMP1 {
public:
  CSamusDollMP1(const CStateManager& mgr, const CDependencyGroup& suits,
                const CDependencyGroup& ballSuits, CPlayerStateMP1::EPlayerSuit suit,
                CPlayerStateMP1::EBeamId beam, bool hasSpiderBall, bool hasGrappleBeam);
  ~CSamusDollMP1();

  void Touch(const CStateManager& mgr, const rstl::ncrc_ptr< CSceneProxy >& scene);
  bool TryFinishLoad(const CStateManager& mgr);
  void Update(const CStateManager& mgr, CRandom16& random, float dt);
  void PreRender(const CStateManager& mgr);
  void Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState,
            const CStateManager& mgr, float alpha) const;
  void StartTransitionToBallMode(bool morphball);
  void RotateCamera(float xDelta, float zDelta, float dt);
  void TranslateCamera(const CVector3f& offset, float dt);
  void SetTrophyModeEnabled(bool enabled);

  // From 0 to 1 on the way to looking at her closely, from -1 to 0 on the way back.
  inline float GetViewInterpolation() const { return mViewInterp; }
  inline bool IsViewInterpolating() const { return !(mViewInterp == 0.f || mViewInterp == 1.f); }
  inline bool IsReady() const { return mLoaded && mTouched; }
  inline void SetPulseSuit(bool pulse) { mPulseSuit = pulse; }
  inline void SetPulseBeam(bool pulse) { mPulseBeam = pulse; }
  inline void SetPulseGrapple(bool pulse) { mPulseGrapple = pulse; }
  inline void SetPulseBoots(bool pulse) { mPulseBoots = pulse; }
  inline void SetPulseVisor(bool pulse) { mPulseVisor = pulse; }

private:
  // Where she is looked at from.
  struct SCameraInfo {
    CTransform4f mViewToWorld;
    CVector3f mPosition;
    CVector3f mTarget;
  };

  void SetShouldPanningSoundBePlaying(bool playing);
  void SetShouldZoomingSoundBePlaying(bool playing);
  void SetShouldRotatingSoundBePlaying(bool playing);
  SCameraInfo BuildCameraInfo() const;
  void UpdateLights();
  void RenderSuit(CGameRenderCommandState& state, CTransform4f xf, float alpha, float pulse,
                  bool silhouette) const;
  void RenderGun(CGameRenderCommandState& state, CTransform4f xf, float alpha, float pulse,
                 bool silhouette) const;
  void RenderVisor(CGameRenderCommandState& state, CTransform4f xf, float alpha,
                   bool silhouette) const;
  void RenderGrapple(CGameRenderCommandState& state, CTransform4f xf, float alpha, float pulse,
                     bool silhouette) const;
  void RenderFins(CGameRenderCommandState& state, CTransform4f xf, float alpha, float pulse,
                  bool silhouette) const;
  void RenderMorphball(CGameRenderCommandState& state, CTransform4f xf, float alpha, float pulse,
                       bool silhouette) const;
  void DoStartBallTransition();

  rstl::vector< CToken > mTokens;
  CTransform4f mBallTransform;
  CTransform4f mBallScaledTransform;
  float mAlphaIn;
  CPlayerStateMP1::EPlayerSuit mSuit;
  CPlayerStateMP1::EBeamId mBeam;
  bool mCompletedMorphball;
  bool mSelectedMorphball;
  float mTotalTransitionTime;
  float mRemTransitionTime;
  float mSuitPulseFactor;
  float mBeamPulseFactor;
  float mGrapplePulseFactor;
  float mBootsPulseFactor;
  float mVisorPulseFactor;
  float mBallPulseFactor;
  CQuaternion mFixedRot;
  float mFixedZoom;
  CVector3f mInterpStartOffset;
  CQuaternion mUserInterpRot;
  float mUserInterpZoom;
  SProjectionState mProjection;
  CMatrix4f mProjectionMatrix;
  CVector3f mOffset;
  CQuaternion mUserRot;
  float mPitch;
  float mYaw;
  float mUserZoom;
  float mViewInterp;
  rstl::reserved_vector< rstl::optional_object< CObjectId >, 2 > mSuitModels;
  rstl::single_ptr< CModelDataMP1 > mSuitModelData;
  rstl::single_ptr< CModelDataMP1 > mBootsModelData;
  rstl::single_ptr< CModelDataMP1 > mBallModelData;
  TCachedToken< CModel > mSpiderBallGlass;
  rstl::single_ptr< CModelSceneNodeProxyMP1, NSceneNodeProxy::graveyard_traits > mSpiderBallGlassNode;
  int mBallGlowColorIdx;
  CToken mItemScreenSamus;
  TCachedToken< CModel > mBeamModel;
  rstl::single_ptr< CModelSceneNodeProxyMP1, NSceneNodeProxy::graveyard_traits > mBeamNode;
  TCachedToken< CModel > mVisorModel;
  rstl::single_ptr< CModelSceneNodeProxyMP1, NSceneNodeProxy::graveyard_traits > mVisorNode;
  rstl::optional_object< NMaterialInstance::CVariableBindingKey > mVisorFade;
  TCachedToken< CModel > mGrappleModel;
  rstl::single_ptr< CModelSceneNodeProxyMP1, NSceneNodeProxy::graveyard_traits > mGrappleNode;
  TCachedToken< CModel > mFinsModel;
  rstl::single_ptr< CModelSceneNodeProxyMP1, NSceneNodeProxy::graveyard_traits > mFinsNode;
  TToken< CGenDescription > mBallInnerGlow;
  rstl::single_ptr< CElementGen > mBallInnerGlowGen;
  TToken< CGenDescription > mBallTransitionFlash;
  rstl::single_ptr< CElementGen > mBallTransitionFlashGen;
  CAudioHandle mPanningSound;
  CAudioHandle mRotatingSound;
  CAudioHandle mZoomingSound;
  ushort mHasSpiderBall : 1;
  ushort mHasGrappleBeam : 1;
  ushort mPulseSuit : 1;
  ushort mPulseBeam : 1;
  ushort mPulseGrapple : 1;
  ushort mPulseBoots : 1;
  ushort mPulseVisor : 1;
  ushort mLoaded : 1;
  ushort mTouched : 1;

  friend struct CSamusDollMP1Layout;
};
CHECK_SIZEOF(CSamusDollMP1, 0x2b0);

struct CSamusDollMP1Layout {
  CHECK_OFFSETOF(CSamusDollMP1, mAlphaIn, 0x70);
  CHECK_OFFSETOF(CSamusDollMP1, mFixedRot, 0xa0);
  CHECK_OFFSETOF(CSamusDollMP1, mProjectionMatrix, 0xf8);
  CHECK_OFFSETOF(CSamusDollMP1, mViewInterp, 0x160);
  CHECK_OFFSETOF(CSamusDollMP1, mSuitModelData, 0x190);
  CHECK_OFFSETOF(CSamusDollMP1, mItemScreenSamus, 0x1d0);
  CHECK_OFFSETOF(CSamusDollMP1, mVisorFade, 0x220);
  CHECK_OFFSETOF(CSamusDollMP1, mBallInnerGlow, 0x270);
  CHECK_OFFSETOF(CSamusDollMP1, mPanningSound, 0x2a0);
};
