#pragma once
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"
#include "types.h"

class CFireFleaMP1 : public CPatternedMP1 {
public:
  CFireFleaMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& mData,
               const CActorParametersMP1& actParams, const CPatternedInfoMP1& pInfo, float f1);
  ~CFireFleaMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Dead(CStateManager& mgr, EStateMsg msg, float arg) override;
  void TargetPatrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Flee(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool Delay(CStateManager& mgr, float arg) override;
  bool InPosition(CStateManager& mgr, float arg) override;
  bool HearShot(CStateManager& mgr, float arg) override;
  CPathFindSearchAdapterMP1* GetSearchPath() override;

  CVector3f AdjustMovementVec(CStateManager& mgr, const CVector3f& forward) const;
  bool MoveTooCloseToWater(CStateManager& mgr, const CVector3f& forward) const;

public:
  class CDeathCameraEffectMP1 : public CActorMP1 {
  public:
    CDeathCameraEffectMP1(const CEntityInfoMP1& info);
    ~CDeathCameraEffectMP1() override = default;

    void PreThink(float dt, CStateManager& mgr) override;
    void Think(float dt, CStateManager& mgr) override;

  private:
    static const CColor4f skEndFadeColor;
    static const CColor4f skStartFadeColor;
    static CColor4f sCurrentFadeColor;

    uint mStartFadeTime;
    uint mFadeDuration;
    uint mReverseFadeDuration;
    uint mTotalFadeDuration;
    uint mCurrentTime;
  };

private:
  const bool HeardShot() const { return !(mNearList.size() <= 0); }
  float x7f0_;
  float x7f4_;
  TEntityList mNearList;
  CVector3f mFleeDir;
  CVector3f mTargetPos;
  CPathFindSearchAdapterMP1 mPathFind;

  friend struct SFireFleaMP1Layout;
};
CHECK_SIZEOF(CFireFleaMP1, 0x1940);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SFireFleaMP1Layout {
  CHECK_OFFSETOF(CFireFleaMP1, mNearList, 0x7f8);
};
#pragma clang diagnostic pop
