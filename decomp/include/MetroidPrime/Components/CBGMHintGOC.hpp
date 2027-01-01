#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBGMHint.hpp"
#include "types.h"

class CBGMHintGOC final : public IGameHintGOC {
public:
  COMPONENT_CASTS(CBGMHintGOC);

  CBGMHintGOC(SGOComponentInfo& info);
  ~CBGMHintGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  HINT_COMPONENT;

  void RemoveHint(CStateManager& mgr, TUniqueId source);

  void OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryHintState(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines this; the name is a guess.
  inline const SLdrBGMHint& GetData() const { return Properties< SLdrBGMHint >(); }
};
CHECK_SIZEOF(CBGMHintGOC, 0x40);
