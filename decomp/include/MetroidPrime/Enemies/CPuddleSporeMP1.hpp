#pragma once
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CPuddleSporeMP1 : public CPatternedMP1 {
public:
  CPuddleSporeMP1(CStateManager& mgr, CPatternedMP1::EFlavorType flavor, const CEntityInfoMP1& info,
                  const CTransform4f& xf, const CModelDataMP1& model,
                  const CPatternedInfoMP1& pInfo, CPatternedMP1::EColliderType collider,
                  CObjectId glowFx, float glowDuration, float attackDelay, float turnDelay,
                  float x83c, float knockPlayerImpulse, const CActorParametersMP1& actParams,
                  CObjectId weapon, const CDamageInfoMP1& damage, float cameraBlockerRadius);
  ~CPuddleSporeMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void PreThink(float dt, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void Touch(CActorMP1& actor, CStateManager& mgr) override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& point,
                                                         const CVector3f& p3,
                                                         const CWeaponModeMP1& p4,
                                                         int p5) const override;
  void FluidFXThink(CActorMP1::EFluidState state, CScriptWaterMP1& water,
                    CStateManager& mgr) override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void CollidedWith(const TUniqueId& uid, const CCollisionInfoListMP1& list,
                    CStateManager& mgr) override;
  void KnockBack(const CVector3f& direction, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  void Run(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Active(CStateManager& mgr, EStateMsg msg, float p3) override;
  void InActive(CStateManager& mgr, EStateMsg msg, float p3) override;
  void GetUp(CStateManager& mgr, EStateMsg msg, float p3) override;
  bool InAttackPosition(CStateManager& mgr, float p2) override;
  bool AnimOver(CStateManager& mgr, float p2) override;
  bool ShouldAttack(CStateManager& mgr, float p2) override;
  bool ShouldTurn(CStateManager& mgr, float p2) override;
  CDamageInfoMP1 GetContactDamage() const override;
  CProjectileInfoMP1* ProjectileInfo() override;
  CVector3f GetContactKnockBackDir(const CStateManager& mgr, const CPlayerMP1& player,
                                   bool p3) const override;

  CAABox CalculateBoundingBox() const;
  void UpdateBoundingState(const CAABox& box, CStateManager& mgr, float dt);
  void SetupCollisionManager(CStateManager& mgr);
  void ApplyCameraBlockerCollisionFilters(CStateManager& mgr);
  bool HitShell(const CVector3f& point) const;
  bool IsPlayerAbove(const CStateManager& mgr) const;
  void KnockPlayer(CStateManager& mgr, float magnitude);

private:
  NEffectUtils::SExternalDataHelper mParticleData;
  float mStateTime;
  float mGlowTime;
  float mGlowDuration;
  float mAttackDelay;
  float mTurnDelay;
  float x83c_;
  float mKnockPlayerImpulse;
  CVector3f mBodyOrigin;
  float mHalfExtent;
  float mHeight;
  float mHeightOffset;
  float mHeightScale;
  uchar mCollisionSet;
  int mCollisionState;
  int mAnimProgress;
  TLockedToken< CGenDescription > mGlowDescription;
  rstl::vector< rstl::auto_ptr< CElementGen > > mParticles;
  CProjectileInfoMP1 mProjectileInfo;
  rstl::vector< CSegId > mEyeSegIds;
  bool mUpdateStateTime : 1;
  bool mUpdateGlowTime : 1;
  bool mDealsContactDamage; // not while the player stands on it
  int mCameraBlockerIndex;  // among the collision actors, or -1
  float mCameraBlockerRadius;

  static int kEyeCount;
  static const char* kEyeLocators[];

  friend struct SPuddleSporeMP1Layout;
};
CHECK_SIZEOF(CPuddleSporeMP1, 0x900);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPuddleSporeMP1Layout {
  CHECK_OFFSETOF(CPuddleSporeMP1, mParticleData, 0x7f0);
  CHECK_OFFSETOF(CPuddleSporeMP1, mStateTime, 0x828);
  CHECK_OFFSETOF(CPuddleSporeMP1, mBodyOrigin, 0x844);
  CHECK_OFFSETOF(CPuddleSporeMP1, mCollisionSet, 0x860);
  CHECK_OFFSETOF(CPuddleSporeMP1, mGlowDescription, 0x870);
  CHECK_OFFSETOF(CPuddleSporeMP1, mParticles, 0x888);
  CHECK_OFFSETOF(CPuddleSporeMP1, mProjectileInfo, 0x898);
  CHECK_OFFSETOF(CPuddleSporeMP1, mEyeSegIds, 0x8e0);
  CHECK_OFFSETOF(CPuddleSporeMP1, mDealsContactDamage, 0x8f1);
  CHECK_OFFSETOF(CPuddleSporeMP1, mCameraBlockerRadius, 0x8f8);
};
#pragma clang diagnostic pop
