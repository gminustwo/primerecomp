#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CSkinSwapGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CSkinSwapGOC);

  CSkinSwapGOC(SGOComponentInfo& info);
  ~CSkinSwapGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_UseSkin1(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseSkin9(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseSkin0(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseSkin8(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseSkin4(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseSkin7(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseSkin3(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseSkin2(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseSkin6(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_UseSkin5(CStateManager& mgr, const CScriptMsg& msg);

  void SetSkinType(CStateManager& mgr, int skin);
};
CHECK_SIZEOF(CSkinSwapGOC, 0x40);
