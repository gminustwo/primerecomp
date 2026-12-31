#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChromaticAberration.hpp"
#include "types.h"

class CChromaticAberrationGOC : public IGameHintGOC {
public:
  COMPONENT_CASTS(CChromaticAberrationGOC);

  CChromaticAberrationGOC(SGOComponentInfo& info);
  ~CChromaticAberrationGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  HINT_COMPONENT;

  void OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryHintState(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // The game inlines this; the name is a guess.
  inline const SLdrChromaticAberration& GetData() const { return Properties< SLdrChromaticAberration >(); }
  float GetIntensity(float time) const;
  void AddHint(CStateManager& mgr, TUniqueId sender);
  void RemoveHint(CStateManager& mgr, TUniqueId sender);
};
CHECK_SIZEOF(CChromaticAberrationGOC, 0x40);
