#pragma once
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CSpankWeedMP1 : public CPatternedMP1 {
public:
  struct SSphereJointInfo {
    const char* name;
    float radius;
  };

  CSpankWeedMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
                const CActorParametersMP1& actParms, const CPatternedInfoMP1& pInfo,
                float maxDetectionRange, float maxHearingRange, float maxSightRange,
                float hideTime);
  ~CSpankWeedMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  CVector3f GetOrbitPosition(const CStateManager& mgr) const override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  bool ShouldUseCollisionActorOwnerForResponseType() const override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void KnockBack(const CVector3f& backVec, CStateManager& mgr, const CDamageInfoMP1& info,
                 float magnitude, bool direct, bool inDeferred) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void FadeIn(CStateManager& mgr, EStateMsg msg, float arg) override;
  void FadeOut(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Lurk(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Flinch(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool Attacked(CStateManager& mgr, float arg) override;
  bool InRange(CStateManager& mgr, float arg) override;
  bool InDetectionRange(CStateManager& mgr, float arg) override;
  bool Delay(CStateManager& mgr, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool HearPlayer(CStateManager& mgr, float arg) override;

  bool CanBeKnockedBack() const;
  float GetDistanceToPlayerSquared(const CStateManager& mgr);

private:
  float mMaxDetectionRange;
  float mDetectionHeightRange;
  float mMaxHearingRange;
  float mMaxSightRange;
  float mHideTime;
  bool mCanKnockBack;
  float x808_; // new: 1 while it attacks, else 0, over a second
  CVector3f mRetreatOrigin;
  TUniqueId x818_;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionMgr;
  bool mIsHiding;
  CVector3f mLockonOffset;
  CVector3f mLockonTarget;
  int mState;
  int mPreviousState;
  int mAnimPhase;
  CSegId mRootSegId; // new

  static const SSphereJointInfo skSphereJointInfoList[];

  friend struct SSpankWeedMP1Layout;
};
CHECK_SIZEOF(CSpankWeedMP1, 0x880);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SSpankWeedMP1Layout {};
#pragma clang diagnostic pop
