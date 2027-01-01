#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CControlCommandDisablerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CControlCommandDisablerGOC);

  CControlCommandDisablerGOC(SGOComponentInfo& info);
  ~CControlCommandDisablerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_StartDisabling(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopDisabling(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  enum EDisableType { kDT_Commands, kDT_AllButCommands }; // names are guesses

  void Initialize();
  void DisableCommands(CStateManager& mgr, EDisableType type);
  void ReenableCommands(CStateManager& mgr, EDisableType type);

private:
  inline EDisableType GetDisableType() const;

  bool mDisabling;
  rstl::vector< CDataEnumValue > mCommands;
};
CHECK_SIZEOF(CControlCommandDisablerGOC, 0x80);
