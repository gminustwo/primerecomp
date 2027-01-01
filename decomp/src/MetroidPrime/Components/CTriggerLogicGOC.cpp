#include "MetroidPrime/Components/CTriggerLogicGOC.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CSpecialCaseTouchVisitor.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/IGameObjectComponentVisitorNc.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerLogic.hpp"

// The names are guesses.
static const EComponentInterfaceType skTouchable = EComponentInterfaceType(0x3f069be4);
static const NScriptMsg::EScriptEvent skFirstEntered = {0x557e5706};
static const NScriptMsg::EScriptEvent skFewer = {0xb6a538c2};
static const NScriptMsg::EScriptEvent skMore = {0xbb97238e};
static const NScriptMsg::EScriptEvent skEmptied = {0xbc35fb86};
static const NScriptMsg::EScriptEvent skCompleted = {0xe82f549f};
static const NScriptMsg::EScriptEvent skIsEmpty = {0x9fb646ad};
static const NScriptMsg::EScriptEvent skIsInhabited = {0x78d2067c};
static const NScriptMsg::EScriptEvent skIsComplete = {0xa7fd9fc8};
static const NScriptMsg::EScriptLink skTriggerLink = {0xffb78942};
static const NScriptMsg::EScriptLink skExpectedLink = {0xe8dbccc3};
static const NScriptMsg::EScriptLink skIgnoredLink = {0x15c8258f};
static const NScriptMsg::EScriptAction skDeactivate = {'ICTV'};

namespace {
// Whether the trigger takes one of the touchables. The name is a guess.
class CFindTouchableVisitor : public IGameObjectComponentVisitorNc {
public:
  explicit CFindTouchableVisitor(const CTouchableTriggerGOC& trigger) : mFound(false), mTrigger(trigger) {}
  void Visit(CStateManager& mgr, CGameObjectComponent& component) override {
    if (component.GetInterfaceType() == skTouchable &&
        mTrigger.CTouchableTriggerGOC::IsTouchable(mgr, static_cast< const ITouchableGOC& >(component))) {
      mFound = true;
    }
  }
  bool GetFound() const { return mFound; }

private:
  bool mFound;
  const CTouchableTriggerGOC& mTrigger;
};
} // namespace
COMPONENT_CASTS_SOURCE(CTriggerLogicGOC, 0xc49d730e)

COMPONENT_TYPE_SOURCE(CTriggerLogicGOC, 0xc49d730e)

COMPONENT_INTERFACE_SOURCE(CTriggerLogicGOC, 0xc49d730e)

void CTriggerLogicGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xf722ba4a:
    OnAction_QueryInhabitantState(mgr, msg);
    break;
  }
}

void CTriggerLogicGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->SpecialTouches().Connect(mAddPossibleInhabitantTouchesSlot);
  mAddPossibleInhabitantTouchesSlot.SetActive(false);
}

CTriggerLogicGOC::CTriggerLogicGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAddPossibleInhabitantTouchesSlot(*this, &CTriggerLogicGOC::AddPossibleInhabitantTouches)
, mLogic(IGameTriggerLogic::BuildFromScriptData(InterfaceOf< SLdrIGameTriggerLogic >(Properties< SLdrTriggerLogic >().x8_)))
, mTriggerId(kInvalidUniqueId)
, mInhabitantState(kIS_Empty)
, mNumSpecialInhabitants(0)
, mHasExpectedLinks(false)
, mHasSpecialCaseTouches(false)
, mHasIgnoredLinks(false) {}

CTriggerLogicGOC::~CTriggerLogicGOC() {}

void CTriggerLogicGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAddPossibleInhabitantTouchesSlot.Disconnect();
  mIsSpecialCaseTouchable.reset();
}

void CTriggerLogicGOC::OnAction_QueryInhabitantState(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  switch (mInhabitantState) {
  case kIS_Empty:
    QueueScriptMsgs(skIsEmpty, mgr, msg.GetOriginator());
    break;
  case kIS_Inhabited:
    QueueScriptMsgs(skIsInhabited, mgr, msg.GetOriginator());
    break;
  case kIS_Complete:
    QueueScriptMsgs(skIsComplete, mgr, msg.GetOriginator());
    break;
  }
}

void CTriggerLogicGOC::AddPossibleInhabitantTouches(CStateManager& mgr, CSpecialCaseTouchVisitor& visitor) {
  FindLinkedRepresentativeObjects(mgr, skExpectedLink, visitor.Candidates());
  visitor.DoTouchTests(mgr, mTriggerId);
}

void CTriggerLogicGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mTriggerId = FindLinkedObject(mgr.GetObjectManager(), skTriggerLink);
  CTouchableTriggerGOC* trigger = CTouchableTriggerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTriggerId));
  if (trigger == nullptr) {
    return;
  }
  mPassesTouchLogic = trigger->AddObjectFilter({this, &CTriggerLogicGOC::PassesTouchLogic});
  mInhabitantAdded = trigger->AddObjectAddedCallback({this, &CTriggerLogicGOC::InhabitantAdded});
  mInhabitantRemoved = trigger->AddObjectRemovedCallback({this, &CTriggerLogicGOC::InhabitantRemoved});
  if (mLogic.get() != nullptr) {
    mLogic->Initialize(mgr, *trigger);
  }
}

const NTouchableTriggerUtils::EInhabitantType
CTriggerLogicGOC::PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other, const CDataEnumValue& filter,
                                   NTouchableTriggerUtils::EInhabitantContext context) const {
  using namespace NTouchableTriggerUtils;
  const CEntityGOC& entity = *other.GetEntityGOC();
  if (mHasIgnoredLinks && NGOCUtils::is_linked_to_representative_entity(mgr, *this, skIgnoredLink, entity)) {
    return kIT_None;
  }
  if (Properties< SLdrTriggerLogic >().mTriggerMiscOptions.x2_ &&
      mgr.AreaManager()->GetCurrentAreaId() != EntityGOC()->GetAreaId()) {
    return kIT_None;
  }
  if (Properties< SLdrTriggerLogic >().x1c_ && !(filter.IsValid() && other.HasFilter(filter)) &&
      !NGOCUtils::is_linked_to_representative_entity(mgr, *this, skExpectedLink, entity)) {
    return kIT_None;
  }
  if (filter.IsValid()) {
    if (!other.HasFilter(filter)) {
      return kIT_None;
    }
    if (!Properties< SLdrTriggerLogic >().x1b_) {
      if (mgr.DisplayManager()->GetCameraManager()->GetGameCamera(mgr).IsWatchedObject(mgr, entity.GetUniqueId())) {
        return kIT_Watched;
      }
      return entity.GetUniqueId() == mgr.DisplayManager()->GetCameraManager()->GetCurrentCameraId() ? kIT_Camera
                                                                                                    : kIT_Object;
    }
  }
  if (mHasExpectedLinks && NGOCUtils::is_linked_to_representative_entity(mgr, *this, skExpectedLink, entity)) {
    return kIT_Object;
  }
  return mLogic.get() != nullptr ? mLogic->PassesTouchLogic(mgr, other, context) : kIT_Object;
}

void CTriggerLogicGOC::InhabitantAdded(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) {
  if (Properties< SLdrTriggerLogic >().mTriggerMiscOptions.x0_) {
    QueueScriptMsgToGameObject(skDeactivate, rstl::rc_ptr< const SLdrActionPayload >());
    trigger.IgnoreTouches();
  }
  UpdateInhabitantState(mgr, id, trigger);
}

void CTriggerLogicGOC::InhabitantRemoved(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) {
  if (Properties< SLdrTriggerLogic >().mTriggerMiscOptions.x1_) {
    QueueScriptMsgToGameObject(skDeactivate, rstl::rc_ptr< const SLdrActionPayload >());
    trigger.IgnoreTouches();
  }
  UpdateInhabitantState(mgr, id, trigger);
}

void CTriggerLogicGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateOptimizations(mgr);
}

inline void CTriggerLogicGOC::ConnectIsSpecialCaseTouchable(CStateManager& mgr) {
  CTouchableTriggerGOC* trigger = CTouchableTriggerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTriggerId));
  if (trigger != nullptr) {
    mIsSpecialCaseTouchable =
        trigger->AddIsSpecialCaseTouchableCallback({this, &CTriggerLogicGOC::IsSpecialCaseTouchable});
  }
}

void CTriggerLogicGOC::UpdateOptimizations(CStateManager& mgr) {
  mHasExpectedLinks = false;
  mHasSpecialCaseTouches = false;
  mAddPossibleInhabitantTouchesSlot.SetActive(false);
  mIsSpecialCaseTouchable.reset();
  const SScriptLinkList& links = GetInstanceData().mLinks;
  for (SScriptLinkList::const_iterator it = links.begin(); it != links.end(); ++it) {
    if (it->mLink != skExpectedLink) {
      continue;
    }
    mHasExpectedLinks = true;
    if (it->mTarget.mUniqueId == kInvalidUniqueId) {
      mHasSpecialCaseTouches = true;
      break;
    }
    CEntityGOC* entity = NGOCUtils::RepresentativeEntity(it->mTarget.mUniqueId, mgr);
    if (entity == nullptr) {
      continue;
    }
    const CTouchableTriggerGOC* trigger =
        CTouchableTriggerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTriggerId));
    if (trigger == nullptr) {
      continue;
    }
    CFindTouchableVisitor visitor(*trigger);
    entity->VisitComponentsByInterfaceType(mgr, skTouchable, visitor);
    if (!visitor.GetFound()) {
      mHasSpecialCaseTouches = true;
      break;
    }
  }
  if (IsReallyActive() && mHasSpecialCaseTouches) {
    mAddPossibleInhabitantTouchesSlot.SetActive(true);
    ConnectIsSpecialCaseTouchable(mgr);
  }
  mHasIgnoredLinks = false;
  for (SScriptLinkList::const_iterator it = links.begin(); it != links.end(); ++it) {
    if (it->mLink == skIgnoredLink) {
      mHasIgnoredLinks = true;
      break;
    }
  }
  if (mLogic.get() != nullptr) {
    mLogic->UpdateOptimizations(mgr);
  }
}

void CTriggerLogicGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool special = IsReallyActive() && mHasSpecialCaseTouches;
  mAddPossibleInhabitantTouchesSlot.SetActive(special);
  if (special) {
    ConnectIsSpecialCaseTouchable(mgr);
  } else {
    mIsSpecialCaseTouchable.reset();
  }
}

const bool CTriggerLogicGOC::IsSpecialCaseTouchable(const CStateManager& mgr, const ITouchableGOC& other) const {
  return mHasSpecialCaseTouches &&
         NGOCUtils::is_linked_to_representative_entity(mgr, *this, skExpectedLink, *other.GetEntityGOC());
}

void CTriggerLogicGOC::UpdateInhabitantState(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger) {
  const rstl::vector< CTouchableTriggerGOC::SInhabitant >& inhabitants = trigger.GetInhabitants();
  const bool inhabited = inhabitants.size() != 0;
  bool complete = inhabited;
  uint numSpecial = 0;
  if (inhabited) {
    if (mLogic.get() != nullptr) {
      uint count = 0;
      uint total = 0;
      if (mLogic->CheckSpecialInhabitants(mgr, inhabitants, count, total)) {
        numSpecial = count;
        complete = complete && count != 0 && count == total;
      }
    }
    if (mHasExpectedLinks) {
      rstl::vector< TUniqueId > expected;
      FindLinkedRepresentativeObjects_if(mgr, skExpectedLink, NGOCUtils::CIsActiveGOCPredicate(), expected);
      uint count = 0;
      for (rstl::vector< TUniqueId >::const_iterator it = expected.begin(); it != expected.end(); ++it) {
        for (rstl::vector< CTouchableTriggerGOC::SInhabitant >::const_iterator inhabitant = inhabitants.begin();
             inhabitant != inhabitants.end(); ++inhabitant) {
          if (inhabitant->mEntityId == *it) {
            ++count;
            break;
          }
        }
      }
      numSpecial += count;
      complete = complete && count != 0 && count == uint(expected.size());
    }
  }

  switch (mInhabitantState) {
  case kIS_Empty:
    if (inhabited) {
      QueueScriptMsgs(skFirstEntered, mgr, NScriptMsg::SOriginator(id));
      mInhabitantState = kIS_Inhabited;
      if (complete) {
        QueueScriptMsgs(skCompleted, mgr, NScriptMsg::SOriginator(id));
        mInhabitantState = kIS_Complete;
      }
    }
    break;
  case kIS_Inhabited:
    if (complete) {
      QueueScriptMsgs(skCompleted, mgr, NScriptMsg::SOriginator(GetUniqueId()));
      mInhabitantState = kIS_Complete;
    } else if (!inhabited) {
      QueueScriptMsgs(skEmptied, mgr, NScriptMsg::SOriginator(GetUniqueId()));
      mInhabitantState = kIS_Empty;
    } else if (numSpecial < mNumSpecialInhabitants) {
      QueueScriptMsgs(skFewer, mgr, NScriptMsg::SOriginator(id));
    } else if (numSpecial > mNumSpecialInhabitants) {
      QueueScriptMsgs(skMore, mgr, NScriptMsg::SOriginator(id));
    }
    break;
  case kIS_Complete:
    if (!complete) {
      if (inhabited) {
        QueueScriptMsgs(skFewer, mgr, NScriptMsg::SOriginator(id));
        mInhabitantState = kIS_Inhabited;
      } else {
        QueueScriptMsgs(skEmptied, mgr, NScriptMsg::SOriginator(id));
        mInhabitantState = kIS_Empty;
      }
    }
    break;
  }
  mNumSpecialInhabitants = numSpecial;
}

COMPONENT_CONSTRUCT(CTriggerLogicGOC)
COMPONENT_SIZE(CTriggerLogicGOC)
