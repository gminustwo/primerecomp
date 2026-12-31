#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTouchableTrigger.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/COBBoxShapeData.hpp"
#include "rstl/ncrc_ptr.hpp"

using NTouchableTriggerUtils::EInhabitantType;

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_RandomInhabitant = {0x56bc5bea};
static const NScriptMsg::EScriptEvent skSE_ObjectAdded = {0x6c428446};
static const NScriptMsg::EScriptEvent skSE_ObjectRemoved = {0x4cb72504};
static const EComponentInterfaceType kTouchableInterface = EComponentInterfaceType(0x3f069be4);

static inline ITouchableGOC* FindTouchable(CStateManager& mgr, TUniqueId id) {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  if (component == nullptr || component->GetInterfaceType() != kTouchableInterface) {
    return nullptr;
  }
  return static_cast< ITouchableGOC* >(component);
}

COMPONENT_CASTS_SOURCE(CTouchableTriggerGOC, 0x97e65ddd)

COMPONENT_TYPE_SOURCE(CTouchableTriggerGOC, 0x97e65ddd)

void CTouchableTriggerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0xdbc62daa:
    OnAction_QueryRandomInhabitant(mgr, msg);
    break;
  }
}

void CTouchableTriggerGOC::OnAction_DisableDebugDrawTrigger(CStateManager& mgr, const CScriptMsg& msg) {}

void CTouchableTriggerGOC::OnAction_EnableDebugDrawTrigger(CStateManager& mgr, const CScriptMsg& msg) {}

CTouchableTriggerGOC::CTouchableTriggerGOC(SGOComponentInfo& info)
: CTouchableBaseGOC(info, static_cast< const SLdrTouchableTrigger& >(*info.mProperties).mCommonTouchData)
, mBeforeThinkSlot(*this, &CTouchableTriggerGOC::BeforeThink)
, mAfterTouchSlot(*this, &CTouchableTriggerGOC::AfterTouch)
, mTransformChangedSlot(*this, &CTouchableTriggerGOC::TransformChanged)
, mTouchBounds(CAABox::skZeroBox)
, mIgnoresTouches(false)
, mHasOwnShapes(false)
, mTouchBoundsOutdated(true) {}

CTouchableTriggerGOC::~CTouchableTriggerGOC() {}

inline const CVector3f& CTouchableTriggerGOC::GetScale() const {
  return Properties< SLdrTouchableTrigger >().x110_ ? CVector3f::skOneVector : EntityGOC()->Placement().mScale;
}

inline void CTouchableTriggerGOC::ConnectOnTeleport(CStateManager& mgr, const CEntityGOC& entity) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, 0x7db10f4c)) {
    reset->ConnectOnTeleport(TFunctorR< void, CStateManager&, const NResetObject::STeleportOptions& >(
        this, &CTouchableTriggerGOC::OnInhabitantTeleport));
  }
}

inline void CTouchableTriggerGOC::DisconnectOnTeleport(CStateManager& mgr, TUniqueId entityId) {
  const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(entityId));
  if (entity == nullptr) {
    return;
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *entity, 0x7db10f4c)) {
    reset->DisconnectConnectOnTeleport(TFunctorR< void, CStateManager&, const NResetObject::STeleportOptions& >(
        this, &CTouchableTriggerGOC::OnInhabitantTeleport));
  }
}

inline rstl::vector< CTouchableTriggerGOC::SInhabitant >::iterator CTouchableTriggerGOC::FindInhabitant(TUniqueId entityId) {
  rstl::vector< SInhabitant >::iterator it = mInhabitants.begin();
  for (; it != mInhabitants.end(); ++it) {
    if (it->mEntityId == entityId) {
      break;
    }
  }
  return it;
}

inline void CTouchableTriggerGOC::UpdateTouchBounds() const {
  mTouchBounds = NTouchableUtils::CalculatePrimitiveShapesBoundingBox(
      mShapes, NTouchableUtils::SShapeTransformData(EntityGOC()->Placement().mTransform, GetScale(), CVector3f::skZeroVector));
}

inline void CTouchableTriggerGOC::SetShape(const rstl::ncrc_ptr< IPrimitiveShapeData >& shape) {
  mShapes.push_back(shape);
  UpdateTouchBounds();
  mHasOwnShapes = true;
}

inline rstl::vector< CTouchableTriggerGOC::SInhabitant >::iterator
CTouchableTriggerGOC::Erase(CStateManager& mgr, rstl::vector< SInhabitant >::iterator it) {
  DisconnectOnTeleport(mgr, it->mEntityId);
  const TUniqueId id = it->mTouchableId;
  it = mInhabitants.erase(it);
  NotifyObjectRemoved(mgr, id);
  return it;
}

void CTouchableTriggerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  CTouchableBaseGOC::OnAction_Delete(mgr, msg);
  mBeforeThinkSlot.Disconnect();
  mAfterTouchSlot.Disconnect();
  mTransformChangedSlot.Disconnect();
  DeleteAllObjects(mgr);
}

void CTouchableTriggerGOC::OnAction_QueryRandomInhabitant(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive() || mInhabitants.empty()) {
    return;
  }
  const SInhabitant& inhabitant = mInhabitants[EntityGOC()->GetArea()->Random().Next() % int(mInhabitants.size())];
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(inhabitant.mEntityId);
  const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
  if (entity != nullptr) {
    QueueScriptMsgs(skSE_RandomInhabitant, mgr,
                    NScriptMsg::SOriginator(entity->GetUniqueId(), entity->Placement().mTransform));
  }
}

void CTouchableTriggerGOC::BeforeThink(CStateManager& mgr, float dt) { UpdateInhabitants(mgr, dt); }

void CTouchableTriggerGOC::AfterTouch(CStateManager& mgr) {
  if (Properties< SLdrTouchableTrigger >().x111_) {
    DeactivateWholeObject(*this);
  }
  mAfterTouchSlot.SetActive(false);
}

void CTouchableTriggerGOC::TransformChanged(const CEntityGOC& entity) { mTouchBoundsOutdated = true; }

void CTouchableTriggerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CTouchableBaseGOC::EntityLoaded(mgr, info);
  EntityGOC()->TransformSignal().Connect(mTransformChangedSlot);
  mTransformChangedSlot.SetActive(IsReallyActive());
  InitializeShapesList(mgr);
}

void CTouchableTriggerGOC::InitializeShapesList(const CStateManager& mgr) {
  if (!mHasOwnShapes) {
    NTouchableUtils::BuildPrimitiveShapeList(Properties< SLdrTouchableTrigger >().xd8_, *EntityGOC(), GetScale(), mShapes);
  }
}

void CTouchableTriggerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->BeforeThink().Connect(mBeforeThinkSlot);
  mBeforeThinkSlot.SetActive(false);
  EntityGOC()->GetArea()->AfterTouch().Connect(mAfterTouchSlot);
  mAfterTouchSlot.SetActive(IsReallyActive() && Properties< SLdrTouchableTrigger >().x111_);
}

void CTouchableTriggerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  CTouchableBaseGOC::OnActivationStateChange(mgr, msg);
  const bool active = IsReallyActive();
  mBeforeThinkSlot.SetActive(active && !mInhabitants.empty());
  if (active) {
    mAfterTouchSlot.SetActive(Properties< SLdrTouchableTrigger >().x111_);
    mTransformChangedSlot.SetActive(true);
    mTouchBoundsOutdated = true;
    mIgnoresTouches = false;
  } else {
    mAfterTouchSlot.SetActive(false);
    mTransformChangedSlot.SetActive(false);
    mIgnoresTouches = false;
    DeleteAllObjects(mgr);
  }
}

void CTouchableTriggerGOC::DeleteAllObjects(CStateManager& mgr) {
  for (rstl::vector< SInhabitant >::iterator it = mInhabitants.begin(); it != mInhabitants.end();) {
    it = Erase(mgr, it);
  }
}

void CTouchableTriggerGOC::UpdateInhabitants(CStateManager& mgr, float dt) {
  for (rstl::vector< SInhabitant >::iterator it = mInhabitants.begin(); it != mInhabitants.end();) {
    it->mTime += dt;
    TUniqueId id = it->mTouchableId;
    if (it->mType == NTouchableTriggerUtils::kIT_Camera) {
      const CGameCamera* const camera = mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr);
      if (camera->GetUniqueId() != it->mEntityId) {
        it->mEntityId = camera->GetUniqueId();
        it->mTouchableId = camera->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), kTouchableInterface);
      }
    } else if (it->mType == NTouchableTriggerUtils::kIT_Watched) {
      const TUniqueId watched = mgr.DisplayManager()->GetCameraManager()->GetCurrentCamera(mgr)->GetWatchedObjectId();
      const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(watched);
      const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
      if (entity != nullptr && entity->GetUniqueId() != it->mEntityId) {
        it->mEntityId = entity->GetUniqueId();
        it->mTouchableId = entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), kTouchableInterface);
      }
    }
    const TUniqueId now = it->mTouchableId;
    if (id != now) {
      NotifyObjectChanged(mgr, id, now);
      id = now;
    }
    const ITouchableGOC* const touchable = FindTouchable(mgr, id);
    if (touchable != nullptr && touchable->IsReallyActive() &&
        ShouldBeInhabitant(mgr, *touchable, NTouchableTriggerUtils::kIC_Unknown1) != NTouchableTriggerUtils::kIT_None &&
        NTouchableUtils::DoBoundsOverlap(mgr, *this, Properties< SLdrTouchableTrigger >().x100_, *touchable,
                                         CVector3f::skZeroVector)) {
      mObjectIdle.Send(mgr, now, *this, it->mTime);
      ++it;
    } else {
      DisconnectOnTeleport(mgr, it->mEntityId);
      it = mInhabitants.erase(it);
      NotifyObjectRemoved(mgr, now);
      if (mInhabitants.empty()) {
        mBeforeThinkSlot.SetActive(false);
      }
    }
  }
}

void CTouchableTriggerGOC::SetBoundingBox(const CAABox& bounds) {
  const CVector3f& scale = GetScale();
  const CVector3f size = bounds.GetMaxPoint() - bounds.GetMinPoint();
  const CVector3f half(size.GetX() / scale.GetX() * 0.5f, size.GetY() / scale.GetY() * 0.5f, size.GetZ() / scale.GetZ() * 0.5f);
  const CVector3f from = bounds.GetCenterPoint() - half;
  const CAABox box(from, half + bounds.GetCenterPoint());
  mShapes.clear();
  mShapes.reserve(1);
  SetShape(rstl::ncrc_ptr< IPrimitiveShapeData >(NEW CAABoxShapeData(box)));
}

void CTouchableTriggerGOC::SetOBBBoundingBox(const COBBox& bounds) {
  const CVector3f& scale = GetScale();
  const CVector3f& size = bounds.GetSize();
  const COBBox box(bounds.GetTransform(), CVector3f(size.GetX() / scale.GetX() * 0.5f, size.GetY() / scale.GetY() * 0.5f,
                                                    size.GetZ() / scale.GetZ() * 0.5f));
  mShapes.clear();
  mShapes.reserve(1);
  SetShape(rstl::make_ncrc_ptr< COBBoxShapeData >(box));
}

void CTouchableTriggerGOC::SetPrimitiveShapeList(const TPrimitiveShapeList& shapes) {
  mShapes = shapes;
  UpdateTouchBounds();
  mHasOwnShapes = true;
}

CAABox CTouchableTriggerGOC::GetTouchBounds(const CStateManager& mgr) const {
  if (mTouchBoundsOutdated) {
    UpdateTouchBounds();
    mTouchBoundsOutdated = false;
  }
  return mTouchBounds;
}

rstl::optional_object< CAABox > CTouchableTriggerGOC::GetOverrideTouchBounds(const CStateManager& mgr) const {
  return rstl::optional_object< CAABox >();
}

const TPrimitiveShapeList& CTouchableTriggerGOC::GetPrimitiveShapeList() const { return mShapes; }

void CTouchableTriggerGOC::Touch(CStateManager& mgr, ITouchableGOC& other) {
  if (mIgnoresTouches || HasInhabitant(other.GetEntityUniqueId())) {
    return;
  }
  const CDataEnumValue& filter = Properties< SLdrTouchableTrigger >().x10c_;
  if (filter.IsValid() && !other.HasFilter(filter)) {
    return;
  }
  const EInhabitantType type = ShouldBeInhabitant(mgr, other, NTouchableTriggerUtils::kIC_Unknown0);
  if (type != NTouchableTriggerUtils::kIT_None) {
    AddInhabitant(mgr, other, type);
  }
}

bool CTouchableTriggerGOC::HasInhabitant(TUniqueId id) const {
  return const_cast< CTouchableTriggerGOC* >(this)->FindInhabitant(id) != mInhabitants.end();
}

bool CTouchableTriggerGOC::HasNoInhabitants() const { return mInhabitants.empty(); }

EInhabitantType CTouchableTriggerGOC::ShouldBeInhabitant(CStateManager& mgr, const ITouchableGOC& other,
                                                         NTouchableTriggerUtils::EInhabitantContext context) const {
  return mObjectFilter.Emit(mgr, other, Properties< SLdrTouchableTrigger >().x10c_, context);
}

void CTouchableTriggerGOC::AddInhabitant(CStateManager& mgr, const ITouchableGOC& other, EInhabitantType type) {
  if (!other.EntityGOC()->IsReallyActive() || HasInhabitant(other.GetEntityUniqueId())) {
    return;
  }
  const TUniqueId id = other.GetUniqueId();
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
  SInhabitant added;
  added.mFlags = 0;
  if (entity != nullptr) {
    added.mFlags = entity->GetFlags();
    ConnectOnTeleport(mgr, *entity);
  }
  if (uint(mInhabitants.capacity()) < uint(mInhabitants.size()) + 1 && uint(mInhabitants.capacity()) < 0xfffffffc) {
    mInhabitants.reserve(ulong(long(mInhabitants.capacity()) + 4));
  }
  added.mType = type;
  added.mTouchableId = id;
  added.mEntityId = other.GetEntityUniqueId();
  added.mTime = 0.f;
  mInhabitants.push_back(added);
  if (IsReallyActive()) {
    mBeforeThinkSlot.SetActive(true);
  }
  NotifyObjectAdded(mgr, id);
}

rstl::single_ptr< ISlot > CTouchableTriggerGOC::ConnectTouchCallback(
    const TFunctorR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& >& callback) {
  return rstl::single_ptr< ISlot >();
}

void CTouchableTriggerGOC::ConnectOverrideTouchBoundsFunctor(
    const TFunctorR< const rstl::optional_object< CAABox >, const CStateManager& >& functor) {}

bool CTouchableTriggerGOC::IsTouchable(const CStateManager& mgr, const ITouchableGOC& other) const {
  if (other.GetSelfTouchTags().AnyMatchingSetBits(GetTouchedByTags())) {
    return true;
  }
  const CDataEnumValue& filter = Properties< SLdrTouchableTrigger >().x10c_;
  if (filter.IsValid() && other.HasFilter(filter)) {
    return true;
  }
  return mIsSpecialCaseTouchable.Emit(mgr, other);
}

const CTransform4f& CTouchableTriggerGOC::GetTouchableObjectTransform() const { return EntityGOC()->Placement().mTransform; }

const CVector3f& CTouchableTriggerGOC::GetTouchableObjectScale() const { return GetScale(); }

void CTouchableTriggerGOC::NotifyAction(CStateManager& mgr, const CGameObjectComponent& component, ENotifyAction action,
                                        const CDataEnumValue& filter) {}

bool CTouchableTriggerGOC::HasFilter(const CDataEnumBitField& filters) const {
  const CDataEnumValue& filter = Properties< SLdrTouchableTrigger >().x10c_;
  return filter.IsValid() && filters.IsBitSet(filter);
}

bool CTouchableTriggerGOC::HasFilter(const CDataEnumValue& filter) const {
  return filter == Properties< SLdrTouchableTrigger >().x10c_;
}

rstl::single_ptr< ISlot > CTouchableTriggerGOC::AddObjectAddedCallback(
    TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& > callback) {
  return mObjectAdded.Connect(callback);
}

rstl::single_ptr< ISlot > CTouchableTriggerGOC::AddObjectRemovedCallback(
    TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& > callback) {
  return mObjectRemoved.Connect(callback);
}

rstl::single_ptr< ISlot > CTouchableTriggerGOC::AddObjectIdleCallback(
    TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC&, const float > callback) {
  return mObjectIdle.Connect(callback);
}

rstl::single_ptr< ISlot > CTouchableTriggerGOC::AddObjectChangedCallback(
    TFunctorR< void, CStateManager&, const TUniqueId, const TUniqueId > callback) {
  return mObjectChanged.Connect(callback);
}

rstl::single_ptr< ISlot > CTouchableTriggerGOC::AddObjectFilter(
    TFunctorR< const EInhabitantType, const CStateManager&, const ITouchableGOC&, const CDataEnumValue&,
               const NTouchableTriggerUtils::EInhabitantContext > callback) {
  return mObjectFilter.Connect(callback);
}

rstl::single_ptr< ISlot > CTouchableTriggerGOC::AddIsSpecialCaseTouchableCallback(
    TFunctorR< const bool, const CStateManager&, const ITouchableGOC& > callback) {
  return mIsSpecialCaseTouchable.Connect(callback);
}

void CTouchableTriggerGOC::OnInhabitantTeleport(CStateManager& mgr, const NResetObject::STeleportOptions& options) {
  UpdateInhabitants(mgr, 0.f);
}

void CTouchableTriggerGOC::NotifyObjectAdded(CStateManager& mgr, const TUniqueId& id) {
  if (ITouchableGOC* const touchable = FindTouchable(mgr, id)) {
    touchable->NotifyAction(mgr, *this, ENotifyAction(0), Properties< SLdrTouchableTrigger >().x10c_);
  }
  QueueScriptMsgs(skSE_ObjectAdded, mgr, NScriptMsg::SOriginator(id));
  mObjectAdded.Send(mgr, id, *this);
}

void CTouchableTriggerGOC::NotifyObjectChanged(CStateManager& mgr, TUniqueId from, TUniqueId to) {
  if (ITouchableGOC* const touchable = FindTouchable(mgr, to)) {
    touchable->NotifyAction(mgr, *this, ENotifyAction(0), Properties< SLdrTouchableTrigger >().x10c_);
  }
  if (ITouchableGOC* const touchable = FindTouchable(mgr, from)) {
    touchable->NotifyAction(mgr, *this, ENotifyAction(1), Properties< SLdrTouchableTrigger >().x10c_);
  }
  mObjectChanged.Send(mgr, from, to);
}

void CTouchableTriggerGOC::NotifyObjectIdle(CStateManager& mgr, const TUniqueId& id, float time) {
  mObjectIdle.Send(mgr, id, *this, time);
}

void CTouchableTriggerGOC::NotifyObjectRemoved(CStateManager& mgr, const TUniqueId& id) {
  if (ITouchableGOC* const touchable = FindTouchable(mgr, id)) {
    touchable->NotifyAction(mgr, *this, ENotifyAction(1), Properties< SLdrTouchableTrigger >().x10c_);
  }
  QueueScriptMsgs(skSE_ObjectRemoved, mgr, NScriptMsg::SOriginator(id));
  mObjectRemoved.Send(mgr, id, *this);
}

COMPONENT_CONSTRUCT(CTouchableTriggerGOC)
COMPONENT_SIZE(CTouchableTriggerGOC)
