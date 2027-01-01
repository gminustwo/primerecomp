#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IToneSelectorGOC.hpp"
#include "types.h"

struct SLdrIntActionPayload;

class CToneSelectorScriptDrivenGOC : public IToneSelectorGOC {
public:
  COMPONENT_CASTS(CToneSelectorScriptDrivenGOC);

  CToneSelectorScriptDrivenGOC(SGOComponentInfo& info);
  ~CToneSelectorScriptDrivenGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_IncrementAndWrap(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetMaxToneIndex(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetToneIndex(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_DecrementAndWrap(CStateManager& mgr, const CScriptMsg& msg);

  SToneSelection GetToneSelection(const CStateManager& mgr, int index) const override;

private:
  int mToneIndex;
  int mMaxToneIndex;
  bool mMaxWasSet;
};
CHECK_SIZEOF(CToneSelectorScriptDrivenGOC, 0x80);
