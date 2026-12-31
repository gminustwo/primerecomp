#include "MetroidPrime/Components/CPlayerActorGOC.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerActor.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_ActivateComponent = {'ACMP'};
static const NScriptMsg::EScriptAction skSA_DeactivateComponent = {'ICMP'};
static const NScriptMsg::EScriptAction skSA_DeactivateGameObject = {'ICTV'};
static const NScriptMsg::EScriptEvent skSE_Started = {0xa85009d5};
static const NScriptMsg::EScriptEvent skSE_Finished = {0x00179bfc};
static const NScriptMsg::EScriptLink skSL_Render = {0xcefa00be};
static const EComponentInterfaceType skRenderInterface = EComponentInterfaceType(0xdf31ec16);

static inline TUniqueId RenderOf(const CGameObjectComponent& component, const CStateManager& mgr) {
  return component.FindLinkedComponent(mgr.GetObjectManager(), skSL_Render, skRenderInterface);
}

static void Hide(CStateManager& mgr, CGameObjectComponent& component) {
  CGameArea* const area = component.EntityGOC()->GetArea();
  area->QueueScriptMsg(CScriptMsg::Create(skSA_DeactivateComponent, component.GetUniqueId(), RenderOf(component, mgr),
                                          rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
}

COMPONENT_CASTS_SOURCE(CPlayerActorGOC, 0x7e6063c8)

CPlayerActorGOC::~CPlayerActorGOC() {}

COMPONENT_TYPE_SOURCE(CPlayerActorGOC, 0x7e6063c8)

COMPONENT_INTERFACE_SOURCE(CPlayerActorGOC, 0x7e6063c8)

void CPlayerActorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x5f3bceb4:
    OnAction_SyncPlayer(mgr, msg);
    break;
  case 0x5ff2b138:
    OnAction_Play(mgr, msg);
    break;
  case 0x99de8ea0:
    OnAction_SetMirrored(mgr, msg);
    break;
  case 0xd14239e8:
    OnAction_SetNotMirrored(mgr, msg);
    break;
  case 0xd577429b: // or SetupUsingOriginator: they do the same
  case 0xdcbeb4b7: // or SetupUsingOriginator: they do the same
    OnAction_SetupRepresentPlayer(mgr, msg);
    break;
  }
}

void CPlayerActorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CPlayerActorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
}

void CPlayerActorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterThinkSlot.Disconnect();
}

CPlayerActorGOC::CPlayerActorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAfterThinkSlot(*this, &CPlayerActorGOC::AfterThink)
, mReady(0)
, mPlaying(0)
, mMirrored(false) {}

void CPlayerActorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  Hide(mgr, *this);
}

void CPlayerActorGOC::OnAction_SyncPlayer(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && Properties< SLdrPlayerActor >().x8_) {
    QueueScriptMsgToGameObject(skSA_DeactivateGameObject, rstl::rc_ptr< const SLdrActionPayload >());
  }
}

void CPlayerActorGOC::OnAction_SetMirrored(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMirrored = true;
  }
}

void CPlayerActorGOC::OnAction_SetNotMirrored(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMirrored = false;
  }
}

void CPlayerActorGOC::OnAction_SetupRepresentPlayer(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupPlayer(mgr);
  }
}

void CPlayerActorGOC::OnAction_SetupUsingOriginator(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetupPlayer(mgr);
  }
}

void CPlayerActorGOC::OnAction_Play(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  if (mReady & kF_Set) {
    CGameArea* const area = EntityGOC()->GetArea();
    const TUniqueId id = RenderOf(*this, mgr);
    if (CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      const CEntityGOC* const player = mgr.GameData()->GetPlayer();
      if (CChar* const character = render->Character()) {
        const rstl::optional_object< int > anim = character->GetDefaultAnimId();
        if (anim.valid()) {
          CAnimPlaybackParms parms(*anim, true);
          parms.SetSnap(true);
          parms.SetMirrored(mMirrored);
          parms.Set19(true);
          character->PlayAnimation(parms);
        }
        render->SetupCharacterMaterialsUsingRayCast(mgr, 0.1f);
      }
      area->QueueScriptMsg(CScriptMsg::Create(skSA_ActivateComponent, GetUniqueId(), id,
                                              rstl::rc_ptr< const SLdrActionPayload >(), NScriptMsg::skNoEvent));
      if (player != nullptr) {
        QueueScriptMsgs(skSE_Started, mgr, NScriptMsg::SOriginator(player->GetUniqueId()));
      }
    }
  }
  mPlaying = mReady;
  if (mPlaying) {
    mAfterThinkSlot.SetActive(true);
  }
}

void CPlayerActorGOC::AfterThink(CStateManager& mgr, float dt) {
  if (!IsReallyActive() || !(mPlaying & kF_Set)) {
    return;
  }
  const CRenderGOC* const render =
      CRenderGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(RenderOf(*this, mgr)));
  if (render == nullptr) {
    return;
  }
  const CChar* const character = render->GetCharacter();
  if (character == nullptr || character->IsAnimTimeRemaining(0.f)) {
    return;
  }
  QueueScriptMsgs(skSE_Finished, mgr);
  mPlaying &= ~kF_Set;
  if (!mPlaying) {
    mAfterThinkSlot.SetActive(false);
  }
}

void CPlayerActorGOC::SetupPlayer(CStateManager& mgr) {
  mReady = 0;
  Hide(mgr, *this);
  mReady |= kF_Set;
  if (CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(RenderOf(*this, mgr)))) {
    const CEntityGOC* const player = mgr.GameData()->GetPlayer();
    CChar* const character = render->Character();
    if (player != nullptr && character != nullptr) {
      MatchPlayerState(mgr, *player, *render, *character);
    }
  }
}

void CPlayerActorGOC::MatchPlayerState(CStateManager& mgr, const CEntityGOC& player, CRenderGOC& render,
                                       CChar& character) {
  if (const CChar* const other = NEntityUtils::GetCharacterFromEntityById(mgr, player.GetUniqueId())) {
    character.MatchStateBits(*other);
  }
}

COMPONENT_CONSTRUCT(CPlayerActorGOC)
COMPONENT_SIZE(CPlayerActorGOC)
