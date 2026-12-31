#include "MetroidPrime/Components/CCameraShakerGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraShaker.hpp"

static const NScriptMsg::EScriptAction kOn = {0x377b3a1c};
static const NScriptMsg::EScriptLink kRumble = {0xd4b08948};    // these two names are guesses
static const NScriptMsg::EScriptLink kCharacter = {0xe24f5299};

COMPONENT_CASTS_SOURCE(CCameraShakerGOC, 0x343a47f7)

COMPONENT_TYPE_SOURCE(CCameraShakerGOC, 0x343a47f7)

COMPONENT_INTERFACE_SOURCE(CCameraShakerGOC, 0x343a47f7)

void CCameraShakerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x165304a2:
    OnAction_On_18(mgr, msg);
    break;
  case 0x16ba2409:
    OnAction_On_17(mgr, msg);
    break;
  case 0x17f78151: // or On_00: they do the same
  case 0x377b3a1c: // or On_00: they do the same
    OnAction_On(mgr, msg);
    break;
  case 0x1bd9ed39:
    OnAction_On_10(mgr, msg);
    break;
  case 0x1bdd1caa:
    OnAction_On_09(mgr, msg);
    break;
  case 0x1c34854b:
    OnAction_On_13(mgr, msg);
    break;
  case 0x22328f88:
    OnAction_On_14(mgr, msg);
    break;
  case 0x3bfa138b:
    OnAction_On_07(mgr, msg);
    break;
  case 0x3e284cb0:
    OnAction_On_16(mgr, msg);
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
  case 0x51d11338:
    OnAction_On_02(mgr, msg);
    break;
  case 0x52e76d56:
    OnAction_DisableCameraShakes(mgr, msg);
    break;
  case 'SS51':
    OnAction_On_06(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x70098afa:
    OnAction_EnableCameraShakes(mgr, msg);
    break;
  case 0x8c468365:
    OnAction_On_08(mgr, msg);
    break;
  case 0x9556c9a0:
    OnAction_On_12(mgr, msg);
    break;
  case 0xa0eb4a08:
    OnAction_On_04(mgr, msg);
    break;
  case 0xa1fbd968:
    OnAction_On_03(mgr, msg);
    break;
  case 0xa4da3927:
    OnAction_On_15(mgr, msg);
    break;
  case 0xa76e52d2:
    OnAction_On_11(mgr, msg);
    break;
  case 0xb4356787:
    OnAction_Off(mgr, msg);
    break;
  case 0xc3a4ca94:
    OnAction_On_01(mgr, msg);
    break;
  case 0xdf41f202:
    OnAction_On_05(mgr, msg);
    break;
  case 0xf8f2e8ac:
    OnAction_On_19(mgr, msg);
    break;
  }
}

void CCameraShakerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mTracker.StopCameraShake(mgr, *EntityGOC());
}

void CCameraShakerGOC::OnAction_On(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 0); }

void CCameraShakerGOC::OnAction_Off(CStateManager& mgr, const CScriptMsg& msg) { StopCameraShake(mgr); }

void CCameraShakerGOC::OnAction_DisableCameraShakes(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.DisplayManager()->CameraManager()->EnableCameraShakes(false);
  }
}

void CCameraShakerGOC::OnAction_EnableCameraShakes(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mgr.DisplayManager()->CameraManager()->EnableCameraShakes(true);
  }
}

void CCameraShakerGOC::OnAction_On_00(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 0); }

void CCameraShakerGOC::OnAction_On_01(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 1); }

void CCameraShakerGOC::OnAction_On_02(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 2); }

void CCameraShakerGOC::OnAction_On_03(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 3); }

void CCameraShakerGOC::OnAction_On_04(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 4); }

void CCameraShakerGOC::OnAction_On_05(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 5); }

void CCameraShakerGOC::OnAction_On_06(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 6); }

void CCameraShakerGOC::OnAction_On_07(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 7); }

void CCameraShakerGOC::OnAction_On_08(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 8); }

void CCameraShakerGOC::OnAction_On_09(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 9); }

void CCameraShakerGOC::OnAction_On_10(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 10); }

void CCameraShakerGOC::OnAction_On_11(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 11); }

void CCameraShakerGOC::OnAction_On_12(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 12); }

void CCameraShakerGOC::OnAction_On_13(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 13); }

void CCameraShakerGOC::OnAction_On_14(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 14); }

void CCameraShakerGOC::OnAction_On_15(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 15); }

void CCameraShakerGOC::OnAction_On_16(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 16); }

void CCameraShakerGOC::OnAction_On_17(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 17); }

void CCameraShakerGOC::OnAction_On_18(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 18); }

void CCameraShakerGOC::OnAction_On_19(CStateManager& mgr, const CScriptMsg& msg) { HandleActionOn(mgr, msg, 19); }

NScriptMsg::EScriptAction CCameraShakerGOC::GetOnAction() { return kOn; }

CCameraShakerGOC::CCameraShakerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CCameraShakerGOC::~CCameraShakerGOC() {}

void CCameraShakerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  SetupShakerData(mgr);
}

void CCameraShakerGOC::SetupShakerData(const CStateManager& mgr) {
  mShakers.clear();
  mShakers.reserve(Properties< SLdrCameraShaker >().x8_.size());
  const CEntityGOC& entity = *EntityGOC();
  const TUniqueId rumble = FindLinkedObject(mgr.GetObjectManager(), kRumble);
  for (int i = 0; i < Properties< SLdrCameraShaker >().x8_.size(); ++i) {
    mShakers.push_back(CCameraShakerData(Properties< SLdrCameraShaker >().x8_[i], SLdrCameraShakerEnvelope(),
                                         entity.GetAreaAssetId(), GetUniqueId(), rumble,
                                         entity.Placement().mTranslation));
  }
}

void CCameraShakerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  rstl::vector< TUniqueId > characters;
  FindLinkedObjects(mgr.GetObjectManager(), kCharacter, characters);
  mListeners.reserve(characters.size());
  for (const TUniqueId id : characters) {
    mListeners.push_back(SListener(*this, id));
    if (CChar* const character = NEntityUtils::CharacterFromEntityById(mgr, id)) {
      character->ConnectEventSignal(&CCameraShakerGOC::OnUserEvent, &mListeners.back());
    }
  }
}

void CCameraShakerGOC::OnUserEvent(void* listener, const CAnimUserNotify& notify) {
  const SListener& to = *static_cast< const SListener* >(listener);
  CCameraShakerGOC& self = *to.mShaker;
  for (CCameraShakerData& data : self.mShakers) {
    if (data.Is(CCameraShakerData::kF_OnUserEvent) && data.GetUserEvent() == notify.GetType()) {
      CStateManager& mgr = *notify.GetStateManager();
      if (notify.GetValue() == 2) {
        self.StopCameraShake(mgr);
      } else {
        self.StartCameraShake(mgr, data, NCameraShakerUtils::GetOriginatorFromAnimEventSource(mgr, to.mCharacterId));
      }
      break;
    }
  }
}

void CCameraShakerGOC::StopCameraShake(CStateManager& mgr) {
  if (IsReallyActive()) {
    mTracker.StopCameraShake(mgr, *EntityGOC());
  }
}

void CCameraShakerGOC::StartCameraShake(CStateManager& mgr, CCameraShakerData& data,
                                        const NScriptMsg::SOriginator& originator) {
  if (IsReallyActive()) {
    mTracker.StartCameraShake(mgr, *EntityGOC(), data, originator);
  }
}

void CCameraShakerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    mTracker.StopCameraShake(mgr, *EntityGOC());
  }
}

void CCameraShakerGOC::HandleActionOn(CStateManager& mgr, const CScriptMsg& msg, int index) {
  if (index >= 0 && index < mShakers.size()) {
    mTracker.StartCameraShake(mgr, *EntityGOC(), mShakers[index], msg.GetOriginator());
  }
}

COMPONENT_CONSTRUCT(CCameraShakerGOC)
COMPONENT_SIZE(CCameraShakerGOC)
