#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CFakePlayerControlsGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CFakePlayerControlsGOC);

  CFakePlayerControlsGOC(SGOComponentInfo& info);
  ~CFakePlayerControlsGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

private:
  TFrameSignal::slot mThinkSlot;
  TUniqueId x80_;
};
CHECK_SIZEOF(CFakePlayerControlsGOC, 0xc0);
