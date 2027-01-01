#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CNavigationOffMeshLinkGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CNavigationOffMeshLinkGOC);

  CNavigationOffMeshLinkGOC(SGOComponentInfo& info);
  ~CNavigationOffMeshLinkGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CNavigationOffMeshLinkGOC, 0x40);
