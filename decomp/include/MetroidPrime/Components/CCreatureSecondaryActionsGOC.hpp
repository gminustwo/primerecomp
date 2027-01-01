#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;

namespace NResetObject {
class SResetContext;
}

class CCreatureDeployActionBehaviorGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureSecondaryActionsGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureSecondaryActionsGOC);

  CCreatureSecondaryActionsGOC(SGOComponentInfo& info);
  ~CCreatureSecondaryActionsGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DisableAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_EnableAction(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void ConnectCreatureFunctors(CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void TrySelectAction(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  bool CacheRequiredComponents();
  const CCreatureDeployActionBehaviorGOC* GetCreatureDeployActionBehaviorGOC(const CStateManager& mgr) const;
  inline void ResetActions();

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mDeployActionBehaviorId;
  rstl::auto_ptr< ICreatureActionSelector > mSelector;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mActions;
};
CHECK_SIZEOF(CCreatureSecondaryActionsGOC, 0xc0);
