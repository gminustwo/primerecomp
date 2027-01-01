#include "MetroidPrime/Components/CPickupManagerGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPickupManager.hpp"
#include "MetroidPrime/Typedefs/PickupSelector/IPickupSelector.hpp"

CPickupManagerGOC* CPickupManagerGOC::spActiveInstance;

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_DroppedOfKind = {0xd54ce27a};
static const NScriptMsg::EScriptEvent skSE_Dropped = {0xe3c6e64b};

COMPONENT_CASTS_SOURCE(CPickupManagerGOC, 0x57dc20f)

COMPONENT_TYPE_SOURCE(CPickupManagerGOC, 0x57dc20f)

COMPONENT_INTERFACE_SOURCE(CPickupManagerGOC, 0x57dc20f)

void CPickupManagerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
}

void CPickupManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xaa9f739b:
    OnAction_PickupDespawned(mgr, msg, PayloadOf< SLdrDataEnumValueActionPayload >(msg));
    break;
  }
}

CPickupManagerGOC::CPickupManagerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {
  rstl::auto_ptr< IPickupSelector > selector =
      IPickupSelector::BuildFromScriptData(InterfaceOf< SLdrIPickupSelector >(Properties< SLdrPickupManager >().x8_));
  if (selector.owns() && selector.get() != nullptr) {
    mSelector = rstl::ncrc_ptr< IPickupSelector >(selector.release());
  }
}

CPickupManagerGOC::~CPickupManagerGOC() {}

void CPickupManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  SetAsActiveSingletonInstance(IsReallyActive());
  if (mSelector.get() != nullptr) {
    mSelector->Initialize(mgr, *EntityGOC());
  }
}

void CPickupManagerGOC::SetAsActiveSingletonInstance(bool active) {
  if (active) {
    spActiveInstance = this;
  } else if (spActiveInstance == this) {
    spActiveInstance = nullptr;
  }
}

void CPickupManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  SetAsActiveSingletonInstance(IsReallyActive());
}

void CPickupManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  SetAsActiveSingletonInstance(false);
}

void CPickupManagerGOC::OnAction_PickupDespawned(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrDataEnumValueActionPayload& payload) {
  if (IsReallyActive() && payload.mValue.IsValid() && mSelector.get() != nullptr) {
    mSelector->OnPickupDespawned(mgr, *EntityGOC(), payload.mValue);
  }
}

void CPickupManagerGOC::DropPickup(CStateManager& mgr, const CTransform4f& xf, const CDataEnumValue& pickup,
                                   const CDataEnumValue& kind) {
  const NScriptMsg::SOriginator originator(GetUniqueId(), xf);
  CDataEnumValue selected = pickup;
  if (mSelector.get() != nullptr && Properties< SLdrPickupManager >().x18_.IsBitSet(pickup)) {
    selected = mSelector->SelectPickup(mgr, *EntityGOC());
  }
  if (!selected.IsValid()) {
    return;
  }
  if (kind.GetId() != CDataEnumValue::Invalid().GetId()) {
    const SConnectionRange connections = GetConnectionRange(skSE_DroppedOfKind, ETypedefInterfaceType(0x5b00054));
    SConnectionRange::const_iterator it = connections.begin();
    const SConnectionRange::const_iterator end = connections.end();
    bool found = false;
    for (; it != end; ++it) {
      const SLdrPickupEventCriteria& criteria = static_cast< const SLdrPickupEventCriteria& >(*it->mCriteria);
      if (criteria.x8_.GetId() == selected.GetId() && criteria.xc_.GetId() == kind.GetId()) {
        if (mSelector.get() != nullptr) {
          mSelector->OnPickupSpawned(mgr, *EntityGOC(), selected);
        }
        QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
        found = true;
      }
    }
    if (found) {
      return;
    }
  }
  const SConnectionRange connections = GetConnectionRange(skSE_Dropped, ETypedefInterfaceType(0xa62a133d));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_.GetId() == selected.GetId()) {
      if (mSelector.get() != nullptr) {
        mSelector->OnPickupSpawned(mgr, *EntityGOC(), selected);
      }
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

COMPONENT_CONSTRUCT(CPickupManagerGOC)
COMPONENT_SIZE(CPickupManagerGOC)
