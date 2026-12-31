#pragma once
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Particles/CParticleElectric2.hpp"
#include "Kyoto/Particles/CParticleElectric2Description.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CPhazonHealingNoduleMP1 : public CPatternedMP1 {
public:
  CPhazonHealingNoduleMP1(const CStateManager& mgr, const CEntityInfoMP1& info,
                          const CTransform4f& xf, const CModelDataMP1& mData,
                          const CActorParametersMP1& actParams, const CPatternedInfoMP1& pInfo,
                          CObjectId electricId, const rstl::string& actorLctr);
  ~CPhazonHealingNoduleMP1() override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void CalculateRenderBounds() override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void Death(CStateManager& mgr, const CVector3f& p2, EScriptObjectState p3) override;
  void KnockBack(const CVector3f& p1, CStateManager& mgr, const CDamageInfoMP1& p3, float p4,
                 bool p5, bool p6) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Lurk(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Growth(CStateManager& mgr, EStateMsg msg, float dt) override;
  void Faint(CStateManager& mgr, EStateMsg msg, float dt) override;
  bool InRange(CStateManager& mgr, float p2) override;
  bool InDetectionRange(CStateManager& mgr, float p2) override;
  bool AnimOver(CStateManager& mgr, float p2) override;
  void MassiveDeath(CStateManager& mgr, CPatternedMP1::EPlaySound p2) override;
  void MassiveFrozenDeath(CStateManager& mgr) override;
  void PhazeOut(CStateManager& mgr) override;

  void UpdateElectricEffectLocations(const CStateManager& mgr);

private:
  // Where a nodule is in its growth or its faint.
  enum EStepState { kSS_Start, kSS_Unused, kSS_Stepping, kSS_Over };

  NEffectUtils::SExternalDataHelper mParticleData;
  int mActive;
  bool mEmitting;
  TUniqueId mConnId;
  TLockedToken< CParticleElectric2Description > mElectricDesc;
  rstl::ncrc_ptr< CParticleElectric2 > mParticleElectric;
  CHealthInfoMP1 mInitialHealthInfo;
  int mState;
  rstl::string mActorLctr;

  friend struct SPhazonHealingNoduleMP1Layout;
};
CHECK_SIZEOF(CPhazonHealingNoduleMP1, 0x8c0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPhazonHealingNoduleMP1Layout {
  CHECK_OFFSETOF(CPhazonHealingNoduleMP1, mActive, 0x828);
  CHECK_OFFSETOF(CPhazonHealingNoduleMP1, mElectricDesc, 0x838);
  CHECK_OFFSETOF(CPhazonHealingNoduleMP1, mInitialHealthInfo, 0x860);
  CHECK_OFFSETOF(CPhazonHealingNoduleMP1, mActorLctr, 0x870);
};
#pragma clang diagnostic pop
