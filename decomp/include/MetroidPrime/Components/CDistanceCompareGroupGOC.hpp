#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CDistanceCompareGroupGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDistanceCompareGroupGOC);

  CDistanceCompareGroupGOC(SGOComponentInfo& info);
  ~CDistanceCompareGroupGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_QueryFarthest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryClosest(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CDistanceCompareGroupGOC, 0x40);
