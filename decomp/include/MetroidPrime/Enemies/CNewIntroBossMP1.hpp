#pragma once
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CharacterCommon.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CLookTrackingMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/Weapons/CProjectileInfoMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CNewIntroBossMP1 : public CPatternedMP1 {
public:
  CNewIntroBossMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
                   const CPatternedInfoMP1& pInfo, const CActorParametersMP1& actParms,
                   float minTurnAngle, CObjectId projectile, const CDamageInfoMP1& dInfo,
                   CObjectId beamContactFxId, CObjectId beamPulseFxId, CObjectId beamTextureId,
                   CObjectId beamGlowTextureId, CObjectId stage1ElectricBeamId,
                   CObjectId stage2ElectricBeamId, CObjectId stage3ElectricBeamId);
  ~CNewIntroBossMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void AddToRenderer(const CFrustumPlanes& p1, const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void OnScanStateChange(CActorMP1::EScanState state, CStateManager& mgr) override;
  CAABox GetSortingBounds(const CStateManager& mgr) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType event,
                       float dt) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Generate(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool InAttackPosition(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float p2) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool ShouldTurn(CStateManager& mgr, float arg) override;
  bool AIStage(CStateManager& mgr, float p2) override;
  CProjectileInfoMP1* ProjectileInfo() override;

  pas::ELocomotionType GetLocoForHealth(const CStateManager& mgr) const;
  pas::EGenerateType GetGenerateForHealth(const CStateManager& mgr) const;
  float GetNextAttackTime(CStateManager& mgr) const;
  CVector3f PlayerPos(const CStateManager& mgr) const;
  void StopRumble(CStateManager& mgr);
  pas::ELocomotionType GetTranslatedLocomotionType(pas::ELocomotionType type) const;
  pas::EGenerateType GetTranslatedGenerateType(pas::EGenerateType type) const;
  void SetBeamEmissiveMaterialVariableDriver(TUniqueId id);
  void DeleteBeam(CStateManager& mgr);

private:
  pas::ELocomotionType mLocomotion;
  int mStateProg;
  float mMinTurnAngle;
  CLookTrackingMP1 mLookTracking; // instead of the bone tracking
  CProjectileInfoMP1 mProjectileInfo;
  TUniqueId mStage1Projectile;
  TUniqueId mStage2Projectile;
  TUniqueId mStage3Projectile;
  rstl::string mDamageLocator;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorMgr;
  CObjectId mBeamContactFxId;
  CObjectId mBeamPulseFxId;
  CObjectId mBeamTextureId;
  CObjectId mBeamGlowTextureId;
  CObjectId mStage1ElectricBeamId;
  CObjectId mStage2ElectricBeamId;
  CObjectId mStage3ElectricBeamId;
  TUniqueId mHeadActor;
  TUniqueId mPelvisActor;
  TUniqueId mBeamEmissiveDriver; // a component that makes the body glow with the beam
  CVector3f mPredictedPlayerPos;
  CVector3f mLookPos;
  CVector3f mStartPlayerPos;
  float mFiringTime;
  CVector3f mTargetPos;
  float x980_;
  float mAttackTime;
  float mInitialHp;
  CTransform4f mInitialXf;
  bool mRumbling;
  TUniqueId mCurProjectile;
  bool x9c4_;
  bool mUseOtherAnims; // between two events of the animations

  friend struct SNewIntroBossMP1Layout;
};
CHECK_SIZEOF(CNewIntroBossMP1, 0xa00);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SNewIntroBossMP1Layout {
  CHECK_OFFSETOF(CNewIntroBossMP1, mLocomotion, 0x7f0);
  CHECK_OFFSETOF(CNewIntroBossMP1, mProjectileInfo, 0x858);
  CHECK_OFFSETOF(CNewIntroBossMP1, mDamageLocator, 0x8b0);
  CHECK_OFFSETOF(CNewIntroBossMP1, mHeadActor, 0x940);
  CHECK_OFFSETOF(CNewIntroBossMP1, mTargetPos, 0x974);
  CHECK_OFFSETOF(CNewIntroBossMP1, mInitialXf, 0x98c);
  CHECK_OFFSETOF(CNewIntroBossMP1, mCurProjectile, 0x9c0);
};
#pragma clang diagnostic pop
