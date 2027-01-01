#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CActorKeyframePhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CActorKeyframePhaseResponderGOC);

  CActorKeyframePhaseResponderGOC(SGOComponentInfo& info);
  ~CActorKeyframePhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag, int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index, const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mKeyframeId;
  float mPhase;
  bool mDriven;
  int mAnimId; // what it drives
};
CHECK_SIZEOF(CActorKeyframePhaseResponderGOC, 0xc0);
