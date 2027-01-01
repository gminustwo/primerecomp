#pragma once
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CCollisionActorManagerMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFlaahgraTentacleMP1 : public CPatternedMP1 {
public:
  struct SSphereJointInfo {
    const char* name;
    float radius;
  };

  CFlaahgraTentacleMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                       const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                       const CActorParametersMP1& actParms);
  ~CFlaahgraTentacleMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  CVector3f GetAimPosition(const CStateManager& mgr, float dt) const override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void InActive(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Retreat(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool AnimOver(CStateManager& mgr, float arg) override;
  bool ShouldAttack(CStateManager& mgr, float arg) override;
  bool Inside(CStateManager& mgr, float arg) override;

  void SetupCollisionManager(CStateManager& mgr);
  void ExtractTentacle(CStateManager& mgr);
  void RetractTentacle(CStateManager& mgr);
  void SaveBombSlotInfo(CStateManager& mgr);
  void AddSphereCollisionList(const CFlaahgraTentacleMP1::SSphereJointInfo* sphereJoints,
                              int jointCount,
                              rstl::vector< SJointCollisionDescriptionMP1 >& outJoints);

private:
  int mAttackPhase;
  rstl::single_ptr< CCollisionActorManagerMP1 > mCollisionActorMgr;
  float mPlayerInsideTime;
  float mAttackDelay;
  float mForcedAttackTime;
  TUniqueId mTentacleTipAct;
  CVector3f mForceVector;
  TUniqueId mTriggerId;
  bool mExtracting : 1; // the names of this and of the times are guesses

  static const SSphereJointInfo skJointList[];
  static const char* const skpTentacleTip;

  friend struct SFlaahgraTentacleMP1Layout;
};
CHECK_SIZEOF(CFlaahgraTentacleMP1, 0x840);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SFlaahgraTentacleMP1Layout {
  CHECK_OFFSETOF(CFlaahgraTentacleMP1, mAttackPhase, 0x7f0);
  CHECK_OFFSETOF(CFlaahgraTentacleMP1, mPlayerInsideTime, 0x800);
  CHECK_OFFSETOF(CFlaahgraTentacleMP1, mForceVector, 0x810);
};
#pragma clang diagnostic pop
