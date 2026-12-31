#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IGameHintGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogHint.hpp"
#include "types.h"

class CVolumetricFogHintGOC : public IGameHintGOC {
public:
  COMPONENT_CASTS(CVolumetricFogHintGOC);

  CVolumetricFogHintGOC(SGOComponentInfo& info);
  ~CVolumetricFogHintGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  HINT_COMPONENT;

  void OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Remove(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryHintState(CStateManager& mgr, const CScriptMsg& msg);

  void AddHint(CStateManager& mgr, TUniqueId sender);
  void RemoveHint(CStateManager& mgr, TUniqueId sender);

  // The game inlines this; the name is a guess.
  inline const SLdrVolumetricFogHint& GetData() const { return Properties< SLdrVolumetricFogHint >(); }
};
CHECK_SIZEOF(CVolumetricFogHintGOC, 0x40);
