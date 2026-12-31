#pragma once

#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CStreamedGeometrySceneNodeProxy.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleSwoosh.hpp"
#include "Kyoto/Particles/CParticleVariables.hpp"
#include "Kyoto/Particles/CSwooshDescription.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// The wave beam's combo: electricity that finds its own way to an enemy. The names are the GameCube game's.
class CWaveBusterMP1 : public CGameProjectileMP1 {
public:
  CWaveBusterMP1(CStateManager& mgr, const CEntityInfoMP1& info, const TToken< CWeaponDescription >& desc,
                 CGameArea& area, EWeaponType type, const CTransform4f& xf, EMaterialTypesMP1 excludeMaterial,
                 const CDamageInfoMP1& damage, TUniqueId owner, TUniqueId homingTarget, uint attribs);
  ~CWaveBusterMP1() override;

  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const override;
  void Render(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;

  void SetNewTarget(TUniqueId id, CStateManager& mgr);
  void UpdateFx(const CTransform4f& xf, float dt, CStateManager& mgr);
  void ResetBeam(CStateManager& mgr, bool deactivate);

  float GetViewAngleToTarget(CVector3f& direction, const CActorMP1& actor) const;
  bool UpdateBeamFrame(CStateManager& mgr, float dt);
  CVector3f GetSourceNodePosition() const;
  CVector3f GetTargetNodePosition() const;
  void UpdateTargetDamage(float dt, CStateManager& mgr);
  CRayCastResultMP1 SeekTarget(TUniqueId& id, float dt, CStateManager& mgr);
  void UpdateTargetSeek(float dt, CStateManager& mgr);
  void UpdateSwooshesAndSparks(float dt);
  void RenderSwooshes(const CStateManager& mgr) const;
  void RenderElectricSpiral(const CStateManager& mgr) const;
  CRayCastResultMP1 CollideWithWorld(TUniqueId& id, const CVector3f& pos, const CVector3f& dir, CStateManager& mgr,
                                     float dt);
  void CollideWithObject(const CStateManager& mgr, TUniqueId& physicsId, TUniqueId& actorId, const CVector3f& pos,
                         const CVector3f& dir, float length, CRayCastResultMP1& physicsResult,
                         CRayCastResultMP1& actorResult);
  bool IsNearest(const TUniqueId& otherId, const TUniqueId& id, const CRayCastResultMP1& result,
                 const CRayCastResultMP1& otherResult, const CRayCastResultMP1& staticResult, float dt,
                 CStateManager& mgr);

  inline bool IsFiring() const { return mFiring; }

private:
  static const CColor4f skESInnerColor;
  static const CColor4f skESOuterColor;

  CTransform4f mOriginalXf;
  CVector3f mBezierB;
  CVector3f mBezierC;
  CVector3f mPreviousBezierC;
  CVector3f mHomingTargetPoint;
  CVector3f mTargetPoint;
  TLockedToken< CSwooshDescription > mSwoosh1Desc;
  TLockedToken< CSwooshDescription > mSwoosh2Desc;
  TLockedToken< CGenDescription > mSparksDesc;
  TToken< CGenDescription > mImpactDesc;
  rstl::single_ptr< CParticleSwoosh > mSwoosh1;
  rstl::single_ptr< CParticleSwoosh > mSwoosh2;
  rstl::single_ptr< CElementGen > mSparks;
  rstl::single_ptr< CElementGen > mImpact; // where the beam ends
  rstl::optional_object< TLockedToken< CAudioSoundEffect > > mZapSound;
  mutable CRandom16 mRandom;
  TUniqueId mZappedId; // whom the sound was last played for
  SParticleVarRealHandle mSwoosh1Length;
  SParticleVarRealHandle mSwoosh2Length;
  float mSpiralOffset;
  float x50c_;
  float mBezierBlend;
  float mSourceAngleRate;
  float mSourceAngleTimer;
  float mSourceAngle;
  float mSourceRadius;
  float mSourceRadiusRate;
  float mSourceRadiusTimer;
  float mTargetAngleRate;
  float mTargetAngleTimer;
  float mTargetAngle;
  float mInnerSwooshColorT;
  uint mInnerSwooshColorIdx;
  rstl::single_ptr< CStreamedGeometrySceneNodeProxy, NSceneNodeProxy::graveyard_traits > mGeometry;
  bool mFiring : 1;
  bool mSeeking : 1;
  bool mTrackingTarget : 1;
  bool mCollided : 1;
  bool mCollidedWithWorld : 1;

  friend struct SWaveBusterMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SWaveBusterMP1Layout {
  CHECK_OFFSETOF(CWaveBusterMP1, mOriginalXf, 0x3fc);
  CHECK_OFFSETOF(CWaveBusterMP1, mTargetPoint, 0x45c);
  CHECK_OFFSETOF(CWaveBusterMP1, mImpactDesc, 0x4b0);
  CHECK_OFFSETOF(CWaveBusterMP1, mZapSound, 0x4e0);
  CHECK_OFFSETOF(CWaveBusterMP1, mRandom, 0x4fc);
  CHECK_OFFSETOF(CWaveBusterMP1, mSpiralOffset, 0x508);
  CHECK_OFFSETOF(CWaveBusterMP1, mInnerSwooshColorIdx, 0x53c);
  CHECK_OFFSETOF(CWaveBusterMP1, mGeometry, 0x540);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CWaveBusterMP1, 0x580);
