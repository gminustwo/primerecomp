#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBacklight.hpp"
#include "types.h"

class CBacklightGOC : public IGameHintGOC {
public:
  COMPONENT_CASTS(CBacklightGOC);

  CBacklightGOC(SGOComponentInfo& info);
  ~CBacklightGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  HINT_COMPONENT;

  void AddHint(CStateManager& mgr, TUniqueId source);
  void RemoveHint(CStateManager& mgr, TUniqueId source);

  void OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryHintState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines this; the name is a guess.
  inline const SLdrBacklight& GetData() const { return Properties< SLdrBacklight >(); }
};
CHECK_SIZEOF(CBacklightGOC, 0x40);
