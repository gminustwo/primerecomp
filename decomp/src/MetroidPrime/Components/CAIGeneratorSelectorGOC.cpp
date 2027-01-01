#include "MetroidPrime/Components/CAIGeneratorSelectorGOC.hpp"

#include "Collision/CAndCollisionFilter.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Collision/COrientationCollisionFilter.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsPassAllFilter.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCounterGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIGeneratorSelector.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/Typedefs/DynamicPhysicsPrimitive/IDynamicPhysicsPrimitive.hpp"

static const NScriptMsg::EScriptLink skSL_Generates = {0x10934547};
static const NScriptMsg::EScriptLink skSL_Location = {0x89fa0001};
static const NScriptMsg::EScriptLink skSL_Counter = {0x6131ba2};
static const NScriptMsg::EScriptEvent skSE_Generated = {0xde696044};
static const NScriptMsg::EScriptEvent skSE_CreatureDead = {0x2f2220c1};
static const NScriptMsg::EScriptEvent skSE_LimitReached = {0x903af3ca};
static const NScriptMsg::EScriptEvent skSE_AllDead = {0x92ba4b41};
static const int skMostAlive = 100;

const NScriptMsg::EScriptAction CAIGeneratorSelectorGOC::skSA_OnCreatureDead = {0x36106c21};

COMPONENT_CASTS_SOURCE(CAIGeneratorSelectorGOC, 0x55960d16)

COMPONENT_TYPE_SOURCE(CAIGeneratorSelectorGOC, 0x55960d16)

COMPONENT_INTERFACE_SOURCE(CAIGeneratorSelectorGOC, 0x55960d16)

void CAIGeneratorSelectorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x36106c21:
    OnAction_OnCreatureDead(mgr, msg);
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
  case 0xa9a04667:
    OnAction_SetPresetCountToValue(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xb5961b35:
    OnAction_IncrementPresetCount(mgr, msg);
    break;
  case 0xf962518a:
    OnAction_DecrementPresetCount(mgr, msg);
    break;
  }
}

void CAIGeneratorSelectorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CAIGeneratorSelectorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mCollisionProxy != kInvalidPhysicsObjectId) {
    mgr.PhysicsWorld()->DeletePhysicsObject(mCollisionProxy);
  }
}

void CAIGeneratorSelectorGOC::OnAction_OnCreatureDead(CStateManager& mgr, const CScriptMsg& msg) {
  --mNumAlive;
  QueueScriptMsgs(skSE_CreatureDead, mgr);
  if (mLimited && mNumGenerated >= mLifetimeLimit && mNumAlive == 0) {
    QueueScriptMsgs(skSE_AllDead, mgr);
  }
}

void CAIGeneratorSelectorGOC::OnAction_IncrementPresetCount(CStateManager& mgr, const CScriptMsg& msg) {
  SetPresetCountValue(mPresetCount + 1);
}

void CAIGeneratorSelectorGOC::OnAction_DecrementPresetCount(CStateManager& mgr, const CScriptMsg& msg) {
  SetPresetCountValue(mPresetCount - 1);
}

void CAIGeneratorSelectorGOC::OnAction_SetPresetCountToValue(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrIntActionPayload& payload) {
  SetPresetCountValue(payload.x8_);
}

CAIGeneratorSelectorGOC::CAIGeneratorSelectorGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mCounter(kInvalidUniqueId)
, mCollisionProxy(kInvalidPhysicsObjectId)
, mNextLocation(mLocations.end())
, mNumAlive(0)
, mNumGenerated(0)
, mPresetCount(Properties< SLdrAIGeneratorSelector >().x48_)
, mRangeStart(0.f)
, mRangeEnd(0.f)
, mCounterValue(0)
, mLifetimeLimit(Properties< SLdrAIGeneratorSelector >().x44_)
, mHasRange(false)
, mLimited(Properties< SLdrAIGeneratorSelector >().x5c_) {}

CAIGeneratorSelectorGOC::~CAIGeneratorSelectorGOC() {}

void CAIGeneratorSelectorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  GatherIdsForGenerator(mgr);
  mNextLocation = mLocations.begin();
  CreateCollisionProxy(mgr);
}

void CAIGeneratorSelectorGOC::GatherIdsForGenerator(CStateManager& mgr) {
  int objects = 0;
  int locations = 0;
  const SScriptLinkList& links = GetLinks();
  for (SScriptLink link : links) {
    if (link.mLink == skSL_Generates) {
      ++objects;
    } else if (link.mLink == skSL_Location) {
      ++locations;
    }
  }
  mObjects.reserve(objects);
  mLocations.reserve(locations);
  for (SScriptLink link : links) {
    if (link.mLink == skSL_Generates) {
      mObjects.push_back(link.mTarget.mEditorId);
    } else if (link.mLink == skSL_Location) {
      mLocations.push_back(link.mTarget);
    }
  }
}

void CAIGeneratorSelectorGOC::CreateCollisionProxy(CStateManager& mgr) {
  const SLdrAIGeneratorSelector& properties = Properties< SLdrAIGeneratorSelector >();
  if (properties.x8_.get() == nullptr) {
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
    return;
  }
  const rstl::auto_ptr< IDynamicPhysicsPrimitive > primitive =
      IDynamicPhysicsPrimitive::BuildFromScriptData(InterfaceOf< SLdrIDynamicPhysicsPrimitive >(properties.x8_));
  if (primitive.get() != nullptr) {
    const rstl::rc_ptr< CCollidableObject > object = primitive->BuildCollidableObject(mgr, *this);
    const CCollisionMaterial material = NCollisionFilterUtils::build_collision_material(properties.mCollisionMaterial);
    const CVector3f momentOfInertia = CVector3f::skZeroVector;
    const CVector3f centerOfGravity = momentOfInertia;
    const CVector3f position = EntityGOC()->Placement().mTranslation;
    CPhysicsWorld& world = *mgr.PhysicsWorld();
    mCollisionProxy = world.CreatePhysicsObject(
        rstl::ncrc_ptr< CCollidableObject >(object), material, 1.f, centerOfGravity, momentOfInertia,
        CTransform4f::Translate(position), GetUniqueId(), EntityGOC()->GetAreaId(),
        rstl::rc_ptr< ICollisionFilter >(NEW CPassAllCollisionFilter()),
        rstl::rc_ptr< IPhysicsCollisionResultFilter >(NEW CPhysicsPassAllFilter()), NPhysicsTypes::EObjectType(2));
    if (CPhysicsObject* const proxy = world.PhysicsObjectById(mCollisionProxy)) {
      proxy->State().SetActive(false);
      const rstl::rc_ptr< ICollisionFilter > orientation(NEW COrientationCollisionFilter(2));
      mCollisionFilter.reset(NEW CAndCollisionFilter(orientation, proxy->GetState().GetCollisionFilter()));
    }
  }
}

void CAIGeneratorSelectorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  UpdateCounterId(mgr);
}

void CAIGeneratorSelectorGOC::UpdateCounterId(const CStateManager& mgr) {
  mCounter = kInvalidUniqueId;
  SConnectionTarget target(kInvalidEditorId, kInvalidUniqueId);
  for (SScriptLink link : GetLinks()) {
    if (link.mLink == skSL_Counter && link.mKeep && target.mEditorId == kInvalidEditorId) {
      target.mEditorId = link.mTarget.mEditorId;
      break;
    }
  }
  if (target.mEditorId == kInvalidEditorId) {
    return;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  CUniqueIdEnumerator ids = objects.GetUniqueIdListForConnection(target);
  if (ids.HasNext()) {
    if (const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(objects.GetComponentById(ids.GetNext()))) {
      mCounter = entity->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0xa7db53c1));
      mCounterValue = GetLinkedCounterValue(mgr);
    }
  }
}

int CAIGeneratorSelectorGOC::GetNumToGenerate(int most) const {
  int count = mPresetCount;
  int limit = mLifetimeLimit;
  if (mCounter != kInvalidUniqueId) {
    count = mCounterValue;
    limit = count;
  }
  if (mLimited) {
    return CMath::FastMin(most, CMath::FastMin(count - mNumAlive, limit - mNumGenerated));
  }
  return CMath::FastMin(most, count - mNumAlive);
}

void CAIGeneratorSelectorGOC::SetPresetCountValue(int value) {
  mPresetCount = CMath::Clamp(0, value, skMostAlive);
}

void CAIGeneratorSelectorGOC::EnableAndSetLifetimeLimit(int limit) {
  mLimited = true;
  mLifetimeLimit = limit;
}

void CAIGeneratorSelectorGOC::DisableLifetimeLimit() {
  mLimited = false;
}

void CAIGeneratorSelectorGOC::HandleCreatureSpawn(CStateManager& mgr) {
  ++mNumAlive;
  QueueScriptMsgs(skSE_Generated, mgr);
  ++mNumGenerated;
  if (mLimited && mNumGenerated >= mLifetimeLimit) {
    QueueScriptMsgs(skSE_LimitReached, mgr);
  }
}

CAIGeneratorSelectorGOC::TLocations CAIGeneratorSelectorGOC::NextLocationEnumerator(CStateManager& mgr) {
  return Properties< SLdrAIGeneratorSelector >().x5e_ ? NextRandomLocationEnumerator(mgr)
                                                      : NextInOrderLocationEnumerator(mgr);
}

CAIGeneratorSelectorGOC::TLocations CAIGeneratorSelectorGOC::NextRandomLocationEnumerator(CStateManager& mgr) {
  if (mLocations.size() > 0) {
    const int index = EntityGOC()->GetArea()->Random().RangeI(0, mLocations.size() - 1);
    const CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(mLocations[index]);
    if (ids.HasNext()) {
      return ids;
    }
  }
  return TLocations();
}

CAIGeneratorSelectorGOC::TLocations CAIGeneratorSelectorGOC::NextInOrderLocationEnumerator(CStateManager& mgr) {
  for (int left = mLocations.size(); left > 0; --left) {
    const SConnectionTarget& target = *mNextLocation;
    ++mNextLocation;
    if (mNextLocation == mLocations.end()) {
      mNextLocation = mLocations.begin();
    }
    const CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(target);
    if (ids.HasNext()) {
      return ids;
    }
  }
  return TLocations();
}

float CAIGeneratorSelectorGOC::SetNormalizedProbabilityRange(float start, float scale) {
  mRangeStart = start;
  float end = Properties< SLdrAIGeneratorSelector >().x50_ * scale + start;
  if (!(1.f - end >= 0.f)) {
    end = 1.f;
  }
  mRangeEnd = end;
  if (start >= 0.f && end > start) {
    mHasRange = true;
  }
  return end;
}

void CAIGeneratorSelectorGOC::Reset() {
  const SLdrAIGeneratorSelector& properties = Properties< SLdrAIGeneratorSelector >();
  mNextLocation = mLocations.begin();
  mNumAlive = 0;
  mNumGenerated = 0;
  mPresetCount = properties.x48_;
  mLifetimeLimit = properties.x44_;
  mLimited = properties.x5c_;
}

void CAIGeneratorSelectorGOC::PreGenerate(const CStateManager& mgr) {
  mCounterValue = GetLinkedCounterValue(mgr);
}

int CAIGeneratorSelectorGOC::GetLinkedCounterValue(const CStateManager& mgr) const {
  if (mCounter != kInvalidUniqueId) {
    if (const CCounterGOC* const counter =
            CCounterGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCounter))) {
      return counter->GetValue();
    }
  }
  return 0;
}

COMPONENT_CONSTRUCT(CAIGeneratorSelectorGOC)
COMPONENT_SIZE(CAIGeneratorSelectorGOC)
