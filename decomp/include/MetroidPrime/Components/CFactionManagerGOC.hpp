#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CFactionManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFactionManagerGOC);

  CFactionManagerGOC(SGOComponentInfo& info);
  ~CFactionManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetFactionManagerId(CStateManager& mgr) const;
  void ClearFactionManagerId(CStateManager& mgr) const;

};
CHECK_SIZEOF(CFactionManagerGOC, 0x40);
