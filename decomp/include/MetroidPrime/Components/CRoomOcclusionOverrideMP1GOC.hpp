#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Keeps its room visible, however far away it is.
class CRoomOcclusionOverrideMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRoomOcclusionOverrideMP1GOC);

  CRoomOcclusionOverrideMP1GOC(SGOComponentInfo& info);
  ~CRoomOcclusionOverrideMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaLoadedCallback(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CRoomOcclusionOverrideMP1GOC, 0x40);
