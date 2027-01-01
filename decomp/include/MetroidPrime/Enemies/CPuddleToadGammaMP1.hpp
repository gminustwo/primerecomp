#pragma once
#include "Collision/COBBoxCollisionTree.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CPuddleToadGammaMP1 : public CPatternedMP1 {
public:
  CPuddleToadGammaMP1(const CEntityInfoMP1& info, CPatternedMP1::EFlavorType flavor,
                      const CTransform4f& xf, const CModelDataMP1& mData,
                      const CPatternedInfoMP1& pInfo, const CActorParametersMP1& aParms,
                      float suckForceMultiplier, float suckAngle, float playerSuckRange,
                      CVector3f localShootDir, float playerShootSpeed, float shouldAttackWaitTime,
                      float spotPlayerWaitTime, const CDamageInfoMP1& playerShootDamage,
                      const CDamageInfoMP1& dInfo2, CObjectId collisionTreeId);
  ~CPuddleToadGammaMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId p1, const CVector3f& pos,
                                                        const CVector3f& p3,
                                                        const CDamageInfoMP1& p4) const override;
  rstl::optional_object< CAABox > GetTouchBounds() const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  CTransform4f GetPrimitiveTransform() const override;
  void Attack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Active(CStateManager& mgr, EStateMsg msg, float p3) override;
  void InActive(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Crouch(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Suck(CStateManager& mgr, EStateMsg msg, float dt) override;
  bool InAttackPosition(CStateManager& mgr, float p2) override;
  bool SpotPlayer(CStateManager& mgr, float p2) override;
  bool ShouldAttack(CStateManager& mgr, float p2) override;
  bool Inside(CStateManager& mgr, float p2) override;
  bool LostInterest(CStateManager& mgr, float p2) override;

  bool PlayerInVortexArea(const CStateManager& mgr);
  void SuckPlayer(CStateManager& mgr, float arg);
  void CenterPlayer(CStateManager& mgr, const CVector3f& pos, float dt);
  void ShootPlayer(CStateManager& mgr, float speed);
  void SetSolid(CStateManager& mgr, bool solid);
  void PositionCamera(CStateManager& mgr);
  void SetPlayerPosition(CStateManager& mgr, const CVector3f& pos);

private:
  static const char* mMouthLocatorName;
  static const char* mBellyLocatorName;
  static const CVector3f skBellyOffset;

  int mStateProg;
  float mWaitTimer;
  CDamageInfoMP1 mPlayerShootDamage;
  CDamageInfoMP1 mDInfo2;
  float mSuckForceMultiplier;
  float mMinSuckAngleProj;
  float mPlayerSuckRange;
  CVector3f mLocalShootDir;
  float mPlayerShootSpeed;
  float mShouldAttackWaitTime;
  float mSpotPlayerWaitTime;
  CVector3f mSuckPoint;
  CVector3f mDamageablePoint;
  rstl::optional_object< TLockedToken< COBBoxCollisionTree > > mCollisionTree;
  bool mPlayerInside : 1;
  bool mWaitTimerActive : 1;
  bool mShotPlayer : 1;

  friend struct SPuddleToadGammaMP1Layout;
};
CHECK_SIZEOF(CPuddleToadGammaMP1, 0x8c0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPuddleToadGammaMP1Layout {
  CHECK_OFFSETOF(CPuddleToadGammaMP1, mStateProg, 0x7f0);
  CHECK_OFFSETOF(CPuddleToadGammaMP1, mSuckForceMultiplier, 0x858);
  CHECK_OFFSETOF(CPuddleToadGammaMP1, mSuckPoint, 0x87c);
  CHECK_OFFSETOF(CPuddleToadGammaMP1, mCollisionTree, 0x894);
};
#pragma clang diagnostic pop
