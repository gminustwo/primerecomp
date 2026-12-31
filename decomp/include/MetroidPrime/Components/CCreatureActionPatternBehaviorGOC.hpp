#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "MetroidPrime/Typedefs/CreatureActionSelector/ICreatureActionSelector.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
class ICreatureActionPattern;
class CCreatureDeployActionBehaviorGOC;
class CCreatureTargetingGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class ICreatureAction;

class CCreatureActionPatternBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureActionPatternBehaviorGOC);

  CCreatureActionPatternBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureActionPatternBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_EndActionPattern(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableActionPattern(CStateManager& mgr, const CScriptMsg& msg,
                                     const SLdrDataEnumValueActionPayload& payload);
  void OnAction_EnableActionPattern(CStateManager& mgr, const CScriptMsg& msg,
                                    const SLdrDataEnumValueActionPayload& payload);
  void OnAction_EnableBehavior(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableBehavior(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_AdvanceToNextActionInPattern(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, const float dt);
  bool SetupRequiredComponents(const CStateManager& mgr);
  void ConnectCreatureFunctors(CStateManager& mgr);
  void AdvanceToNextActionInPattern(CStateManager& mgr);
  void AdvanceToNextActionInPattern(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void HandleStartedAction(CStateManager& mgr, const ICreatureAction& action);
  void HandleEndedUsedAction(CStateManager& mgr, const ICreatureAction& action);
  void HandleEndedAction(CStateManager& mgr, const ICreatureAction& action);
  bool HasActionPattern(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsActionPatternOver(CStateManager& mgr, const CFSMProperties& properties) const;
  void TrySelectActionPattern(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void TrySelectActionInPattern(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  const CCreatureTargetingGOC* GetTargetingComponent(const CStateManager& mgr) const;
  const CCreatureDeployActionBehaviorGOC* GetDeployActionBehavior(const CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId mCreatureDeployActionBehaviorId;
  TUniqueId mCreatureTargetingId;
  rstl::auto_ptr< ICreatureActionSelector > mPatternSelector;
  rstl::vector< rstl::ncrc_ptr< ICreatureAction > > mPatterns;
  ICreatureActionPattern* mPattern;
  rstl::ncrc_ptr< ICreatureAction > mAction;
  bool mEnabled;
};
CHECK_SIZEOF(CCreatureActionPatternBehaviorGOC, 0x100);
