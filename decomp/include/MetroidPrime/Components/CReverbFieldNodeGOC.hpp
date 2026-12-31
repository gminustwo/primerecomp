#pragma once

#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// How it echoes around one place.
class CReverbFieldNodeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CReverbFieldNodeGOC);

  CReverbFieldNodeGOC(SGOComponentInfo& info);
  ~CReverbFieldNodeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ApplySettings(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveSettings(CStateManager& mgr, const CScriptMsg& msg);

  void ApplySettings(CStateManager& mgr);
  void RemoveSettings(CStateManager& mgr);
  void UpdateSettings(CStateManager& mgr);

private:
  bool mEnabled;
  bool mApplied;
  NAxal::SReverbI3DL2Properties mReverb;
};
CHECK_SIZEOF(CReverbFieldNodeGOC, 0x340);
