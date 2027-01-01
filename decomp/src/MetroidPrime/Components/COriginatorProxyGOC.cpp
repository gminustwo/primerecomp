#include "MetroidPrime/Components/COriginatorProxyGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_ActivateComponent = {'ACMP'};
static const NScriptMsg::EScriptAction skSA_DeactivateComponent = {'ICMP'};
static const NScriptMsg::EScriptEvent skSE_RepresentedEntityGone = {0x495911eb};
static const EComponentInterfaceType skPhysicsInterface = EComponentInterfaceType(0xfbbdacd);

COMPONENT_CASTS_SOURCE(COriginatorProxyGOC, 0x9e219714)

COriginatorProxyGOC::COriginatorProxyGOC(SGOComponentInfo& info)
: IProxyGOC(info)
, mThinkSlot(*this, &COriginatorProxyGOC::Think)
, mCreatorId(kInvalidUniqueId)
, mRepresentedId(kInvalidUniqueId) {}

COriginatorProxyGOC::~COriginatorProxyGOC() {}

COMPONENT_TYPE_SOURCE(COriginatorProxyGOC, 0x9e219714)

void COriginatorProxyGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(NeedsThink());
}

void COriginatorProxyGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(NeedsThink());
}

void COriginatorProxyGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void COriginatorProxyGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  const CGameObjectComponent* creator = mgr.GetObjectManager().GetComponentById(info.x4_);
  mCreatorId = mRepresentedId = creator != nullptr ? creator->GetEntityUniqueId() : kInvalidUniqueId;
}

void COriginatorProxyGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7b87c794:
    OnAction_SetRepresentedEntityUsingOriginator(mgr, msg);
    break;
  case 0xca47a72a:
    OnAction_SetCollisionEnabled(mgr, msg, *reinterpret_cast< const SLdrBoolActionPayload* >(msg.GetPayload().get()));
    break;
  }
}

inline CEntityGOC* COriginatorProxyGOC::FindRepresented(const CStateManager& mgr) const {
  if (IsReallyActive()) {
    if (const CGameObjectComponent* represented = mgr.GetObjectManager().GetComponentById(mRepresentedId)) {
      return represented->EntityGOC();
    }
  }
  return nullptr;
}

const CEntityGOC* COriginatorProxyGOC::GetRepresentativeEntity(const CStateManager& mgr) const {
  return FindRepresented(mgr);
}

CEntityGOC* COriginatorProxyGOC::RepresentativeEntity(CStateManager& mgr) {
  return FindRepresented(mgr);
}

void COriginatorProxyGOC::Think(CStateManager& mgr, float dt) {
  if (IsReallyActive() && mRepresentedId != kInvalidUniqueId) {
    const CGameObjectComponent* represented = mgr.GetObjectManager().GetComponentById(mRepresentedId);
    if (represented == nullptr || represented->EntityGOC() == nullptr) {
      QueueScriptMsgs(skSE_RepresentedEntityGone, mgr);
      mRepresentedId = kInvalidUniqueId;
    }
  }
  const CGameObjectComponent* creator = mgr.GetObjectManager().GetComponentById(mCreatorId);
  if ((creator == nullptr || creator->EntityGOC() == nullptr) && EntityGOC()->IsGenerated()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    mThinkSlot.SetActive(false);
  }
}

void COriginatorProxyGOC::OnAction_SetRepresentedEntityUsingOriginator(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    const CGameObjectComponent* originator = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
    const TUniqueId id = originator != nullptr ? originator->GetEntityUniqueId() : kInvalidUniqueId;
    if (mRepresentedId != id) {
      mRepresentedId = id;
    }
  }
}

void COriginatorProxyGOC::OnAction_SetCollisionEnabled(CStateManager& mgr, const CScriptMsg& msg,
                                                       const SLdrBoolActionPayload& payload) {
  if (const CEntityGOC* entity = FindRepresented(mgr)) {
    const TUniqueId physics = entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skPhysicsInterface);
    if (physics != kInvalidUniqueId) {
      if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(physics)) {
        component->QueueScriptMsgToSelf(payload.x8_ ? skSA_ActivateComponent : skSA_DeactivateComponent,
                                        rstl::rc_ptr< const SLdrActionPayload >());
      }
    }
  }
}

COMPONENT_CONSTRUCT(COriginatorProxyGOC)
COMPONENT_SIZE(COriginatorProxyGOC)
