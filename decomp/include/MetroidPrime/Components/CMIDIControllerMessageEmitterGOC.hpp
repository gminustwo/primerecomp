#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NMIDIResponderUtil.hpp"
#include "types.h"

struct SLdrIntActionPayload;

class CMIDIControllerMessageEmitterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMIDIControllerMessageEmitterGOC);

  CMIDIControllerMessageEmitterGOC(SGOComponentInfo& info);
  ~CMIDIControllerMessageEmitterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_ControllerOn(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ControllerOff(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ControllerOnWithPayload(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SendControllerValue(CStateManager& mgr, int value);

  int GetControllerValue();

private:
  NMIDIResponderUtil::CResponderList mResponders;
  bool mOn;
  int mPayloadValue;
  bool mHasPayloadValue;
};
CHECK_SIZEOF(CMIDIControllerMessageEmitterGOC, 0x80);
