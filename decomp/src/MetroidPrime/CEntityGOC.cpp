#include "MetroidPrime/CEntityGOC.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IGameObjectComponentVisitorNc.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/SGenerateOptions.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "MetroidPrime/ScriptLoader/SLdrEntityProperties.hpp"
#include "MetroidPrime/Typedefs/LdrToTransform4f.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethodVisitor.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

static NScriptMsg::EScriptLink skComponentLink = {'COMP'}; // to an entity's own components
static NScriptMsg::EScriptEvent skNoEvent = {0};
static NScriptMsg::EScriptEvent skActivated = {'ACTV'};
static NScriptMsg::EScriptEvent skDeactivated = {'ICTV'};
static NScriptMsg::EScriptAction skDeactivateGameObject = {'ICTV'};
static NScriptMsg::EScriptAction skLayerChanged = {'LACT'};
static NScriptMsg::EScriptAction skTemplateChanged = {'TACT'};
static NScriptMsg::EScriptAction skActivateComponent = {'ACMP'};

SLdrEntityProperties::SLdrEntityProperties()
: mActive(true)
, x9_(false)
, mPosition(CVector3f::skZeroVector)
, mRotation(CVector3f::skZeroVector)
, mScale(CVector3f::skZeroVector) {}

SLdrEntityProperties::~SLdrEntityProperties() {}

void SLdrEntityProperties::Load(CInputStream& in, CScriptLoadContext&) {
  mActive = in.ReadBool();
  x9_ = in.ReadBool();
  mPosition = CVector3f(in);
  mRotation = CVector3f(in);
  mScale = CVector3f(in);
}

// It allocates nothing, but has to be read all the same.
rstl::memory_description SLdrEntityProperties::CalculateAllocatedMemorySize(CInputStream& in) {
  SLdrEntityProperties properties;
  CScriptLoadContext context(nullptr, nullptr);
  properties.Load(in, context);
  return rstl::memory_description();
}

CEntityGOC::SGameObjectInfo::SGameObjectInfo(const CTransform4f& xf, const CVector3f& scale) : x4c_(false) {
  mTransform = xf;
  mScale = scale;
  mTranslation = xf.GetTranslation();
  mRefCount = 0;
}

CEntityGOC::SGameObjectInfo::SGameObjectInfo(const SLdrEntityProperties& properties)
: SGameObjectInfo(NScriptLoader::ConvertEditorEulerToTransform4f(properties.mRotation, properties.mPosition),
                  properties.mScale) {
  x4c_ = properties.x9_;
}

void CEntityGOC::SGameObjectInfo::UpdateFromNewEntityProperties(const SLdrEntityProperties& properties) {
  mTransform = NScriptLoader::ConvertEditorEulerToTransform4f(properties.mRotation, properties.mPosition);
  mTranslation = mTransform.GetTranslation();
  mScale = properties.mScale;
}

CEntityGOC::CEntityGOC(SGOComponentInfo& info, const SGameObjectInfo& objectInfo)
: CGameObjectComponent(info)
, mPlacement(&mOwnPlacement)
, mOwnPlacement(objectInfo)
, mComponentIds(SScriptAllocator(info.mArena.get()))
, mInterfaceTypes(SScriptAllocator(info.mArena.get()))
, mComponentTypes(SScriptAllocator(info.mArena.get()))
, mFlags(0)
, mArea(nullptr)
, mAreaTransform(objectInfo.mTransform)
, mAreaScale(objectInfo.mScale) {
  if (mInstance->mEditorId != CGuid::skInvalidGuidBase) {
    mFlags |= 4;
  }
  if (objectInfo.x4c_) {
    mFlags |= 0x10;
  }
  uint count = 0;
  for (const SScriptLink& link : mInstance->mLinks) {
    if (link.mLink == skComponentLink && link.mKeep) {
      ++count;
    }
  }
  if (count != 0) {
    mComponentIds.reserve(count);
    mInterfaceTypes.reserve(count);
    mComponentTypes.reserve(count);
  }
}

CEntityGOC::~CEntityGOC() {
  mTransformSignal.DisconnectAll();
  RestoreGameObjectPtr(*mPlacement);
}

// The entity's components, also those that aren't there yet or any more. One that is added on the way gets its turn.
template < typename F >
static inline void ForEachEvenIfInLimbo(const CEntityGOC& entity, CStateManagerObject& objects, F call) {
  const rstl::vector< TUniqueId, SScriptAllocator >& ids = entity.GetComponentIds();
  for (rstl::vector< TUniqueId, SScriptAllocator >::const_iterator it = ids.begin(); it != ids.end(); ++it) {
    if (CGameObjectComponent* component = objects.ComponentByIdEvenIfInLimbo(*it)) {
      call(*component);
    }
  }
}

void CEntityGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  mArea = info.mArea;
  mGeneration = info.mGeneration;
  CGameObjectComponent::Create(mgr, info);
  if (info.mGenerated) {
    mFlags |= 1;
  }
  if (info.mAreaRelative) {
    mAreaTransform = mArea->GetTransform() * mAreaTransform;
    SetTransform(mAreaTransform);
  }
  CacheComponentVector(mgr);
  CStateManagerObject& objects = mgr.ObjectManager();
  ForEachEvenIfInLimbo(*this, objects, [&](CGameObjectComponent& component) {
    component.SetLoadState(kLS_Created);
    component.Create(mgr, info);
  });
  if (IGameObjectSmallList* list = mArea->GameObjectSmallList(NGameObjectList::kSL_Entities)) {
    list->AddObject(objects, *this, false);
  }
}

void CEntityGOC::CacheComponentVector(const CStateManager& mgr) {
  const SScriptLinkList& links = mInstance->mLinks;
  uint count = 0;
  for (const SScriptLink& link : links) {
    if (link.mLink == skComponentLink) {
      ++count;
    }
  }
  mComponentIds.clear();
  mInterfaceTypes.clear();
  mComponentTypes.clear();
  if (count == 0) {
    return;
  }
  mComponentIds.reserve(count);
  mInterfaceTypes.reserve(count);
  mComponentTypes.reserve(count);
  const CStateManagerObject& objects = mgr.GetObjectManager();
  for (const SScriptLink& link : links) {
    if (link.mLink == skComponentLink) {
      const TUniqueId id = objects.GetUniqueIdForConnection(link.mTarget);
      if (const CGameObjectComponent* component = objects.GetComponentByIdEvenIfInLimbo(id)) {
        mComponentIds.push_back(id);
        mInterfaceTypes.push_back(component->GetInterfaceType());
        mComponentTypes.push_back(component->GetComponentType());
      }
    }
  }
}

// The list may change while they are called.
#define COPY_COMPONENT_IDS(count, ids)                                                                                 \
  const int count = mComponentIds.size();                                                                              \
  TUniqueId* const ids = static_cast< TUniqueId* >(__builtin_alloca(sizeof(TUniqueId) * ulong(long(count))));         \
  for (int i = 0; i < count; ++i) {                                                                                    \
    ids[i] = mComponentIds[i];                                                                                         \
  }

void CEntityGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  COPY_COMPONENT_IDS(count, ids)
  for (int i = 0; i < count; ++i) {
    if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(ids[i])) {
      component->EntityLoaded(mgr, info);
    }
  }
  mgr.Signals().mObjectCreated.Send(mgr, *this);
}

void CEntityGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  COPY_COMPONENT_IDS(count, ids)
  for (int i = 0; i < count; ++i) {
    if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(ids[i])) {
      component->AreaEntitiesLoaded(mgr);
    }
  }
}

void CEntityGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACTV':
    ForEachEvenIfInLimbo(*this, mgr.ObjectManager(),
                         [](CGameObjectComponent& component) { component.SetGameObjectActive(true); });
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ICTV':
    ForEachEvenIfInLimbo(*this, mgr.ObjectManager(),
                         [](CGameObjectComponent& component) { component.SetGameObjectActive(false); });
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'XDEL':
    mgr.Signals().mObjectDeleted.Send(mgr, *this);
    if (IGameObjectSmallList* list = mArea->GameObjectSmallList(NGameObjectList::kSL_Entities)) {
      list->RemoveObject(*this);
    }
    mTransformSignal.DisconnectAll();
    break;
  }
}

void CEntityGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  ForEachEvenIfInLimbo(*this, mgr.ObjectManager(),
                       [&](CGameObjectComponent& component) { component.OnActivationStateChange(mgr, msg); });
  if (msg.GetAction() == skLayerChanged || msg.GetAction() == skTemplateChanged) {
    return;
  }
  SendActiveStateEvent(mgr, msg.GetOriginator());
  mgr.Signals().mObjectActivationChanged.Send(mgr, *this);
}

void CEntityGOC::SendActiveStateEvent(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  QueueScriptMsgs(IsReallyActive() ? skActivated : skDeactivated, mgr, originator);
}

void CEntityGOC::AreaMoved(CStateManager& mgr, const CVector3f& offset) {
  CGameObjectComponent::AreaMoved(mgr, offset);
  mAreaTransform.AddTranslation(offset);
  mPlacement->mTransform.AddTranslation(offset);
  SetTransform(mPlacement->mTransform);
  for (TUniqueId id : mComponentIds) {
    if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(id)) {
      component->AreaMoved(mgr, offset);
    }
  }
}

void CEntityGOC::PostAreaMoved(CStateManager& mgr, const CVector3f& offset) {
  CGameObjectComponent::PostAreaMoved(mgr, offset);
  for (TUniqueId id : mComponentIds) {
    if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(id)) {
      component->PostAreaMoved(mgr, offset);
    }
  }
}

NGeneration::EResetResult CEntityGOC::ResetForGeneration(CStateManager& mgr,
                                                         const NGeneration::SGenerateOptions& options) {
  CStateManagerObject& objects = mgr.ObjectManager();
  for (TUniqueId id : mComponentIds) {
    if (CGameObjectComponent* component = objects.ComponentByIdEvenIfInLimbo(id)) {
      component->SetLoadState(kLS_AreaLoaded);
    }
  }
  NGeneration::EResetResult result = NGeneration::kRR_Ready;
  for (TUniqueId id : mComponentIds) {
    if (CGameObjectComponent* component = objects.ComponentByIdEvenIfInLimbo(id)) {
      const CScriptMsg msg(CScriptMsg::Create(skActivateComponent, options.mGeneratorId, component->GetUniqueId(),
                                              rstl::rc_ptr< const SLdrActionPayload >(), skNoEvent)); // goes after the reset
      component->AcceptScriptMsg(mgr, msg);
      if (component->ResetForGeneration(mgr, options) != NGeneration::kRR_Ready) {
        result = NGeneration::kRR_SomeNotReady;
      }
    }
  }
  return result;
}

void CEntityGOC::SetLayerActive(CStateManagerObject& objects, bool active) {
  CGameObjectComponent::SetLayerActive(active);
  ForEachEvenIfInLimbo(*this, objects,
                       [=](CGameObjectComponent& component) { component.SetLayerActive(active); });
}

void CEntityGOC::SetTemplateActive(CStateManagerObject& objects, bool active) {
  CGameObjectComponent::SetTemplateActive(active);
  ForEachEvenIfInLimbo(*this, objects,
                       [=](CGameObjectComponent& component) { component.SetTemplateActive(active); });
}

void CEntityGOC::SetSelfAndComponentsInEntityLoaded(CStateManagerObject& objects) {
  SetLoadState(kLS_EntityLoaded);
  ForEachEvenIfInLimbo(*this, objects,
                       [](CGameObjectComponent& component) { component.SetLoadState(kLS_EntityLoaded); });
}

bool CEntityGOC::HasComponentById(TUniqueId id) const {
  return rstl::find(mComponentIds.begin(), mComponentIds.end(), id) != mComponentIds.end();
}

void CEntityGOC::AddComponentRequest(CStateManager& mgr, CGameObjectComponent& component) {
  AddComponentById(mgr, component.GetUniqueId());
}

void CEntityGOC::AddComponentById(CStateManager& mgr, TUniqueId id) {
  CStateManagerObject& objects = mgr.ObjectManager();
  CGameObjectComponent* component = objects.ComponentByIdEvenIfInLimbo(id);
  if (component == nullptr) {
    return;
  }
  component->SetLoadState(kLS_Created);
  rstl::reserve_by_doubling(mComponentIds, ulong(long(mComponentIds.size()) + 1), 1);
  rstl::reserve_by_doubling(mInterfaceTypes, ulong(long(mInterfaceTypes.size()) + 1), 1);
  rstl::reserve_by_doubling(mComponentTypes, ulong(long(mComponentTypes.size()) + 1), 1);
  mComponentIds.push_back(component->GetUniqueId());
  mInterfaceTypes.push_back(component->GetInterfaceType());
  mComponentTypes.push_back(component->GetComponentType());

  static const TUniqueId skInvalidId = kInvalidUniqueId;
  component->Create(mgr, SCreateInfo(GetUniqueId(), skInvalidId, mGeneration, *mArea, SCreateInfo::kIGO_No,
                                     (mActiveBits & 0x20) != 0 ? SCreateInfo::kILA_Yes : SCreateInfo::kILA_No,
                                     SCreateInfo::kIART_Yes));
  if (IsThere()) {
    objects.TransferComponentFromBirthCanal(mgr, *component);
  }
}

void CEntityGOC::RemoveComponentRequest(CStateManager& mgr, TUniqueId id) { RemoveComponentById(mgr, id); }

void CEntityGOC::RemoveComponentById(CStateManager&, TUniqueId id) {
  const rstl::vector< TUniqueId, SScriptAllocator >::iterator it =
      rstl::find(mComponentIds.begin(), mComponentIds.end(), id);
  if (it != mComponentIds.end()) {
    const long index = it - mComponentIds.begin();
    mComponentIds.erase(it);
    mInterfaceTypes.erase(mInterfaceTypes.begin() + index);
    mComponentTypes.erase(mComponentTypes.begin() + index);
  }
}

TUniqueId CEntityGOC::GetFirstComponentByInterfaceType(const CStateManagerObject&,
                                                       EComponentInterfaceType type) const {
  const rstl::vector< EComponentInterfaceType, SScriptAllocator >::const_iterator it =
      rstl::find(mInterfaceTypes.begin(), mInterfaceTypes.end(), type);
  return it != mInterfaceTypes.end() ? mComponentIds[it - mInterfaceTypes.begin()] : kInvalidUniqueId;
}

TUniqueId CEntityGOC::GetFirstComponentByComponentType(EGOComponentType type) const {
  const rstl::vector< EGOComponentType, SScriptAllocator >::const_iterator it =
      rstl::find(mComponentTypes.begin(), mComponentTypes.end(), type);
  return it != mComponentTypes.end() ? mComponentIds[it - mComponentTypes.begin()] : kInvalidUniqueId;
}

template < typename T >
static inline void CollectOfType(const rstl::vector< TUniqueId, SScriptAllocator >& ids,
                                 const rstl::vector< T, SScriptAllocator >& types, T type,
                                 rstl::vector< TUniqueId >& out) {
  out.clear();
  ulong count = 0;
  for (T each : types) {
    if (each == type) {
      ++count;
    }
  }
  if (count == 0) {
    return;
  }
  out.reserve(count);
  for (ulong i = 0, n = ulong(long(ids.size())); i < n; ++i) {
    if (types[i] == type) {
      out.push_back(ids[i]);
    }
  }
}

void CEntityGOC::GetAllComponentsByInterfaceType(const CStateManagerObject&, EComponentInterfaceType type,
                                                 rstl::vector< TUniqueId >& out) const {
  CollectOfType(mComponentIds, mInterfaceTypes, type, out);
}

void CEntityGOC::GetAllComponentsByComponentType(EGOComponentType type, rstl::vector< TUniqueId >& out) const {
  CollectOfType(mComponentIds, mComponentTypes, type, out);
}

void CEntityGOC::VisitComponents(CStateManager& mgr, IGameObjectComponentVisitorNc& visitor) {
  for (TUniqueId id : mComponentIds) {
    if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(id)) {
      visitor.Visit(mgr, *component);
    }
  }
}

void CEntityGOC::VisitComponentsByInterfaceType(CStateManager& mgr, EComponentInterfaceType type,
                                                IGameObjectComponentVisitorNc& visitor) {
  for (ulong i = 0, n = ulong(long(mComponentIds.size())); i < n; ++i) {
    if (mInterfaceTypes[i] == type) {
      if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(mComponentIds[i])) {
        visitor.Visit(mgr, *component);
      }
    }
  }
}

void CEntityGOC::VisitComponentsByComponentType(CStateManager& mgr, EGOComponentType type,
                                                IGameObjectComponentVisitorNc& visitor) {
  for (ulong i = 0, n = ulong(long(mComponentIds.size())); i < n; ++i) {
    if (mComponentTypes[i] == type) {
      if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(mComponentIds[i])) {
        visitor.Visit(mgr, *component);
      }
    }
  }
}

void CEntityGOC::AddComponentRenderMethod(CStateManager&, CGameObjectComponent&, IRenderMethod& method) {
  if (rstl::find(mRenderMethods.begin(), mRenderMethods.end(), &method) == mRenderMethods.end()) {
    mRenderMethods.push_back(&method);
  }
}

void CEntityGOC::RemoveComponentRenderMethod(CStateManager&, CGameObjectComponent&, IRenderMethod& method) {
  const rstl::growable_reserved_vector< IRenderMethod*, 1 >::iterator it =
      rstl::find(mRenderMethods.begin(), mRenderMethods.end(), &method);
  if (it != mRenderMethods.end()) {
    mRenderMethods.erase(it, it + 1);
  }
}

bool CEntityGOC::HasRenderMethod() const { return !mRenderMethods.empty(); }

IRenderMethod* CEntityGOC::FirstRenderMethod(CStateManager&) {
  return mRenderMethods.empty() ? nullptr : mRenderMethods[0];
}

const IRenderMethod* CEntityGOC::GetFirstRenderMethod(const CStateManager&) const {
  return mRenderMethods.empty() ? nullptr : mRenderMethods[0];
}

void CEntityGOC::VisitRenderMethods(const CStateManager& mgr, IRenderMethodVisitor& visitor) const {
  for (const IRenderMethod* method : mRenderMethods) {
    visitor.Visit(mgr, *method);
  }
}

void CEntityGOC::VisitRenderMethodsNc(CStateManager& mgr, IRenderMethodVisitorNc& visitor) {
  for (IRenderMethod* method : mRenderMethods) {
    visitor.Visit(mgr, *method);
  }
}

rstl::intrusive_ptr< NGame::SObjectInfo > CEntityGOC::CreateGameObjectPtr() {
  if (mPlacement != &mOwnPlacement) {
    return rstl::intrusive_ptr< NGame::SObjectInfo >(mPlacement);
  }
  const rstl::intrusive_ptr< NGame::SObjectInfo > shared(NEW SGameObjectInfo(mOwnPlacement));
  mPlacement = shared.get();
  NGame::SObjectInfo::intrusive_add_ref(mPlacement); // the entity's own
  return shared;
}

void CEntityGOC::RestoreGameObjectPtr(const NGame::SObjectInfo& info) {
  if (mPlacement != &mOwnPlacement) {
    NGame::SObjectInfo* const shared = mPlacement;
    static_cast< NGame::SObjectInfo& >(mOwnPlacement) = info;
    mPlacement = &mOwnPlacement;
    NGame::SObjectInfo::intrusive_dec_ref(shared);
  }
}

TAreaId CEntityGOC::GetAreaId() const { return mArea->GetId(); }

const CObjectId& CEntityGOC::GetAreaAssetId() const { return mArea->GetAssetId(); }

void CEntityGOC::PoolObject(CStateManager& mgr, const CScriptMsg& msg, EUpdateIds updateIds) {
  const CScriptMsg deactivate =
      CScriptMsg::CreateWithOriginator(skDeactivateGameObject, msg.GetSender(), msg.GetTarget(), msg.GetOriginator(),
                                       msg.GetPayload(), msg.GetEvent());
  AcceptScriptMsg(mgr, deactivate);
  CStateManagerObject& objects = mgr.ObjectManager();
  for (int i = 0; i < mComponentIds.size(); ++i) {
    if (CGameObjectComponent* component = objects.ComponentByIdEvenIfInLimbo(mComponentIds[i])) {
      component->SetLoadState(kLS_Pooled);
      if (updateIds == kUI_Yes) {
        component->IncrementUniqueIdVersion(objects);
        mComponentIds[i] = component->GetUniqueId();
      }
    }
  }
  SetLoadState(kLS_Pooled);
  if (updateIds == kUI_Yes) {
    IncrementUniqueIdVersion(objects);
  }
}

COMPONENT_CASTS_SOURCE(CEntityGOC, 0x749749f1)

void* CEntityGOC::TypesMatch(int type) const {
  return type == 1 ? const_cast< CEntityGOC* >(this) : type > 1 ? nullptr : CGameObjectComponent::TypesMatch(type);
}

const CTransform4f& CEntityGOC::GetTransform() const { return mPlacement->mTransform; }

const CVector3f& CEntityGOC::GetScale() const { return mPlacement->mScale; }

CVector3f CEntityGOC::GetAbsoluteScale() const {
  const CVector3f& scale = mPlacement->mScale;
  return CVector3f(__builtin_fabsf(scale.GetX()), __builtin_fabsf(scale.GetY()), __builtin_fabsf(scale.GetZ()));
}

COMPONENT_TYPE_SOURCE(CEntityGOC, 0x749749f1)

COMPONENT_INTERFACE_SOURCE(CEntityGOC, 0x749749f1)

// With room for what the constructor reserves.
rstl::memory_description ComputeSizeForEntityGOC(rstl::memory_description size, const SGOComponentInstanceData& data,
                                                 const SGOComponentProperties&) {
  uint count = 0;
  for (const SScriptLink& link : data.mLinks) {
    if (link.mLink == skComponentLink) {
      ++count;
    }
  }
  return size + rstl::memory_description::of< CEntityGOC >() +
         rstl::memory_description(count == 0 ? 0 : 4, ulong(count) * 12);
}

CGameObjectComponent* LoadEntityGOC(CInputStream& in, SGOComponentInfo& info) {
  const SLdrEntityProperties& properties = static_cast< const SLdrEntityProperties& >(*info.mProperties);
  const CEntityGOC::SGameObjectInfo objectInfo(properties);
  info.mActive = properties.mActive && info.mActive;
  return NScriptLoader::ConstructComponent< CEntityGOC >(in, info, objectInfo);
}
