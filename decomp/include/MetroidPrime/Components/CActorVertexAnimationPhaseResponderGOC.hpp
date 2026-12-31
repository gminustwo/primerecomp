#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CActorVertexAnimationPhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CActorVertexAnimationPhaseResponderGOC);

  CActorVertexAnimationPhaseResponderGOC(SGOComponentInfo& info);
  ~CActorVertexAnimationPhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mPlayListId;
  EExternallyDriven mExternallyDriven;
  float mPhase;
};
CHECK_SIZEOF(CActorVertexAnimationPhaseResponderGOC, 0xc0);
