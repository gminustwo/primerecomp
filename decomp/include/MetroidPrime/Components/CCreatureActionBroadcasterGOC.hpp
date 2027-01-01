#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NCreature.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimUserNotify;

class CCreatureActionBroadcasterGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureActionBroadcasterGOC);

  CCreatureActionBroadcasterGOC(SGOComponentInfo& info);
  ~CCreatureActionBroadcasterGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  typedef TFunctorR< void, CStateManager&, const TUniqueId, const NCreature::EBroadcastAction >
      TCreatureActionListenCallback;
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void NotifyAction(CStateManager& mgr, NCreature::EBroadcastAction action);
  void NotifyOtherCreatureAction(CStateManager& mgr, TUniqueId creature, NCreature::EBroadcastAction action);
  void ConnectCreatureActionListen(const TCreatureActionListenCallback& callback);
  void HandleShoutAnimEvent(CStateManager& mgr, const CAnimUserNotify& notify);

private:
  rstl::vector< TCreatureActionListenCallback > mListeners;
};
CHECK_SIZEOF(CCreatureActionBroadcasterGOC, 0x80);
