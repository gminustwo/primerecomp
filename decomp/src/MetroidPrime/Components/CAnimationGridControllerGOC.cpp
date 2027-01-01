#include "MetroidPrime/Components/CAnimationGridControllerGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CAnimSecondaryPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IAnimationGridParamProviderGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimationGridController.hpp"
#include "MetroidPrime/Typedefs/AnimationGridDriver/CAnimGridDriverTrackObject.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_FirstUserEvent = {0x3cb0389};
static const NScriptMsg::EScriptAction skSA_SecondUserEvent = {0x5b6b9ca1};
static const NScriptMsg::EScriptEvent skSE_LogicStarted = {0x6a830fb4};
static const NScriptMsg::EScriptEvent skSE_LogicStopped = {0x6c89169b};
static const NScriptMsg::EScriptLink skSL_ParamProvider = {0x6ae0b1c3};
static const NScriptMsg::EScriptLink skSL_Character = {0xcc586598};
static const NScriptMsg::EScriptLink skSL_Targets[] = {{0xf330f83d}, {0x92e9b2d9}, {0x143d6776},
                                                       {0x1f620149}, {0xd90da741}, {0x33ce0714},
                                                       {0x214e3bfc}, {0xa0782fd5}, {0x300f4a20}};
static const EComponentInterfaceType skParamProviderInterface = EComponentInterfaceType(0x7dea34b8);

COMPONENT_CASTS_SOURCE(CAnimationGridControllerGOC, 0x2751ebf2)

COMPONENT_TYPE_SOURCE(CAnimationGridControllerGOC, 0x2751ebf2)

COMPONENT_INTERFACE_SOURCE(CAnimationGridControllerGOC, 0x2751ebf2)

void CAnimationGridControllerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x3cb0389:
    OnAction_BeginUpdating(mgr, msg);
    break;
  case 0x7f6df99:
    OnAction_TrackTarget8(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x42b36f73:
    OnAction_TrackTarget5(mgr, msg);
    break;
  case 0x438dd316:
    OnAction_TrackTarget9(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x55f3d618:
    OnAction_TrackTarget4(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x59e286df:
    OnAction_TrackTarget7(mgr, msg);
    break;
  case 0x5b6b9ca1:
    OnAction_StopUpdating(mgr, msg);
    break;
  case 0x6f5eba48:
    OnAction_ResetAnim(mgr, msg);
    break;
  case 0x986f98f9:
    OnAction_ClearTrackedTarget(mgr, msg);
    break;
  case 0x9ffdaee4:
    OnAction_TrackTarget3(mgr, msg);
    break;
  case 0xa569ef94:
    OnAction_TrackTarget1(mgr, msg);
    break;
  case 0xdfadb769:
    OnAction_TrackTarget2(mgr, msg);
    break;
  case 0xfc578400:
    OnAction_TrackTarget6(mgr, msg);
    break;
  }
}

void CAnimationGridControllerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CAnimationGridControllerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CAnimationGridControllerGOC::OnAction_BeginUpdating(CStateManager& mgr, const CScriptMsg& msg) {
  BeginUpdating(mgr);
}

void CAnimationGridControllerGOC::OnAction_StopUpdating(CStateManager& mgr, const CScriptMsg& msg) {
  StopUpdating(mgr);
}

void CAnimationGridControllerGOC::OnAction_ClearTrackedTarget(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TrackTarget(mgr, -1);
  }
}

void CAnimationGridControllerGOC::OnAction_TrackTarget1(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TrackTarget(mgr, 0);
  }
}

void CAnimationGridControllerGOC::OnAction_TrackTarget2(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TrackTarget(mgr, 1);
  }
}

void CAnimationGridControllerGOC::OnAction_TrackTarget3(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TrackTarget(mgr, 2);
  }
}

void CAnimationGridControllerGOC::OnAction_TrackTarget4(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TrackTarget(mgr, 3);
  }
}

void CAnimationGridControllerGOC::OnAction_TrackTarget5(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TrackTarget(mgr, 4);
  }
}

void CAnimationGridControllerGOC::OnAction_TrackTarget6(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TrackTarget(mgr, 5);
  }
}

void CAnimationGridControllerGOC::OnAction_TrackTarget7(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TrackTarget(mgr, 6);
  }
}

void CAnimationGridControllerGOC::OnAction_TrackTarget8(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TrackTarget(mgr, 7);
  }
}

void CAnimationGridControllerGOC::OnAction_TrackTarget9(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    TrackTarget(mgr, 8);
  }
}

void CAnimationGridControllerGOC::OnAction_ResetAnim(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mDriver.get() != nullptr) {
    mDriver->Reset(mgr);
  }
}

CAnimationGridControllerGOC::CAnimationGridControllerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAnimationGridControllerGOC::Think)
, mDriver(IAnimationGridDriver::BuildFromScriptData(
      InterfaceOf< SLdrIAnimationGridDriver >(Properties< SLdrAnimationGridController >().x30_)))
, mCharacterId(kInvalidUniqueId)
, mParamProviderId(kInvalidUniqueId)
, mAnim(-1)
, mTarget(0) {}

CAnimationGridControllerGOC::~CAnimationGridControllerGOC() {}

void CAnimationGridControllerGOC::Think(CStateManager& mgr, float dt) {
  CChar* const character = CharacterForComponent(mCharacterId, mgr);
  if (character == nullptr) {
    return;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  if (GetUniqueId() == mCharacterId) {
    CGameObjectComponent* const provider = objects.ComponentById(mParamProviderId);
    if (provider != nullptr && provider->GetInterfaceType() == skParamProviderInterface && mAnim != -1) {
      CVector2f parameters = CVector2f::skZeroVector;
      static_cast< IAnimationGridParamProviderGOC* >(provider)->UpdateAnimationGridParameters(mgr, dt, parameters);
      parameters.SetX(CMath::FastMin(CMath::FastMax(-1.f, parameters.GetX()), 1.f));
      parameters.SetY(CMath::FastMin(CMath::FastMax(-1.f, parameters.GetY()), 1.f));
      character->SetSecondaryGridParameters(mAnim, parameters);
    }
  } else if (mDriver.get() != nullptr) {
    TUniqueId target = kInvalidUniqueId;
    if (mTarget >= 0) {
      target = FindLinkedObject_if(objects, skSL_Targets[mTarget], NGOCUtils::CIsActiveGOCPredicate());
    }
    const CGameObjectComponent* const component = objects.GetComponentById(target);
    character->SetSecondaryGridParameters(
        mAnim, mDriver->Drive(mgr, dt, component != nullptr ? component->EntityGOC() : nullptr));
  }
}

void CAnimationGridControllerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive() && Properties< SLdrAnimationGridController >().x40_) {
    PlayAnimation(mgr);
  }
}

bool CAnimationGridControllerGOC::PlayAnimation(CStateManager& mgr) {
  UpdateLinkedCharacterIfNeeded(mgr);
  CChar* const character = CharacterForComponent(mCharacterId, mgr);
  if (character == nullptr || mAnim == -1) {
    return false;
  }
  return character->PlaySecondaryAnimation(CAnimSecondaryPlaybackParms(mAnim, true, false));
}

void CAnimationGridControllerGOC::OnAnimGridEvent(CStateManager& mgr, IAnimationGridDriver::ELogicEvent event) {
  switch (event) {
  case IAnimationGridDriver::kLE_Started:
    QueueScriptMsgs(skSE_LogicStarted, mgr);
    break;
  case IAnimationGridDriver::kLE_Stopped:
    QueueScriptMsgs(skSE_LogicStopped, mgr);
    break;
  }
}

void CAnimationGridControllerGOC::UpdateLinkedCharacterIfNeeded(CStateManager& mgr) {
  if (mAnim != -1) {
    return;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  mCharacterId = FindLinkedObject(objects, skSL_Character);
  if (kInvalidUniqueId == mCharacterId) {
    mParamProviderId = FindLinkedObject(objects, skSL_ParamProvider);
    mCharacterId = GetUniqueId();
  }
  CChar* const character = CharacterForComponent(mCharacterId, mgr);
  if (character == nullptr) {
    return;
  }
  character->ConnectEventSignal(&CAnimationGridControllerGOC::OnUserEvent, this);
  if (mDriver.get() != nullptr && mDriver->GetTypedefInterfaceType() == ETypedefInterfaceType(0xfe714ac1)) {
    CAnimGridDriverTrackObject& driver = *static_cast< CAnimGridDriverTrackObject* >(mDriver.get());
    const TFunctorR< void, CStateManager&, const IAnimationGridDriver::ELogicEvent > callback(
        this, &CAnimationGridControllerGOC::OnAnimGridEvent);
    const CGameObjectComponent* const component = objects.GetComponentById(mCharacterId);
    driver.Configure(mgr, component != nullptr ? component->GetEntityUniqueId() : kInvalidUniqueId, callback);
  }
  const rstl::optional_object< int > anim = character->GetInfo()->GetAnimIdByNameHash(
      CStringHashedCase(Properties< SLdrAnimationGridController >().x18_).GetHash());
  if (anim.valid()) {
    mAnim = *anim;
  }
}

CChar* CAnimationGridControllerGOC::CharacterForComponent(TUniqueId id, CStateManager& mgr) const {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  if (component != nullptr && component->EntityGOC() != nullptr) {
    if (IRenderMethod* const method = component->EntityGOC()->FirstRenderMethod(mgr)) {
      return method->Character();
    }
  }
  return nullptr;
}

void CAnimationGridControllerGOC::OnUserEvent(void* data, const CAnimUserNotify& notify) {
  CAnimationGridControllerGOC* const self = static_cast< CAnimationGridControllerGOC* >(data);
  if (self == nullptr || notify.GetShared() == nullptr || !self->IsReallyActive()) {
    return;
  }
  // The second kind swaps the two messages.
  if (notify.GetType() == 0x4e6d) {
    switch (notify.GetValue()) {
    case 0:
    case 1:
      self->QueueScriptMsgToSelf(skSA_FirstUserEvent, rstl::rc_ptr< const SLdrActionPayload >());
      break;
    case 2:
      self->QueueScriptMsgToSelf(skSA_SecondUserEvent, rstl::rc_ptr< const SLdrActionPayload >());
      break;
    }
  } else if (notify.GetType() == 0x4e6e) {
    switch (notify.GetValue()) {
    case 0:
    case 1:
      self->QueueScriptMsgToSelf(skSA_SecondUserEvent, rstl::rc_ptr< const SLdrActionPayload >());
      break;
    case 2:
      self->QueueScriptMsgToSelf(skSA_FirstUserEvent, rstl::rc_ptr< const SLdrActionPayload >());
      break;
    }
  }
}

void CAnimationGridControllerGOC::BeginUpdating(CStateManager& mgr) {
  if (IsReallyActive() && PlayAnimation(mgr)) {
    mThinkSlot.SetActive(true);
  }
}

void CAnimationGridControllerGOC::StopUpdating(CStateManager& mgr) {
  if (IsReallyActive()) {
    mThinkSlot.SetActive(false);
    if (CChar* const character = CharacterForComponent(mCharacterId, mgr)) {
      character->DelSecondaryAnimation(mAnim, false, true);
    }
  }
}

void CAnimationGridControllerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (active && Properties< SLdrAnimationGridController >().x40_ && !IsAnimationPlaying(mgr)) {
    PlayAnimation(mgr);
  }
  mThinkSlot.SetActive(active);
}

bool CAnimationGridControllerGOC::IsAnimationPlaying(CStateManager& mgr) const {
  if (const CChar* const character = CharacterForComponent(mCharacterId, mgr)) {
    return mAnim != -1 && character->IsSecondaryAnimationActive(mAnim);
  }
  return false;
}

void CAnimationGridControllerGOC::TrackTarget(CStateManager& mgr, int target) {
  if (target >= -1 && target < 9) {
    mTarget = target;
  }
}

COMPONENT_CONSTRUCT(CAnimationGridControllerGOC)
COMPONENT_SIZE(CAnimationGridControllerGOC)
