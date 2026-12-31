#pragma once
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "types.h"

class CFlickerBatMP1 : public CPatternedMP1 {
public:
  enum EFlickerBatState {
    kFBS_Visible,
    kFBS_Hidden,
    kFBS_FadeIn,
    kFBS_FadeOut,
  };

  CFlickerBatMP1(CPatternedMP1::EFlavorType flavor, const CEntityInfoMP1& info,
                 const CTransform4f& xf, const CModelDataMP1& mData, const CPatternedInfoMP1& pInfo,
                 CPatternedMP1::EColliderType colType, bool startsVisible,
                 const CActorParametersMP1& actParms, bool enableLineOfSight);
  ~CFlickerBatMP1() override;
  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId uid, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  void Touch(CActorMP1& act, CStateManager& mgr) override;
  void DoUserAnimEvent(CStateManager& mgr, const CInt32POINodeMP1& node, EUserEventType type,
                       float dt) override;
  void Death(CStateManager& mgr, const CVector3f& direction, EScriptObjectState state) override;
  bool CanBeShot(const CStateManager& mgr, int p2) override;
  void Patrol(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Attack(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Shuffle(CStateManager& mgr, EStateMsg msg, float arg) override;
  void Taunt(CStateManager& mgr, EStateMsg msg, float arg) override;
  bool InPosition(CStateManager& mgr, float p2) override;
  bool HearShot(CStateManager& mgr, float p2) override;

  CFlickerBatMP1::EFlickerBatState GetFlickerBatState() const;
  void ToggleVisible(CStateManager& mgr);
  void SetFlickerBatState(CFlickerBatMP1::EFlickerBatState state, CStateManager& mgr);
  void FlickerBatStateChanged(CFlickerBatMP1::EFlickerBatState state, CStateManager& mgr);
  void CheckFadeEffect(CStateManager& mgr);
  void NotifyNeighbors(CStateManager& mgr);
  void SetHeardShot(bool heardShot);

private:
  bool IsVisible() const { return mState == kFBS_Visible; }
  float x7f0_;
  float x7f4_;
  float x7f8_;
  EFlickerBatState mState;
  float mFadeRemTime;
  float mFadeDuration;
  bool mWasInXray : 1;
  bool mHeardShot : 1;
  bool mInLOS : 1;
  bool mEnableLOSCheck : 1;

  friend struct SFlickerBatMP1Layout;
};
CHECK_SIZEOF(CFlickerBatMP1, 0x840);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SFlickerBatMP1Layout {
  CHECK_OFFSETOF(CFlickerBatMP1, mState, 0x7fc);
};
#pragma clang diagnostic pop
