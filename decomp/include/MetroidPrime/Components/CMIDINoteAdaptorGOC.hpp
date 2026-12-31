#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

struct SLdrIntActionPayload;
struct SLdrMIDINoteActionPayload;

// Plays notes with the tones of another component, and tells which note of its scale each was.
class CMIDINoteAdaptorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMIDINoteAdaptorGOC);

  CMIDINoteAdaptorGOC(SGOComponentInfo& info);
  ~CMIDINoteAdaptorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Beat(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Measure(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_NoteOff(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDINoteActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Pause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NoteOn(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDINoteActionPayload& payload);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);

  TUniqueId GetToneDataObject(const CStateManager& mgr);

private:
  CAudioHandle mHandle;
};
CHECK_SIZEOF(CMIDINoteAdaptorGOC, 0x80);
