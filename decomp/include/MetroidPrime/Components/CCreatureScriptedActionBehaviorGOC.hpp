#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
class ICreatureAction;
class CCreatureDeployActionBehaviorGOC;
class CDataEnumValue;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureScriptedActionBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureScriptedActionBehaviorGOC);

  enum ERequestType : int { kRT_None = -1, kRT_Action, kRT_Collection }; // the names of the values are guesses

  CCreatureScriptedActionBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureScriptedActionBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SelectAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_InterruptAction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SelectActionFromCollection(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrDataEnumValueActionPayload& payload);
  void OnAction_EnableDeployScriptedAction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableDeployScriptedAction(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CancelSelectionRequest(CStateManager& mgr, const CScriptMsg& msg);

  void AfterThink(CStateManager& mgr, float dt);
  bool CacheRequiredComponents();
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  bool HasRequest(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldDeployAction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool ShouldInterruptAction(CStateManager& mgr, const CFSMProperties& properties) const;
  void TrySelectAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ScriptedAction(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void StartRequest(const CDataEnumValue& action, ERequestType request);
  void StopRequest();
  const CCreatureDeployActionBehaviorGOC* GetCreatureDeployActionBehaviorGOC(const CStateManager& mgr) const;

private:
  TFrameSignal::slot mAfterThinkSlot;
  TUniqueId mCreatureDeployActionBehaviorId;
  CDataEnumValue mAction;
  ERequestType mRequest;
  float mTimeLeft;
  bool mDeployEnabled;
  bool mActing;
  bool mInterrupted;
};
CHECK_SIZEOF(CCreatureScriptedActionBehaviorGOC, 0xc0);
