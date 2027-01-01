#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrXRayHintMP1.hpp"
#include "types.h"

class CXRayHintMP1GOC : public IGameHintGOC {
public:
  COMPONENT_CASTS(CXRayHintMP1GOC);

  CXRayHintMP1GOC(SGOComponentInfo& info);
  ~CXRayHintMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  HINT_COMPONENT;

  void OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryHintState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg);

  void AddHint(CStateManager& mgr, TUniqueId sender);
  void RemoveHint(CStateManager& mgr, TUniqueId sender);

  // The game inlines this; the name is a guess.
  inline const SLdrXRayHintMP1& GetData() const { return Properties< SLdrXRayHintMP1 >(); }
};
CHECK_SIZEOF(CXRayHintMP1GOC, 0x40);
