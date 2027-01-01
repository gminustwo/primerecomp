#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CSplineMotionGOC;

class CAnimatedMeterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAnimatedMeterGOC);

  CAnimatedMeterGOC(SGOComponentInfo& info);
  ~CAnimatedMeterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Update(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void SetValues(float count, float capacity, float maxCapacity);
  void SetCountFromPhase(float phase);
  void SnapToCount(CStateManager& mgr, float count);

private:
  enum EDeltaValueState { kDVS_Increased, kDVS_IncreasedMuch, kDVS_Decreased, kDVS_Unchanged }; // names are guesses

  inline float GetPhase() const;
  void SetMeterAndCheckForBoundsChanges(CStateManager& mgr, float phase);
  void SetDeltaValueState(CStateManager& mgr, float delta);
  CSplineMotionGOC* SplineMotionGOC(CStateManager& mgr, TUniqueId id) const;

  TFrameSignal::slot mThinkSlot;
  TUniqueId mSplineMotionId;
  bool mUpdateValues;
  float mCount;
  float mCapacity;
  float mMaxCapacity;
  float mPhase;           // how full it is
  float mTransitionStart; // the phase it moves away from
  float mMeter;           // how full it looks
  float mTransitionTime;
  float mTransitionDuration;
  EDeltaValueState mDeltaValueState;
};
CHECK_SIZEOF(CAnimatedMeterGOC, 0xc0);
