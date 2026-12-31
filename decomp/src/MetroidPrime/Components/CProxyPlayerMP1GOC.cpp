#include "MetroidPrime/Components/CProxyPlayerMP1GOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerMorphBallStateMP1EventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerVisorMP1EventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScanStateEventMP1EventCriteria.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_VisorTurnedOff = {0x94aa10ef};
static const NScriptMsg::EScriptEvent skSE_VisorTurnedOn = {0xd621cfa5};
static const NScriptMsg::EScriptEvent skSE_VisorAnswer = {0x3c87837f};
static const NScriptMsg::EScriptEvent skSE_ScanState = {0xa89a234b};
static const NScriptMsg::EScriptEvent skSE_MorphBallState = {0x66f9272c};
static const NScriptMsg::EScriptEvent skSE_EnteredFluid = {0xcc17e9b1};
static const NScriptMsg::EScriptEvent skSE_LeftFluid = {0x42604bc6};
static const NScriptMsg::EScriptEvent skSE_PhazonBeamOn = {0x1407878};
static const NScriptMsg::EScriptEvent skSE_PhazonBeamOff = {0x93cda5e};
static const NScriptMsg::EScriptEvent skSE_Frozen = {0x9127f443};
static const NScriptMsg::EScriptEvent skSE_Thawed = {0x468a0080};
static const NScriptMsg::EScriptEvent skSE_Died = {0xdd9a1234};
static const NScriptMsg::EScriptEvent skSE_PowerBomb = {0xcb195635};

static const ETypedefInterfaceType skVisorCriteria = ETypedefInterfaceType(0x8de0e586);
static const ETypedefInterfaceType skScanStateCriteria = ETypedefInterfaceType(0x9705f9da);
static const ETypedefInterfaceType skMorphBallCriteria = ETypedefInterfaceType(0xfd382654);
static const ETypedefInterfaceType skBoolCriteria = ETypedefInterfaceType(0xbcb6fefa);

static inline CEntityGOC* PlayerEntity(CStateManager& mgr) {
  return GameLogicMP1(mgr).GetPlayer()->GetOwnerGOC()->EntityGOC();
}

static inline NScriptMsg::SOriginator OriginatorOfObject(const CEntityGOC& entity) {
  return NScriptMsg::SOriginator(entity.GetUniqueId(), entity.Placement().mTransform);
}

COMPONENT_CASTS_SOURCE(CProxyPlayerMP1GOC, 0x5797d3c7)

CProxyPlayerMP1GOC::CProxyPlayerMP1GOC(SGOComponentInfo& info)
: IProxyGOC(info) {}

COMPONENT_TYPE_SOURCE(CProxyPlayerMP1GOC, 0x5797d3c7)

void CProxyPlayerMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CProxyPlayerMP1GOC::~CProxyPlayerMP1GOC() {}

const CEntityGOC* CProxyPlayerMP1GOC::GetRepresentativeEntity(const CStateManager& mgr) const {
  return GameLogicMP1(mgr).GetPlayer()->GetOwnerGOC()->EntityGOC();
}

CEntityGOC* CProxyPlayerMP1GOC::RepresentativeEntity(CStateManager& mgr) {
  return GameLogicMP1(mgr).GetPlayer()->GetOwnerGOC()->EntityGOC();
}

void CProxyPlayerMP1GOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  CStateManagerGameLogicMP1& game = GameLogicMP1(mgr);
  mVisorTransitionStarted =
      game.PlayerState()->ConnectVisorTransitionStartedCallback({this, &CProxyPlayerMP1GOC::VisorTransitionStarted});
  mScanStateChanged = game.GetPlayer()->ConnectScanStateChangedCallback({this, &CProxyPlayerMP1GOC::ScanStateChanged});
  mEnteredMorphBallState =
      game.GetPlayer()->ConnectEnteredMorphBallStateCallback({this, &CProxyPlayerMP1GOC::EnteredMorphBallState});
  mInsideFluidStateChanged = mgr.DisplayManager()->CameraManager()->ConnectInsideFluidStateChangedCallback(
      {this, &CProxyPlayerMP1GOC::InsideFluidStateChanged});
  mPhazonBeamStateChanged = game.GetPlayer()->PlayerGun()->ConnectPhazonBeamStateChangedCallback(
      {this, &CProxyPlayerMP1GOC::PhazonBeamStateChanged});
  mFrozenStateChanged =
      game.GetPlayer()->RS14_ConnectFrozenStateChangedCallback({this, &CProxyPlayerMP1GOC::FrozenStateChanged});
  mPlayerDeath = game.PlayerState()->ConnectDeathCallback({this, &CProxyPlayerMP1GOC::PlayerDeath});
  mPowerBombStatusChanged = game.GetPlayer()->PlayerGun()->RS14_ConnectPowerBombStatusChangedCallback(
      {this, &CProxyPlayerMP1GOC::PowerBombStatusChanged});
}

void CProxyPlayerMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mVisorTransitionStarted.reset();
  mScanStateChanged.reset();
  mEnteredMorphBallState.reset();
  mInsideFluidStateChanged.reset();
  mPhazonBeamStateChanged.reset();
  mFrozenStateChanged.reset();
  mPlayerDeath.reset();
  mPowerBombStatusChanged.reset();
}

void CProxyPlayerMP1GOC::OnAction_QueryVisor(CStateManager& mgr, const CScriptMsg& msg) {
  const int visor = GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor();
  const NScriptMsg::SOriginator originator = OriginatorOfObject(*PlayerEntity(mgr));
  const SConnectionRange connections = GetConnectionRange(skSE_VisorAnswer, skVisorCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (visor == int(static_cast< const SLdrPlayerVisorMP1EventCriteria& >(*it->mCriteria).mPlayerVisorMP1)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CProxyPlayerMP1GOC::OnAction_KillMorphBallWakeEffects(CStateManager& mgr, const CScriptMsg& msg) {
  GameLogicMP1(mgr).GetPlayer()->MorphBall()->KillParticleWakes();
}

void CProxyPlayerMP1GOC::OnAction_SetPhazonDamageHack(CStateManager& mgr, const CScriptMsg& msg,
                                                      const SLdrBoolActionPayload& payload) {
  GameLogicMP1(mgr).GetPlayer()->SetPhazonDamageHack(payload.x8_);
}

void CProxyPlayerMP1GOC::OnAction_SetTripleBombJumpHack(CStateManager& mgr, const CScriptMsg& msg,
                                                        const SLdrBoolActionPayload& payload) {
  GameLogicMP1(mgr).GetPlayer()->SetTripleBombJumpHack(payload.x8_);
}

void CProxyPlayerMP1GOC::OnAction_SetExitHalfPipeHack(CStateManager& mgr, const CScriptMsg& msg,
                                                      const SLdrBoolActionPayload& payload) {
  GameLogicMP1(mgr).GetPlayer()->SetExitHalfPipeHack(payload.x8_);
}

void CProxyPlayerMP1GOC::OnAction_SetMorphballTransitionStuckHack(CStateManager& mgr, const CScriptMsg& msg,
                                                                  const SLdrBoolActionPayload& payload) {
  GameLogicMP1(mgr).GetPlayer()->SetMorphballTransitionStuckHack(payload.x8_);
}

void CProxyPlayerMP1GOC::VisorTransitionStarted(CStateManager& mgr, const CPlayerStateMP1::EPlayerVisorMP1 to,
                                                const CPlayerStateMP1::EPlayerVisorMP1 from) {
  if (!IsReallyActive()) {
    return;
  }
  const NScriptMsg::SOriginator originator = OriginatorOfObject(*PlayerEntity(mgr));
  {
    const SConnectionRange connections = GetConnectionRange(skSE_VisorTurnedOn, skVisorCriteria);
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    for (; it != end; ++it) {
      if (int(static_cast< const SLdrPlayerVisorMP1EventCriteria& >(*it->mCriteria).mPlayerVisorMP1) == int(to)) {
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
      }
    }
  }
  const SConnectionRange connections = GetConnectionRange(skSE_VisorTurnedOff, skVisorCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (int(static_cast< const SLdrPlayerVisorMP1EventCriteria& >(*it->mCriteria).mPlayerVisorMP1) == int(from)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CProxyPlayerMP1GOC::ScanStateChanged(CStateManager& mgr, const CPlayerMP1::EPlayerScanState to,
                                          const CPlayerMP1::EPlayerScanState from) {
  if (!IsReallyActive()) {
    return;
  }
  const NScriptMsg::SOriginator originator = OriginatorOfObject(*PlayerEntity(mgr));
  int change = -1; // guess: 0 stopped, 1 finished, 2 started
  switch (int(to)) {
  case 0:
    change = int(from) == 1 ? 0 : -1;
    break;
  case 1:
    change = int(from) == 0 ? 2 : int(from) == 2 ? 1 : -1;
    break;
  case 2:
    change = int(from) == 0 ? 2 : -1;
    break;
  }
  const SConnectionRange connections = GetConnectionRange(skSE_ScanState, skScanStateCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (change == int(static_cast< const SLdrScanStateEventMP1EventCriteria& >(*it->mCriteria).mScanStateEventMP1)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CProxyPlayerMP1GOC::EnteredMorphBallState(CStateManager& mgr, const CPlayerMP1::EPlayerMorphBallStateMP1 state) {
  if (!IsReallyActive()) {
    return;
  }
  const NScriptMsg::SOriginator originator = OriginatorOfObject(*PlayerEntity(mgr));
  const SConnectionRange connections = GetConnectionRange(skSE_MorphBallState, skMorphBallCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (int(static_cast< const SLdrPlayerMorphBallStateMP1EventCriteria& >(*it->mCriteria).mPlayerMorphBallStateMP1) ==
        int(state)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CProxyPlayerMP1GOC::InsideFluidStateChanged(CStateManager& mgr, const bool inside) {
  if (IsReallyActive()) {
    QueueScriptMsgs(inside ? skSE_EnteredFluid : skSE_LeftFluid, mgr, OriginatorOfObject(*PlayerEntity(mgr)));
  }
}

void CProxyPlayerMP1GOC::PhazonBeamStateChanged(CStateManager& mgr, const bool on) {
  if (const CEntityGOC* const entity = PlayerEntity(mgr)) {
    QueueScriptMsgs(on ? skSE_PhazonBeamOn : skSE_PhazonBeamOff, mgr, OriginatorOfObject(*entity));
  }
}

void CProxyPlayerMP1GOC::FrozenStateChanged(CStateManager& mgr, const bool frozen) {
  if (!IsReallyActive()) {
    return;
  }
  if (const CEntityGOC* const entity = PlayerEntity(mgr)) {
    QueueScriptMsgs(frozen ? skSE_Frozen : skSE_Thawed, mgr, OriginatorOfObject(*entity));
  }
}

void CProxyPlayerMP1GOC::PlayerDeath(CStateManager& mgr) {
  if (!IsReallyActive()) {
    return;
  }
  if (const CEntityGOC* const entity = PlayerEntity(mgr)) {
    QueueScriptMsgs(skSE_Died, mgr, OriginatorOfObject(*entity));
  }
}

void CProxyPlayerMP1GOC::PowerBombStatusChanged(CStateManager& mgr, const TUniqueId& bomb) {
  const bool present = bomb != TUniqueId(~0u);
  const rstl::rc_ptr< const SLdrActionPayload > payload;
  const NScriptMsg::SOriginator originator(bomb);
  const SConnectionRange connections = GetConnectionRange(skSE_PowerBomb, skBoolCriteria);
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (static_cast< const SLdrBoolEventCriteria& >(*it->mCriteria).x8_ == present) {
      QueueScriptMessagesForConnection(mgr, *it, payload, originator);
    }
  }
}

void CProxyPlayerMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x9454ecdd:
    OnAction_QueryVisor(mgr, msg);
    break;
  case 0x47bfe3f7:
    OnAction_KillMorphBallWakeEffects(mgr, msg);
    break;
  case 0xc281b3f9:
    OnAction_SetPhazonDamageHack(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  case 0x0de2d8f8:
    OnAction_SetTripleBombJumpHack(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  case 0x723b26db:
    OnAction_SetExitHalfPipeHack(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  case 0xdc14e90c:
    OnAction_SetMorphballTransitionStuckHack(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  }
}

COMPONENT_CONSTRUCT(CProxyPlayerMP1GOC)
COMPONENT_SIZE(CProxyPlayerMP1GOC)
