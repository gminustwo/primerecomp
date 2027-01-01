#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// // Moves what it is linked to into another list of what to draw.
class CRenderGroupGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRenderGroupGOC);

  CRenderGroupGOC(SGOComponentInfo& info);
  ~CRenderGroupGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_StopGroup(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartGroup(CStateManager& mgr, const CScriptMsg& msg);

  void EnableRenderGroup(CStateManager& mgr, bool enable);

  void MoveItemsToList(CStateManager& mgr, ushort list);
};
CHECK_SIZEOF(CRenderGroupGOC, 0x40);
