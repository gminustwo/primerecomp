#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/Enemies/CEPGrenadeLauncherDataMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGenDescription;
class CRandom16;

// The launcher on an elite pirate's shoulder.
class CElitePirateGrenadeLauncherMP1 : public CPhysicsActorMP1 {
public:
  CElitePirateGrenadeLauncherMP1(CStateManager& mgr, const CEntityInfoMP1& info, const CTransform4f& xf,
                                 const CModelDataMP1& model, const CAABox& bounds, const CHealthInfoMP1& healthInfo,
                                 const CDamageVulnerabilityMP1& vulnerability, const CActorParametersMP1& params,
                                 TUniqueId parentId, const CEPGrenadeLauncherDataMP1& data,
                                 float explodePlayerDistance);
  ~CElitePirateGrenadeLauncherMP1() override {}

  void* TypesMatch(int type) const override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Think(float dt, CStateManager& mgr) override;
  void PreRender(CStateManager& mgr, const CFrustumPlanes& planes) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  CHealthInfoMP1* HealthInfo(CStateManager& mgr) override { return &mHealthInfo; }
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override { return &mVulnerability; }
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& other, CStateManager& mgr) override;

  static CVector3f PredictTargetPosition(const CStateManager& mgr);
  static void ComputeLaunchSpeedAndAngle(const CVector3f& target, const CVector3f& origin,
                                         const CEPGrenadeLaunchParmsMP1& parms, float& angle,
                                         float& velocity);
  bool CanUseGrids() const; // aims with an animation that has inputs for both angles

  inline void SetCanTrackPlayer(bool canTrack) { mCanTrackPlayer = canTrack; }

  // These three are guesses too.
  inline void SetAlpha(float alpha) { mDamageAddColor.SetAlpha(alpha); }
  inline void SetVisible(bool visible) { mVisible = visible; }
  inline void SetFollowPlayer(bool follow) { mFollowPlayer = follow; }

private:
  static const int skStateToLocoTypeLookup[2];
  static const float skGrenadeLaunchThreshold;
  static const float skGrenadeLauncherDamageHitTime;
  static const float skAimClampWeight;
  static const float skOOLaunchNumSamples;
  static const float skDamageHitTime;
  static const char* const skpGrenadeLCTR;
  static const char* const skpLockOnTargetLCTR;

  void LaunchGrenadeProjectile(CStateManager& mgr);
  void UpdateCollisionPrimitive();
  void UpdateGrenadeLauncherDamageTime(float dt);
  void UpdateGunTracking(float dt, CStateManager& mgr);
  void UpdateHitDamageTime(float dt);
  void StartExplosionEffect(CStateManager& mgr);
  void UpdateLauncherAnimation(CRandom16& random);

  // Most names are the GameCube game's.
  int mStarted;
  CHealthInfoMP1 mHealthInfo;
  CDamageVulnerabilityMP1 mVulnerability;
  TUniqueId mParentId;
  CEPGrenadeLauncherDataMP1 mData;
  float mRadius;
  float mShotTimer;
  CColor4f mShotColor;
  CActorParametersMP1 mGrenadeActorParams;
  rstl::optional_object< TLockedToken< CGenDescription > > mParticleGenDesc;
  int mAnimIds[4]; // left, right, up, down
  float mYaw;
  float mYawVelocity;
  float mPitch;
  float mPitchVelocity;
  float mThermalMag;
  float mDamageTimer;
  CColor4f mDamageColor;
  CColor4f mDamageAddColor;
  float mExplodePlayerDistance;
  bool mLaunchGrenade;
  bool mVisible;
  bool mFollowPlayer;
  int mAimAnim; // new in Remastered, with its two inputs
  int mAimX;
  int mAimY;
  bool mCanTrackPlayer; // the name is a guess

  friend struct SElitePirateGrenadeLauncherMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SElitePirateGrenadeLauncherMP1Layout {
  CHECK_OFFSETOF(CElitePirateGrenadeLauncherMP1, mStarted, 0x3b4);
  CHECK_OFFSETOF(CElitePirateGrenadeLauncherMP1, mVulnerability, 0x3c4);
  CHECK_OFFSETOF(CElitePirateGrenadeLauncherMP1, mData, 0x430);
  CHECK_OFFSETOF(CElitePirateGrenadeLauncherMP1, mGrenadeActorParams, 0x528);
  CHECK_OFFSETOF(CElitePirateGrenadeLauncherMP1, mAnimIds, 0x5f4);
  CHECK_OFFSETOF(CElitePirateGrenadeLauncherMP1, mDamageAddColor, 0x62c);
  CHECK_OFFSETOF(CElitePirateGrenadeLauncherMP1, mVisible, 0x641);
  CHECK_OFFSETOF(CElitePirateGrenadeLauncherMP1, mCanTrackPlayer, 0x650);
};
#pragma clang diagnostic pop
