#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBloomEffectHint.hpp"
#include "types.h"

class CBloomEffectHintGOC : public IGameHintGOC {
public:
  COMPONENT_CASTS(CBloomEffectHintGOC);

  CBloomEffectHintGOC(SGOComponentInfo& info);
  ~CBloomEffectHintGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  HINT_COMPONENT;

  void AddHint(CStateManager& mgr, TUniqueId source);
  void RemoveHint(CStateManager& mgr, TUniqueId source);

  void OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryHintState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines this; the name is a guess.
  inline const SLdrBloomEffectHint& GetData() const { return Properties< SLdrBloomEffectHint >(); }
};
CHECK_SIZEOF(CBloomEffectHintGOC, 0x40);
