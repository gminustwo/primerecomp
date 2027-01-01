#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAiTargetManager.hpp"
#include "types.h"

class CAiTargetManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAiTargetManagerGOC);

  CAiTargetManagerGOC(SGOComponentInfo& info);
  ~CAiTargetManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetAiTargetManagerId(CStateManager& mgr) const;
  void ClearAiTargetManagerId(CStateManager& mgr) const;

  inline const SLdrAiTargetManager& GetManagerProperties() const { return Properties< SLdrAiTargetManager >(); }
};
CHECK_SIZEOF(CAiTargetManagerGOC, 0x40);
