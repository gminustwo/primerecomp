#pragma once

#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptActorMP1.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAABox;
class CDamageVulnerabilityMP1;
class CHealthInfoMP1;
class CMaterialListMP1;

// Samus in a cinematic, with the suit and the beam she has.
class CScriptPlayerActorMP1 : public CScriptActorMP1 {
public:
  enum EForceBuildPose { kFBP_No, kFBP_Yes }; // guess
  // What makes it appear. The names are guesses.
  enum EObjectActivationType { kOAT_Unknown0, kOAT_LinkedPlayerActor };
  enum EEventActivationType { kEAT_Activated, kEAT_Deactivated }; // guess

  CScriptPlayerActorMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CAnimResMPT& animation,
                        const CModelDataMP1& model, const CAABox& box, bool setBoundingBox,
                        const CMaterialListMP1& materials, float mass, float zMomentum, const CHealthInfoMP1& health,
                        const CDamageVulnerabilityMP1& vulnerability, const CActorParametersMP1& actor, bool loop,
                        uint flags, CPlayerStateMP1::EBeamId beam, EObjectActivationType activation, bool b1, bool b2,
                        float f3);
  ~CScriptPlayerActorMP1() override;

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId id, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& frustum) override;
  void SetActive(bool active) override;
  TShadowSources ResolveShadowSources() override;

  rstl::single_ptr< ISlot >
  ConnectActivatedSignal(TFunctorR< void, CStateManager&, EEventActivationType > callback);
  void SetLinkedPlayerActorId(CStateManager& mgr, const TUniqueId& id);
  void TouchModels(const CStateManager& mgr) const;
  CTransform4f GetCameraTargetJointTransform(EForceBuildPose forceBuildPose) const;
  void SetFadeAlpha(float alpha);
  void QueueSettingCinematicRoot();
  void AnimatedCinematicThink(CStateManager& mgr, float dt);

  inline TUniqueId GetLinkedPlayerActorId() const { return mLinkedPlayerActorId; }
  inline void SetInAnimatedCinematic(bool set) { mInAnimatedCinematic = set; } // guess

private:
  void EnableRenderFx(CStateManager& mgr, bool enable);
  void PlayerActorToTouchList(CStateManager& mgr, bool add);
  void ConnectToLinkedPlayerActor(CStateManager& mgr);
  void Activate(CStateManager& mgr);
  void Deactivate(CStateManager& mgr);
  void Reset(CStateManager& mgr);
  void DoThink(float dt, CStateManager& mgr);
  void StartAsyncLoadSuit(CPlayerStateMP1::EPlayerSuit suit);
  CPlayerStateMP1::EPlayerSuit GetRenderSuit(const CStateManager& mgr, CPlayerStateMP1::EPlayerSuit suit) const;
  CPlayerStateMP1::EPlayerSuit GetNextSuitId(const CStateManager& mgr) const;
  void StartAsyncLoadGun(CPlayerStateMP1::EBeamId beam);
  void AsyncLoadGunComplete(CStateManager& mgr);
  void AsyncLoadSuitComplete(CStateManager& mgr);
  CTransform4f GetGunTransform() const;
  void LoadGun();
  void LoadInitialSuit(CStateManager& mgr);
  void LoadSecondSuit(CStateManager& mgr);
  void OnActivatedSignal(CStateManager& mgr, EEventActivationType type);

  inline bool HasGunModelData() const { return mGunModelData.get() != nullptr && mGunModelData->HasModel(); }
  inline void SetSuitName(const CStringHashedCase& name) {
    mAnimRes = CAnimResMPT(mAnimRes.GetId(), mAnimRes.GetScale(), name.GetString(),
                           mAnimRes.GetDefaultAnim().GetString(), mAnimRes.GetIsLoop());
  }

  CAnimResMPT mAnimRes;
  CPlayerStateMP1::EBeamId mBeam; // or the player's
  CPlayerStateMP1::EPlayerSuit mSuit;
  CPlayerStateMP1::EBeamId mLoadedBeam;
  CPlayerStateMP1::EPlayerSuit mLoadedSuit;
  rstl::single_ptr< CModelDataMP1 > mGunModelData;
  rstl::single_ptr< CModelDataMP1 > mSecondSuitModelData;
  int x4e0_;
  uint mFlags; // 1: changes to the next suit, 2: to the one before, 4: resets, 8: the area waits for it, 0x10: stays listed
  bool mSetBoundingBox : 1;
  bool mDeferInitialSuit : 1;
  bool mDeferSecondSuit : 1;
  bool mGunLoading : 1;
  bool mSuitLoading : 1;
  bool mLoading : 1;
  bool mEnableLoading : 1;
  bool mDeferLoad : 1;
  bool mAreaTrackingLoad : 1;
  TUniqueId mNextPlayerActor;
  EObjectActivationType mActivationType;
  TSignalR< void, CStateManager&, EEventActivationType > mActivatedSignal;
  TUniqueId mActivator;           // guess: the one it appears with
  TUniqueId mLinkedPlayerActorId; // guess: the one that appears with it
  rstl::single_ptr< ISlot > mActivatorSlot;
  bool mCinematicRootQueued;
  bool mInAnimatedCinematic; // guess: then an animated camera makes it think
  bool mCastsShadow;
  float mFadeAlpha;
  float mShadowDepthBias;
  CActorParametersMP1 mActorParameters;

  friend struct SScriptPlayerActorMP1Layout;
};
CHECK_SIZEOF(CScriptPlayerActorMP1, 0x600);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SScriptPlayerActorMP1Layout {
  CHECK_OFFSETOF(CScriptPlayerActorMP1, mAnimRes, 0x458);
  CHECK_OFFSETOF(CScriptPlayerActorMP1, mBeam, 0x4c0);
  CHECK_OFFSETOF(CScriptPlayerActorMP1, mGunModelData, 0x4d0);
  CHECK_OFFSETOF(CScriptPlayerActorMP1, mFlags, 0x4e4);
  CHECK_OFFSETOF(CScriptPlayerActorMP1, mNextPlayerActor, 0x4ec);
  CHECK_OFFSETOF(CScriptPlayerActorMP1, mActivatedSignal, 0x4f8);
  CHECK_OFFSETOF(CScriptPlayerActorMP1, mLinkedPlayerActorId, 0x524);
  CHECK_OFFSETOF(CScriptPlayerActorMP1, mInAnimatedCinematic, 0x531);
  CHECK_OFFSETOF(CScriptPlayerActorMP1, mActorParameters, 0x540);
};
#pragma clang diagnostic pop
