#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedCollisionUtilsMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CThardusRockProjectileMP1 : public CPatternedMP1 {
public:
  enum EProjectileState { kPS_Zero, kPS_One, kPS_Two, kPS_Three };
  enum EModifyMaterial {
    kMM_Add,
    kMM_Remove,
  };

  CThardusRockProjectileMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                            const CModelDataMP1& modelData, const CActorParametersMP1& aParms,
                            const CPatternedInfoMP1& patternedInfo,
                            const rstl::vector< CModelDataMP1 >& mDataVec, CObjectId stateMachine,
                            float f1);
  ~CThardusRockProjectileMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float arg) override;
  void LoopedAttack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void GetUp(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Lurk(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool Delay(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool HitSomething(CStateManager& mgr, float arg) override;
  bool ShouldMove(CStateManager& mgr, float arg) override;

  void InitializeCollisionManager(CStateManager& mgr);
  void SetChildrenActive(CStateManager& mgr, bool active);
  void AddParticleEffect(CStateManager& mgr, CObjectId particle, const CVector3f& position,
                         const CVector3f& scale, int unk);
  void ModifyChildrenMaterial(CStateManager& mgr, CThardusRockProjectileMP1::EModifyMaterial modify,
                              EMaterialTypesMP1 material);
  void UpdateDestroyableRockPositions(CStateManager& mgr);
  void UpdateDestroyableRockCollisionActors(CStateManager& mgr);
  void AddDeathEffects(CStateManager& mgr, const CVector3f& position);
  void AddSphereCollisionList(const CPatternedCollisionUtilsMP1::SSphereJointInfo* info, int count,
                              rstl::vector< SJointCollisionDescriptionMP1 >& list);
  void SetMaterialProperties(rstl::single_ptr< CCollisionActorManagerMP1,
                                               rstl::single_ptr_details::default_traits >& colMgr,
                             CStateManager& mgr);
  void AddGravity(CStateManager& mgr);

  // The game inlines these.
  inline void SetState(EProjectileState state) { mAiState = state; }
  inline void SetGetUpDelayTime(float time) { mDelayTime = time; }
  inline void SetAttackDelayTime(float time) { mAttackTime = time; }
  inline void SetThardusId(TUniqueId id) { mThardusId = id; }

  static const float skGroundShakeAmount;
  static const float skGroundShakeDuration;
  static const float skMaxGroundShakeRadius;
  static const float skMoveSpeedModifier;
  static const float skEnragedMoveSpeedModifier;
  static const float skThermalHeat;
  static const float skGravityModifier;
  static const float skThermalFlashFullTimeRockExplodes;
  static const float skScreenShakeAmount;
  static const float skScreenShakeRadius;
  static const float skScreenShakeDuration;
  static const float skExplosionRadius;

private:
  friend class CThardusMP1;

  static const CPatternedCollisionUtilsMP1::SSphereJointInfo skJointInfoList[1];

  float x7f0_;
  int mAiState;
  TUniqueId x7f8_;
  bool x7fc_;
  EAnimState mAnimState;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorMgr;
  rstl::vector< CModelDataMP1 > mRockModels;
  rstl::vector< TUniqueId > mDestroyableRocks;
  CObjectId mStateMachineId;
  uint mRocksDestroyed;
  bool x844_;
  float mDelayTime;
  float mAttackTime;
  CVector3f x850_;
  bool x85c_;
  float x860_;
  CObjectId x864_;
  CObjectId x874_;
  CObjectId x884_;
  TUniqueId mThardusId;
  CObjectId x898_;
  CObjectId x8a8_;
  bool x8b8_;
  bool x8b9_;
  bool mEnraged;
  int mCameraShakerId;

  friend struct SThardusRockProjectileMP1Layout;
};
CHECK_SIZEOF(CThardusRockProjectileMP1, 0x8c0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SThardusRockProjectileMP1Layout {
  CHECK_OFFSETOF(CThardusRockProjectileMP1, x7f0_, 0x7f0);
  CHECK_OFFSETOF(CThardusRockProjectileMP1, mStateMachineId, 0x830);
  CHECK_OFFSETOF(CThardusRockProjectileMP1, x850_, 0x850);
  CHECK_OFFSETOF(CThardusRockProjectileMP1, mThardusId, 0x894);
  CHECK_OFFSETOF(CThardusRockProjectileMP1, mCameraShakerId, 0x8bc);
};
#pragma clang diagnostic pop
