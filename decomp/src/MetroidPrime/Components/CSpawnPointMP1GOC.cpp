#include "MetroidPrime/Components/CSpawnPointMP1GOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrSpawnPointMP1.hpp"
#include "MetroidPrime/ScriptObjectTypesMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/reserved_vector.hpp"

COMPONENT_CASTS_SOURCE(CSpawnPointMP1GOC, 0x79f02e11)

CSpawnPointMP1GOC::CSpawnPointMP1GOC(SGOComponentInfo& info)
: IMP1EntityBaseGOC(info) {}

CSpawnPointMP1GOC::~CSpawnPointMP1GOC() {}

COMPONENT_TYPE_SOURCE(CSpawnPointMP1GOC, 0x79f02e11)

void CSpawnPointMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x59c3c6:
    OnAction_Deactivate_Legacy(mgr, msg);
    break;
  case 0xcb16850:
    OnAction_SetToZero(mgr, msg);
    break;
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
  case 0x78a8205f:
    OnAction_Reset(mgr, msg);
    break;
  case 0x7f2f1b8a:
    OnAction_ToggleActive(mgr, msg);
    break;
  case 0x8e935fd2:
    OnAction_Activate_Legacy(mgr, msg);
    break;
  }
}

void CSpawnPointMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  IMP1EntityBaseGOC::OnActivationStateChange(mgr, msg);
}

NScriptMsg::EScriptAction CSpawnPointMP1GOC::TranslateScriptMessageToAction(EScriptObjectMessage msg, bool b) const {
  switch (msg) {
  case kSM_Activate:
    return NScriptMsg::EScriptAction{0x8e935fd2};
  case kSM_Deactivate:
    return NScriptMsg::EScriptAction{0x59c3c6};
  case kSM_Reset:
    return NScriptMsg::EScriptAction{0x78a8205f};
  case kSM_SetToZero:
    return NScriptMsg::EScriptAction{0xcb16850};
  case kSM_ToggleActive:
    return NScriptMsg::EScriptAction{0x7f2f1b8a};
  default:
    return IMP1EntityBaseGOC::TranslateScriptMessageToAction(msg, b);
  }
}

EScriptObjectMessage CSpawnPointMP1GOC::TranslateScriptActionToMessage(NScriptMsg::EScriptAction action, bool b) const {
  switch (action.mValue) {
  case 0x59c3c6:
    return kSM_Deactivate;
  case 0xcb16850:
    return kSM_SetToZero;
  case 0x78a8205f:
    return kSM_Reset;
  case 0x7f2f1b8a:
    return kSM_ToggleActive;
  case 0x8e935fd2:
    return kSM_Activate;
  default:
    return IMP1EntityBaseGOC::TranslateScriptActionToMessage(action, b);
  }
}

NScriptMsg::EScriptEvent CSpawnPointMP1GOC::TranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
    return NScriptMsg::EScriptEvent{0x843db36d};
  case kSS_Inactive:
    return NScriptMsg::EScriptEvent{0xfb8b58cd};
  case kSS_Zero:
    return NScriptMsg::EScriptEvent{0xb1eea030};
  default:
    return IMP1EntityBaseGOC::TranslateScriptStateToEvent(state);
  }
}

EScriptObjectState CSpawnPointMP1GOC::TranslateScriptEventToState(NScriptMsg::EScriptEvent event) const {
  switch (event.mValue) {
  case 0x843db36d:
    return kSS_Active;
  case 0xb1eea030:
    return kSS_Zero;
  case 0xfb8b58cd:
    return kSS_Inactive;
  default:
    return IMP1EntityBaseGOC::TranslateScriptEventToState(event);
  }
}

bool CSpawnPointMP1GOC::CanTranslateScriptStateToEvent(EScriptObjectState state) const {
  switch (state) {
  case kSS_Active:
  case kSS_Inactive:
  case kSS_Zero:
    return true;
  default:
    return false;
  }
}

void CSpawnPointMP1GOC::OnAction_ToggleActive(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpawnPointMP1GOC::OnAction_Activate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpawnPointMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
  SetEntityMP1(nullptr);
}

void CSpawnPointMP1GOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpawnPointMP1GOC::OnAction_SetToZero(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void CSpawnPointMP1GOC::OnAction_Deactivate_Legacy(CStateManager& mgr, const CScriptMsg& msg) {
  TranslateAndAcceptScriptMessage(msg, mgr);
}

void* CSpawnPointMP1GOC::TypesMatch(int type) const {
  if (type == kTI_CSpawnPointMP1GOC) {
    return const_cast< CSpawnPointMP1GOC* >(this);
  }
  return IMP1EntityBaseGOC::TypesMatch(type);
}

void CSpawnPointMP1GOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const SLdrSpawnPointMP1& properties = Properties< SLdrSpawnPointMP1 >();
  rstl::reserved_vector< int, 41 > items(41, 0);
  items[0] = properties.mPowerBeam;
  items[1] = properties.mIceBeam;
  items[2] = properties.mWaveBeam;
  items[3] = properties.mPlasmaBeam;
  items[4] = properties.mMissiles;
  items[5] = properties.mScanVisor;
  items[6] = properties.mMorphBallBombs;
  items[7] = properties.mPowerBombs;
  items[8] = properties.mFlamethrower;
  items[9] = properties.mThermalVisor;
  items[10] = properties.mChargeBeam;
  items[11] = properties.mSuperMissile;
  items[12] = properties.mGrappleBeam;
  items[13] = properties.mXRayVisor;
  items[14] = properties.mIceSpreader;
  items[15] = properties.mSpaceJumpBoots;
  items[16] = properties.mMorphBall;
  items[17] = properties.mCombatVisor;
  items[18] = properties.mBoostBall;
  items[19] = properties.mSpiderBall;
  items[20] = properties.mPowerSuit;
  items[21] = properties.mGravitySuit;
  items[22] = properties.mVariaSuit;
  items[23] = properties.mPhazonSuit;
  items[24] = properties.mEnergyTanks;
  items[25] = properties.mUnknownItem1;
  items[26] = properties.mHealthRefill;
  items[27] = properties.mUnknownItem2;
  items[28] = properties.mWavebuster;
  mEntity.emplace(CEntityInfoMP1(this, kST_SpawnPoint), items, properties.mDefaultSpawn, properties.mMorphed,
                  properties.x7e_);
}

CScriptSpawnPointMP1* CSpawnPointMP1GOC::SpawnPointMP1() {
  return mEntity.valid() ? &*mEntity : nullptr;
}

const CScriptSpawnPointMP1* CSpawnPointMP1GOC::GetSpawnPointMP1() const {
  return mEntity.valid() ? &*mEntity : nullptr;
}

COMPONENT_CONSTRUCT(CSpawnPointMP1GOC)
COMPONENT_SIZE(CSpawnPointMP1GOC)
