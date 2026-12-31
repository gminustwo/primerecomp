#include "MetroidPrime/Components/CCinematicActorGOC.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCinematicActor.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayAnimByNamePayload.hpp"
#include "MetroidPrime/Typedefs/CinematicActorRepresentation/ICinematicActorRepresentation.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderAnimatedModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderAnimatedModelSelectOptions.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderCharacterModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

static const NScriptMsg::EScriptAction kPlayAnimByName = {0xe4bb2385};
static const NScriptMsg::EScriptAction kSetupCharacter = {0x29244b36};
// The names are guesses.
static NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
static NScriptMsg::EScriptAction skSA_ActivateComponent = {'ACMP'};
static NScriptMsg::EScriptAction skSA_DeactivateComponent = {'ICMP'};
static NScriptMsg::EScriptEvent skSE_Finished = {0xaadaae72};
static NScriptMsg::EScriptEvent skSE_Started = {0x51b6ccb3};
static NScriptMsg::EScriptLink skSL_Render = {0xae011d24};
static const EComponentInterfaceType skRenderInterface = EComponentInterfaceType(0xdf31ec16);

inline void CCinematicActorGOC::TellRenderer(NScriptMsg::EScriptAction action) {
  QueueScriptMsg(CScriptMsg::Create(action, GetUniqueId(), mRenderId, rstl::rc_ptr< const SLdrActionPayload >(),
                                    NScriptMsg::skNoEvent));
}

inline void CCinematicActorGOC::StartPlaying(CStateManager& mgr) {
  TellRenderer(skSA_ActivateComponent);
  QueueScriptMsgs(skSE_Started, mgr, NScriptMsg::SOriginator(mRepresentedId));
  mAfterThinkSlot.SetActive(true);
}

COMPONENT_CASTS_SOURCE(CCinematicActorGOC, 0xd298fc35)

COMPONENT_TYPE_SOURCE(CCinematicActorGOC, 0xd298fc35)

COMPONENT_INTERFACE_SOURCE(CCinematicActorGOC, 0xd298fc35)

void CCinematicActorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x12f19fe4:
    OnAction_SyncCharacter(mgr, msg);
    break;
  case 0x29244b36:
    OnAction_SetupCharacter(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x457ba97f:
    OnAction_SetMirrored(mgr, msg);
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
  case 0x6fefa53e:
    OnAction_Play(mgr, msg);
    break;
  case 0x76b22b4d:
    OnAction_SetNotMirrored(mgr, msg);
    break;
  case 0xe14f776b:
    OnAction_ResetToInitialTransform(mgr, msg);
    break;
  case 0xe4bb2385:
    OnAction_PlayAnimByName(mgr, msg, PayloadOf< SLdrPlayAnimByNamePayload >(msg));
    break;
  }
}

void CCinematicActorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCinematicActorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
}

void CCinematicActorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterThinkSlot.Disconnect();
}

NScriptMsg::EScriptAction CCinematicActorGOC::GetSetupCharacterAction() {
  return kSetupCharacter;
}

NScriptMsg::EScriptAction CCinematicActorGOC::GetPlayAnimByNameAction() {
  return kPlayAnimByName;
}

CCinematicActorGOC::CCinematicActorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAfterThinkSlot(*this, &CCinematicActorGOC::AfterThink)
, mRepresentation(ICinematicActorRepresentation::BuildFromScriptData(
      InterfaceOf< SLdrICinematicActorRepresentation >(Properties< SLdrCinematicActor >().x8_)))
, mMirrored(false)
, mRenderId(kInvalidUniqueId)
, mRepresentedId(kInvalidUniqueId) {}

CCinematicActorGOC::~CCinematicActorGOC() {}

void CCinematicActorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mRenderId = FindLinkedComponent(mgr.GetObjectManager(), skSL_Render, skRenderInterface);
  TellRenderer(skSA_DeactivateComponent);
}

void CCinematicActorGOC::OnAction_SyncCharacter(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mRepresentation.get() != nullptr) {
      mRepresentation->SyncWith(mgr, *this);
    }
    if (Properties< SLdrCinematicActor >().x18_) {
      QueueScriptMsgToGameObject(skSA_DeactivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
    }
  }
}

void CCinematicActorGOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRenderId));
  if (render == nullptr) {
    return;
  }
  if (CChar* const character = render->Character()) {
    const rstl::optional_object< int > anim = character->GetDefaultAnimId();
    if (anim.valid()) {
      CAnimPlaybackParms parms(*anim, true);
      parms.SetSnap(true);
      parms.Set19(true);
      parms.SetMirrored(mMirrored);
      character->PlayAnimation(parms);
    }
    render->SetupCharacterMaterialsUsingRayCast(mgr, 0.1f);
  }
  StartPlaying(mgr);
}

void CCinematicActorGOC::OnAction_PlayAnimByName(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrPlayAnimByNamePayload& payload) {
  if (!IsReallyActive()) {
    return;
  }
  CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRenderId));
  if (render == nullptr) {
    return;
  }
  if (CChar* const character = render->Character()) {
    const rstl::optional_object< int > anim =
        payload.x20_ ? character->GetInfo()->GetAnimIdByNamePrefix(payload.x8_)
                     : character->GetInfo()->GetAnimIdByNameHash(CStringHashedCase(payload.x8_).GetHash());
    if (anim.valid()) {
      CAnimPlaybackParms parms(*anim, false);
      parms.SetSnap(true);
      parms.SetMirrored(mMirrored);
      character->PlayAnimation(parms);
      if (mRepresentedId != kInvalidUniqueId) {
        render->SetupCharacterMaterialsUsingRayCast(mgr, 0.1f);
      }
      StartPlaying(mgr);
      return;
    }
  }
  if (Properties< SLdrCinematicActor >().x19_) {
    TellRenderer(skSA_DeactivateComponent);
  }
}

void CCinematicActorGOC::OnAction_SetMirrored(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMirrored = true;
  }
}

void CCinematicActorGOC::OnAction_SetNotMirrored(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMirrored = false;
  }
}

void CCinematicActorGOC::OnAction_SetupCharacter(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupCharacter(mgr);
  }
}

void CCinematicActorGOC::OnAction_ResetToInitialTransform(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    CEntityGOC& entity = *EntityGOC();
    entity.SetTransform(entity.GetAreaTransform());
    entity.SetScale(entity.GetAreaScale());
  }
}

void CCinematicActorGOC::AfterThink(CStateManager& mgr, float dt) {
  if (!IsReallyActive()) {
    return;
  }
  const CRenderGOC* const render = CRenderGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mRenderId));
  const CChar* const character = render != nullptr ? render->GetCharacter() : nullptr;
  if (character != nullptr && !character->IsAnimTimeRemaining(0.f)) {
    QueueScriptMsgs(skSE_Finished, mgr);
    mAfterThinkSlot.SetActive(false);
    if (Properties< SLdrCinematicActor >().x1a_) {
      TellRenderer(skSA_DeactivateComponent);
    }
  }
}

void CCinematicActorGOC::SetupCharacter(CStateManager& mgr) {
  mRepresentedId = kInvalidUniqueId;
  CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRenderId));
  if (render == nullptr) {
    return;
  }
  CChar* const character = render->Character();
  TUniqueId entityId = kInvalidUniqueId;
  if (mRepresentation.get() != nullptr) {
    if (const CGameObjectComponent* const represented = mRepresentation->GetRepresented(mgr, *this)) {
      mRepresentedId = represented->GetUniqueId();
      entityId = represented->GetEntityUniqueId();
    }
  }
  if (character != nullptr && entityId != kInvalidUniqueId) {
    if (const CChar* const other = NEntityUtils::GetCharacterFromEntityById(mgr, entityId)) {
      character->MatchStateBits(*other);
    }
  }
  IRenderMethod* const method = render->RenderMethod();
  if (method == nullptr) {
    return;
  }
  rstl::string model;
  if (const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(entityId))) {
    if (const IRenderMethod* const other = entity->GetFirstRenderMethod(mgr)) {
      if (const CRenderAnimatedModel* const animated = other->GetAsRenderAnimatedModel()) {
        model = rstl::string(animated->GetModelName());
      } else if (const CRenderCharacterModel* const characterModel = other->GetAsRenderCharacterModel()) {
        model = rstl::string(characterModel->GetModelName());
      }
    }
  }
  if (model.empty()) {
    return;
  }
  if (CRenderAnimatedModel* const animated = method->AsRenderAnimatedModel()) {
    animated->SelectModel(CRenderAnimatedModelSelectOptions(model));
  } else if (CRenderCharacterModel* const characterModel = method->AsRenderCharacterModel()) {
    characterModel->SelectModel(mgr, CRenderAnimatedModelSelectOptions(model).GetName());
  }
}

COMPONENT_CONSTRUCT(CCinematicActorGOC)
COMPONENT_SIZE(CCinematicActorGOC)
