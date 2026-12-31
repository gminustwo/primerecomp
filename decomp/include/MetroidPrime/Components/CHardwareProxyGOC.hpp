#pragma once

#include "Kyoto/Basics/NHardwareContext.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

// Tells whether the console is docked, and where the sound comes from.
class CHardwareProxyGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CHardwareProxyGOC);

  CHardwareProxyGOC(SGOComponentInfo& info);
  ~CHardwareProxyGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryMode(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  bool UpdateHardwareMode();

  bool UpdateAudioOutputDevice();
  void QueryHardwareMode(CStateManager& mgr);
  void QueryAudioDevice(CStateManager& mgr);
  void SignalHardwareMode(CStateManager& mgr);
  void SignalAudioOutputDevice(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  NHardwareContext::EMode mMode;
  int mAudioDevice; // what CAudioManager calls it
};
CHECK_SIZEOF(CHardwareProxyGOC, 0xc0);
