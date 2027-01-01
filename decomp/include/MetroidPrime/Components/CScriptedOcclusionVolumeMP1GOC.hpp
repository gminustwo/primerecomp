// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CScriptedOcclusionVolumeMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CScriptedOcclusionVolumeMP1GOC);

  CScriptedOcclusionVolumeMP1GOC(SGOComponentInfo& info);
  ~CScriptedOcclusionVolumeMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CScriptedOcclusionVolumeMP1GOC, 0x40);
