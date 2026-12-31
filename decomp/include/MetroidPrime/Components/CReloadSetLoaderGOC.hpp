#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// Loads and unloads sets of layers of its room.
class CReloadSetLoaderGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CReloadSetLoaderGOC);

  CReloadSetLoaderGOC(SGOComponentInfo& info);
  ~CReloadSetLoaderGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Unload(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Load(CStateManager& mgr, const CScriptMsg& msg);
};
CHECK_SIZEOF(CReloadSetLoaderGOC, 0x40);
