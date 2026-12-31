#pragma once
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "types.h"

class CTryclopsMP1 : public CPatternedMP1 {
public:
  CTryclopsMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
               const CPatternedInfoMP1& pInfo, const CActorParametersMP1& actParms,
               float suckForceMultiplier, float suckAngle, float suckRange, float launchSpeed);
  ~CTryclopsMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability() const override;
  const CDamageVulnerabilityMP1* GetDamageVulnerability(TUniqueId p1, const CVector3f& p2,
                                                        const CVector3f& p3,
                                                        const CDamageInfoMP1& p4) const override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  bool IsListening() const override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFind(CStateManager& mgr, EStateMsg msg, float dt) override;
  void SelectTarget(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetPlayer(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TargetCover(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void JumpBack(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Shuffle(CStateManager& mgr, EStateMsg msg, float dt) override;
  void TurnAround(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Crouch(CStateManager& mgr, EStateMsg msg, float p3) override;
  void GetUp(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Suck(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Cover(CStateManager& mgr, EStateMsg msg, float p3) override;
  void Approach(CStateManager& mgr, EStateMsg msg, float dt) override;
  void PathFindEx(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Dizzy(CStateManager& mgr, EStateMsg msg, float p3) override;
  bool InAttackPosition(CStateManager& mgr, float p2) override;
  bool InRange(CStateManager& mgr, float p2) override;
  bool InMaxRange(CStateManager& mgr, float arg) override;
  bool InDetectionRange(CStateManager& mgr, float arg) override;
  bool SpotPlayer(CStateManager& mgr, float p2) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool HearShot(CStateManager& mgr, float p2) override;
  bool CoverBlown(CStateManager& mgr, float p2) override;
  bool Inside(CStateManager& mgr, float arg) override;
  bool ShouldRetreat(CStateManager& mgr, float p2) override;
  bool IsDizzy(CStateManager& mgr, float p2) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;

  bool BallCloseToCollision(const CStateManager& mgr) const;
  bool ObjectInVortexArea(const CVector3f& pos, const CVector3f& center, const CAABox& bounds,
                          const CStateManager& mgr);
  bool TargetCaught(const CVector3f& pos, float range);
  void AttractPlayer(CStateManager& mgr, float dt);
  void AttractBomb(CStateManager& mgr, float dt);
  void CenterPlayer(CStateManager& mgr, const CVector3f& pos, float dt);
  void SetPlayerPosition(CStateManager& mgr, const CVector3f& p2);
  void SetBombPosition(CStateManager& mgr);
  void ApplySeparationBehavior(CStateManager& mgr);
  void ShootPlayer(CStateManager& mgr, const CTransform4f& xf, float speed);
  void ShootBomb(CStateManager& mgr, const CTransform4f& xf);

private:
  static const CDamageVulnerabilityMP1 skPowerBombVulnerability;
  static const CVector3f kBombPosOffset;
  static const float kBallPosBias;
  static const char* skLockOnLctr;
  static const char* const kMouthLctr;

  CPathFindSearchAdapterMP1 mPathFindSearch;
  CTransform4f mPlayerRotation;
  CTransform4f mPlayerTransform;
  float mSuckForceMultiplier;
  float mMinSuckAngleProj;
  float mSuckRange;
  float mLaunchSpeed;
  float mIgnoreMorphballTimer;
  uint x96c_;
  TUniqueId mBombId;
  TUniqueId x974_;
  bool mShotTarget : 1;
  bool mTargetingBomb : 1;
  bool mVulnerable : 1;
  bool mDizzy : 1;
  bool mBallCloseToCollision : 1;

  friend struct STryclopsMP1Layout;
};
CHECK_SIZEOF(CTryclopsMP1, 0x980);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct STryclopsMP1Layout {
  CHECK_OFFSETOF(CTryclopsMP1, mPlayerRotation, 0x8f8);
  CHECK_OFFSETOF(CTryclopsMP1, mBombId, 0x970);
};
#pragma clang diagnostic pop
