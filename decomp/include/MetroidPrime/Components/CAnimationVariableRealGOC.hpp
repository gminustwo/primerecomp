#pragma once

#include "Kyoto/CStringHashedCase.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "types.h"

struct SLdrRealActionPayload;

class CChar;
class CRenderGOC;

class CAnimationVariableRealGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CAnimationVariableRealGOC);

  CAnimationVariableRealGOC(SGOComponentInfo& info);
  ~CAnimationVariableRealGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_QueryValue(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void SetVariable(CStateManager& mgr, float value);
  float GetVariable(const CStateManager& mgr) const;
  CRenderGOC* RenderGOC(CStateManager& mgr);
  const CRenderGOC* GetRenderGOC(const CStateManager& mgr) const;
  CChar* CharacterFromRenderGOC(CRenderGOC* render);
  const CChar* GetCharacterFromRenderGOC(const CRenderGOC* render) const;
  int GetVariableIdFromChar(const CChar* character) const;
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

private:
  CStringHashedCase mVariable;
  EExternallyDriven mExternallyDriven;
};
CHECK_SIZEOF(CAnimationVariableRealGOC, 0x80);
