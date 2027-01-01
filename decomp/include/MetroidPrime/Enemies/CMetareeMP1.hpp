#pragma once
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "types.h"

class CMetareeMP1 : public CPatternedMP1 {
public:
  CMetareeMP1(const CEntityInfoMP1& info, CPatternedMP1::EFlavorType flavor, const CTransform4f& xf,
              const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
              const CDamageInfoMP1& dInfo, float f1, const CVector3f& v1, float f2,
              CBodyStateInfoMP1::EBodyType bodyType, float f3, float f4,
              const CActorParametersMP1& aParms);
  ~CMetareeMP1() override = default;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void Touch(CActorMP1& act, CStateManager& mgr) override;
  void CollidedWith(const TUniqueId& id, const CCollisionInfoListMP1& colList,
                    CStateManager& mgr) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Halt(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Active(CStateManager& mgr, EStateMsg msg, float p3) override;
  void InActive(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Flee(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Explode(CStateManager& mgr, EStateMsg msg, float p3) override;
  bool InRange(CStateManager& mgr, float arg) override;
  bool Delay(CStateManager& mgr, float p2) override;
  bool ShouldAttack(CStateManager& mgr, float p2) override;
  void ThinkAboutMove(CStateManager& mgr, float p2) override;

private:
  float mDelay;
  float mHaltDelay;
  float mDropHeight;
  CVector3f mOffset;
  float mAttackSpeed;
  CVector3f mLookPos;
  CVector3f mProjectileDelta;
  CVector3f mVelocity;
  int mFleeState;
  CDamageInfoMP1 mDamageInfo;
  CObjectId mAttackSfx;
  bool x874_0_ : 1;
  bool mStarted : 1;
  bool mDeactivated : 1;

  friend struct SMetareeMP1Layout;
};
CHECK_SIZEOF(CMetareeMP1, 0x880);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SMetareeMP1Layout {
  CHECK_OFFSETOF(CMetareeMP1, mDelay, 0x7f0);
  CHECK_OFFSETOF(CMetareeMP1, mAttackSfx, 0x864);
};
#pragma clang diagnostic pop
