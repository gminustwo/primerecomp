#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

class CDrivableGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CDrivableGOC);

  CDrivableGOC(SGOComponentInfo& info);
  ~CDrivableGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // Who moves it, and who turns it. The name is a guess.
  inline void SetDriver(TUniqueId driver, TUniqueId orientation) {
    x40_ = driver;
    x44_ = orientation;
  }

private:
  TUniqueId x40_;
  TUniqueId x44_;
};
CHECK_SIZEOF(CDrivableGOC, 0x80);
