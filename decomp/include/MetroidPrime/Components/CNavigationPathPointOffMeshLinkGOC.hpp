// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CNavigationPathPointOffMeshLinkGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CNavigationPathPointOffMeshLinkGOC);

  CNavigationPathPointOffMeshLinkGOC(SGOComponentInfo& info);
  ~CNavigationPathPointOffMeshLinkGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CNavigationPathPointOffMeshLinkGOC, 0x40);
