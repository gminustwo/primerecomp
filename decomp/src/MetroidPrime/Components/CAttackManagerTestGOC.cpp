#include "MetroidPrime/Components/CAttackManagerTestGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAttackManagerGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"

// The names of the events are guesses.
static const NScriptMsg::EScriptEvent skSE_ManagerFound = {0xc94404f3};
static const NScriptMsg::EScriptEvent skSE_NoManagerFound = {0xe78bc2a7};
static const NScriptMsg::EScriptEvent skSE_TokenGranted = {0x0d339567};
static const NScriptMsg::EScriptEvent skSE_TokenRefused = {0xc0ce52fe};
static const NScriptMsg::EScriptEvent skSE_QueryAsExpected = {0x611e2c38};
static const NScriptMsg::EScriptEvent skSE_QueryNotAsExpected = {0xe6a030e1};
static const NScriptMsg::EScriptEvent skSE_ExpectedResultSet = {0x07043994};
static const NScriptMsg::EScriptEvent skSE_TokenReleased = {0x0ec6deb8};

COMPONENT_CASTS_SOURCE(CAttackManagerTestGOC, 0x6acaa7da)

CAttackManagerTestGOC::CAttackManagerTestGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAttackManagerId(kInvalidUniqueId)
, mTargetId(kInvalidUniqueId)
, mTokenId(-1)
, mExpectedCount(0) {}

COMPONENT_TYPE_SOURCE(CAttackManagerTestGOC, 0x6acaa7da)

COMPONENT_INTERFACE_SOURCE(CAttackManagerTestGOC, 0x6acaa7da)

void CAttackManagerTestGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
}

void CAttackManagerTestGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1119c223:
    OnAction_ValidateSetup(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x45e1c5bc:
    OnAction_QueryToken(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0x47b3ca50:
    OnAction_SetExpectedQueryResult(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x9d8c5fce:
    OnAction_Reset(mgr, msg);
    break;
  case 0xa427c87f:
    OnAction_CancelRequest(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  case 0xce2dfef2:
    OnAction_TargetPlayer(mgr, msg);
    break;
  case 0xe33a0b01:
    OnAction_ReleaseToken(mgr, msg);
    break;
  case 0xe4a80dce:
    OnAction_RequestToken(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

void CAttackManagerTestGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAttackManagerTestGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CAttackManagerTestGOC::OnAction_ValidateSetup(CStateManager& mgr, const CScriptMsg&) {
  const TAreaId area = EntityGOC()->GetAreaId();
  const CGameObjectComponent* const target = mgr.GetObjectManager().GetComponentById(mTargetId);
  if (target != nullptr && target->EntityGOC() != nullptr) {
    mAttackManagerId = CAttackManagerGOC::FindBestAttackManager(mgr, *EntityGOC(), *target->EntityGOC(), area);
  }
  const CAttackManagerGOC* const manager =
      CAttackManagerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mAttackManagerId));
  QueueScriptMsgs(manager != nullptr ? skSE_ManagerFound : skSE_NoManagerFound, mgr);
}

void CAttackManagerTestGOC::OnAction_Reset(CStateManager&, const CScriptMsg&) {
  mAttackManagerId = kInvalidUniqueId;
  mTargetId = kInvalidUniqueId;
  mTokenId = -1;
  mExpectedCount = 0;
}

void CAttackManagerTestGOC::OnAction_TargetPlayer(CStateManager& mgr, const CScriptMsg&) {
  if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
    mTargetId = player->GetEntityUniqueId();
  }
}

void CAttackManagerTestGOC::OnAction_RequestToken(CStateManager& mgr, const CScriptMsg&,
                                                  const SLdrDataEnumValueActionPayload& payload) {
  if (CAttackManagerGOC* const manager =
          CAttackManagerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mAttackManagerId))) {
    NCreatureAction::SActionTokenRequest request;
    request.mCreature = GetEntityUniqueId();
    request.mArea = mgr.AreaManager()->GetCurrentAreaId();
    request.mToken = payload.mValue;
    request.mCallback = TFunctorR< void, CStateManager&, const CDataEnumValue&, const NCreatureAction::SRequestTokenResult& >(
        this, &CAttackManagerTestGOC::OnTokenRequestResponse);
    manager->RequestToken(mgr, request);
  }
}

void CAttackManagerTestGOC::OnAction_ReleaseToken(CStateManager& mgr, const CScriptMsg&) {
  if (CAttackManagerGOC* const manager =
          CAttackManagerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mAttackManagerId))) {
    manager->ReleaseToken(mgr.AreaManager()->GetCurrentAreaId(), mTokenId);
    QueueScriptMsgs(skSE_TokenReleased, mgr);
  }
}

void CAttackManagerTestGOC::OnAction_QueryToken(CStateManager& mgr, const CScriptMsg&,
                                                const SLdrDataEnumValueActionPayload& payload) {
  NCreatureAction::SActionTokenQuery query;
  query.mToken = payload.mValue;
  query.mArea = mgr.AreaManager()->GetCurrentAreaId();
  if (const CAttackManagerGOC* const manager =
          CAttackManagerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mAttackManagerId))) {
    const int count = manager->GetNumAvailableTokens(query);
    QueueScriptMsgs(count == mExpectedCount ? skSE_QueryAsExpected : skSE_QueryNotAsExpected, mgr);
  }
}

void CAttackManagerTestGOC::OnAction_SetExpectedQueryResult(CStateManager& mgr, const CScriptMsg&,
                                                            const SLdrIntActionPayload& payload) {
  mExpectedCount = payload.x8_;
  QueueScriptMsgs(skSE_ExpectedResultSet, mgr);
}

void CAttackManagerTestGOC::OnAction_CancelRequest(CStateManager& mgr, const CScriptMsg&,
                                                   const SLdrDataEnumValueActionPayload& payload) {
  if (CAttackManagerGOC* const manager =
          CAttackManagerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mAttackManagerId))) {
    NCreatureAction::SActionTokenRequester requester;
    requester.mArea = mgr.AreaManager()->GetCurrentAreaId();
    requester.mCreature = GetEntityUniqueId();
    requester.mToken = payload.mValue;
    manager->CancelRequest(requester);
  }
}

void CAttackManagerTestGOC::OnTokenRequestResponse(CStateManager& mgr, const CDataEnumValue&,
                                                   const NCreatureAction::SRequestTokenResult& result) {
  mTokenId = result.mTokenId;
  QueueScriptMsgs(result.mRefused ? skSE_TokenRefused : skSE_TokenGranted, mgr);
}

COMPONENT_CONSTRUCT(CAttackManagerTestGOC)
COMPONENT_SIZE(CAttackManagerTestGOC)
