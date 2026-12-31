#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
struct SLdrIntActionPayload;

class CAttackManagerTestGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAttackManagerTestGOC);

  CAttackManagerTestGOC(SGOComponentInfo& info);
  inline ~CAttackManagerTestGOC() override {}
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ValidateSetup(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryToken(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_SetExpectedQueryResult(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_ReleaseToken(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RequestToken(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_TargetPlayer(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CancelRequest(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);

  void OnTokenRequestResponse(CStateManager& mgr, const CDataEnumValue& token,
                              const NCreatureAction::SRequestTokenResult& result);

private:
  // The names are guesses.
  TUniqueId mAttackManagerId;
  TUniqueId mTargetId;
  int mTokenId;
  int mExpectedCount;
};
CHECK_SIZEOF(CAttackManagerTestGOC, 0x80);
