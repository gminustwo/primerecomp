#include "MetroidPrime/Components/CGeneratorGOC.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/CGeneratorDeleterGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/Components/CTemplateManagerGOC.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/SGenerateOptions.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenerator.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGeneratorDeleter.hpp"
#include "rstl/vector_grow.hpp"

static NScriptMsg::EScriptAction skGenerate = {0xc632f96e};
static NScriptMsg::EScriptAction skDeleteMySet = {0xa7e8a08c};
static NScriptMsg::EScriptAction skDeleteMySetAfterOneShots = {0x101d2090};
static NScriptMsg::EScriptAction skAddSenderAsOneShot = {0xcd6225c0};
static NScriptMsg::EScriptAction skRemoveSenderAsOneShot = {0x1cb55cdc};
static NScriptMsg::EScriptAction skActivate = {'ACMP'};
static NScriptMsg::EScriptEvent skGenerated = {0x79dc4b8b};
static NScriptMsg::EScriptEvent skSetDeleted = {0xce312774};
static NScriptMsg::EScriptEvent skGeneratedDeleted = {0x8bfd48cd};
static NScriptMsg::EScriptEvent skNone = {0};
static NScriptMsg::EScriptLink skObject = {0x4edf8f0f};
static NScriptMsg::EScriptLink skLocation = {0x108ecd2b};
static NScriptMsg::EScriptLink skFacingTarget = {0x56f7a3b7};

static const EGOComponentType kGOC_Generator = EGOComponentType(0xde522669);
static const EGOComponentType kGOC_GeneratorDeleter = EGOComponentType(0x1383f6d6);
static const EComponentInterfaceType kCI_GeneratorDeleter = EComponentInterfaceType(0x1383f6d6);
static const EComponentInterfaceType kCI_TemplateManager = EComponentInterfaceType(0xd645278a);

static inline CEulerAngles FromDegrees(const CVector3f& angles) {
  return CEulerAngles::FromXYZ(CRelAngle::FromDegrees(angles.GetX()), CRelAngle::FromDegrees(angles.GetY()),
                               CRelAngle::FromDegrees(angles.GetZ()), CEulerAngles::kRO_PitchYawRoll);
}

COMPONENT_CASTS_SOURCE(CGeneratorGOC, 0xde522669)

COMPONENT_TYPE_SOURCE(CGeneratorGOC, 0xde522669)

COMPONENT_INTERFACE_SOURCE(CGeneratorGOC, 0xde522669)

void CGeneratorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x4ff2bb29:
    OnAction_DeleteGenerated(mgr, msg);
    break;
  case 0xc632f96e:
    OnAction_Generate(mgr, msg);
    break;
  }
}

void CGeneratorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CGeneratorGOC::OnAction_DeleteMySetAfterOneShots(CStateManager& mgr, const CScriptMsg& msg,
                                                      const SLdrDeleteMySetAfterOneShotsActionPayload& payload) {}

void CGeneratorGOC::OnAction_RemoveSenderAsOneShot(CStateManager& mgr, const CScriptMsg& msg) {}

void CGeneratorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CGeneratorGOC::OnAction_DeleteMySet(CStateManager& mgr, const CScriptMsg& msg) {}

void CGeneratorGOC::OnAction_AddSenderAsOneShot(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_SIZE(CGeneratorGOC)

CGeneratorGOC::CGeneratorGOC(SGOComponentInfo& info, const CGuid& deleterId)
: CGameObjectComponent(info)
, mDeleterId(deleterId)
, mGeneration(0)
, x10a_(true) {}

CGeneratorGOC::~CGeneratorGOC() {}

NScriptMsg::EScriptAction CGeneratorGOC::GetGenerateAction() {
  return skGenerate;
}

void CGeneratorGOC::OnAction_Generate(CStateManager& mgr, const CScriptMsg& msg) {
  rstl::vector< TUniqueId > made;
  GenerateObjects(mgr, msg.GetOriginator(), made);
}

void CGeneratorGOC::OnAction_DeleteGenerated(CStateManager& mgr, const CScriptMsg& msg) {
  DeleteGenerated(mgr);
}

void CGeneratorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  CacheObjectEditorIds();
}

void CGeneratorGOC::CacheObjectEditorIds() {
  int count = 0;
  for (const SScriptLink& link : GetLinks()) {
    if (link.mLink == skObject) {
      ++count;
    }
  }
  mObjects.reserve(count);
  for (const SScriptLink& link : GetLinks()) {
    if (link.mLink == skObject) {
      mObjects.push_back(link.mTarget.mEditorId);
    }
  }
}

void CGeneratorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrGenerator >().x45_ && Properties< SLdrGenerator >().x50_) {
    CreatePooledSets(mgr);
  }
  if (Properties< SLdrGenerator >().x4e_) {
    rstl::vector< TUniqueId > made;
    GenerateObjects(
        mgr, NScriptMsg::SOriginator(EntityGOC()->GetUniqueId(), EntityGOC()->Placement().mTransform), made);
  }
}

void CGeneratorGOC::CreatePooledSets(CStateManager& mgr) {
  mPooledDeleters.reserve(Properties< SLdrGenerator >().x30_);
  const NScriptMsg::SOriginator originator = OriginatorOf(*this);
  CGameArea::TTransforms places;
  rstl::vector< TUniqueId > made;
  made.reserve(mObjects.size());
  for (int i = 0; i < Properties< SLdrGenerator >().x30_; ++i) {
    GenerateObjectsInternal(mgr, mObjects, places, originator, made, false);
    places.clear();
    made.clear();
  }
}

void CGeneratorGOC::GenerateObjects(CStateManager& mgr, const NScriptMsg::SOriginator& originator,
                                    rstl::vector< TUniqueId >& out) {
  if (!IsReallyActive() || mObjects.empty()) {
    return;
  }
  CRandom16& random = EntityGOC()->GetArea()->Random();
  const int count = random.RangeI(Properties< SLdrGenerator >().x28_, Properties< SLdrGenerator >().x2c_);
  if (Properties< SLdrGenerator >().x44_) {
    // All of them every time.
    out.reserve(mObjects.size() * count);
    rstl::vector< TUniqueId > made;
    made.reserve(mObjects.size());
    CGameArea::TTransforms places;
    GetTargetTransforms(mgr, originator, count, places);
    CGameArea::TTransforms place;
    if (!places.empty()) {
      place.push_back(CTransform4f::skIdentity);
    }
    for (int i = 0; i < count; ++i) {
      if (!place.empty()) {
        place[0] = places[i % places.size()];
      }
      if (Properties< SLdrGenerator >().x45_) {
        GenerateObjectsInternal_Pooled(mgr, mObjects, place, originator, made);
      } else {
        GenerateObjectsInternal(mgr, mObjects, place, originator, made, true);
      }
      out.insert_into(out.end(), made.size(), made.begin());
      made.clear();
      QueueScriptMsgs(skGenerated, mgr);
    }
  } else {
    out.reserve(count);
    rstl::vector< CGuid > ids;
    ids.reserve(count);
    if (Properties< SLdrGenerator >().x46_) {
      // None again before all of them had their turn.
      rstl::vector< CGuid > left(mObjects);
      for (int i = 0; i < count; ++i) {
        if (left.empty()) {
          left = mObjects;
        }
        const int index = random.RangeI(0, left.size() - 1);
        ids.push_back(left[index]);
        left.erase(left.begin() + index);
      }
    } else {
      for (int i = 0; i < count; ++i) {
        ids.push_back(mObjects[random.RangeI(0, mObjects.size() - 1)]);
      }
    }
    CGameArea::TTransforms places;
    GetTargetTransforms(mgr, originator, count, places);
    GenerateObjectsInternal(mgr, ids, places, originator, out, true);
  }
}

NGeneration::EResetResult CGeneratorGOC::ResetForGeneration(CStateManager& mgr,
                                                            const NGeneration::SGenerateOptions& options) {
  if (Properties< SLdrGenerator >().x45_ && Properties< SLdrGenerator >().x50_) {
    rstl::vector< TUniqueId > deleters;
    EntityGOC()->GetAllComponentsByComponentType(kGOC_GeneratorDeleter, deleters);
    for (int i = 0; i < deleters.size(); ++i) {
      if (CGeneratorDeleterGOC* const deleter = const_cast< CGeneratorDeleterGOC* >(
              CGeneratorDeleterGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(deleters[i])))) {
        if (Properties< SLdrGenerator >().x45_) {
          deleter->SetGeneratorId(GetUniqueId());
        }
        if (Properties< SLdrGenerator >().mGenerateDeleterOptions.x6_) {
          deleter->AcceptScriptMsg(mgr, CScriptMsg::Create(skDeleteMySet, GetUniqueId(), deleters[i],
                                                           rstl::rc_ptr< const SLdrActionPayload >(), skNone));
        }
      }
    }
  }
  return NGeneration::kRR_Ready;
}

void CGeneratorGOC::GetTargetTransforms(CStateManager& mgr, const NScriptMsg::SOriginator& originator, int count,
                                        rstl::growable_reserved_vector< CTransform4f, 16 >& out) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  rstl::growable_reserved_vector< TUniqueId, 32 > locations;
  FindLinkedObjects(objects, skLocation, locations);
  CGameArea::TTransforms transforms;
  transforms.reserve(rstl::max_val(count, locations.size()));
  for (const TUniqueId id : locations) {
    const CEntityGOC* const entity = NGOCUtils::GetRepresentativeEntity(id, mgr);
    if (entity != nullptr && entity->IsReallyActive()) {
      transforms.push_back(entity->Placement().mTransform);
    }
  }
  if (transforms.empty()) {
    switch (int(Properties< SLdrGenerator >().mGeneratorLocations)) {
    case 0: // the originator's place
      if (originator.mTransform.valid()) {
        transforms.push_back(*originator.mTransform);
      } else {
        const CGameObjectComponent* const component = objects.GetComponentById(originator.mId);
        if (component != nullptr && component->EntityGOC() != nullptr) {
          transforms.push_back(component->EntityGOC()->Placement().mTransform);
        }
      }
      break;
    case 2: // its own
      transforms.push_back(EntityGOC()->Placement().mTransform);
      break;
    case 3: { // where the originator is, turned as this one
      const CMatrix3f rotation = EntityGOC()->Placement().mTransform.BuildMatrix3f();
      if (originator.mTransform.valid()) {
        transforms.push_back(CTransform4f(rotation, originator.mTransform->GetTranslation()));
      } else {
        const CGameObjectComponent* const component = objects.GetComponentById(originator.mId);
        if (component != nullptr && component->EntityGOC() != nullptr) {
          transforms.push_back(CTransform4f(rotation, component->EntityGOC()->Placement().mTransform.GetTranslation()));
        }
      }
      break;
    }
    default:
      break;
    }
  }
  if (transforms.empty()) {
    return;
  }
  out.reserve(count);
  if (transforms.size() == 1) {
    out.push_back(transforms[0]);
    return;
  }
  CRandom16& random = EntityGOC()->GetArea()->Random();
  if (Properties< SLdrGenerator >().x47_) {
    // None again before all of them had their turn.
    const CGameArea::TTransforms all(transforms);
    while (out.size() < count) {
      if (transforms.empty()) {
        transforms = all;
      }
      const int index = random.RangeI(0, transforms.size() - 1);
      out.push_back(transforms[index]);
      transforms.erase(transforms.begin() + index, transforms.begin() + index + 1);
    }
  } else {
    while (out.size() < count) {
      out.push_back(transforms[random.RangeI(0, transforms.size() - 1)]);
    }
  }
}

inline NGeneration::SGenerateOptions CGeneratorGOC::MakeOptions(CStateManager& mgr,
                                                                const NScriptMsg::SOriginator& originator,
                                                                ushort generation, NGeneration::EGenerationMode mode,
                                                                bool x8a) {
  const CEulerAngles rotation = FromDegrees(Properties< SLdrGenerator >().x14_);
  NGeneration::SGenerationInfo info;
  info.mSetId = EntityGOC()->GetInstanceData().mEditorId;
  info.mGeneratorId = GetEntityUniqueId();
  info.x14_ = generation;
  info.mMode = mode;
  bool faceHorizontally = false;
  const rstl::optional_object< CVector3f > target = CalculateFacingTarget(mgr, faceHorizontally);
  const SLdrGenerator& properties = Properties< SLdrGenerator >();
  NGeneration::SGenerateOptions options(info, originator.mId, EntityGOC()->GetAreaTransform());
  options.mOffset = properties.x8_;
  options.mRotation = rotation;
  options.mFacingTarget = target;
  options.mMinScale = properties.x3c_;
  options.mMaxScale = properties.x40_;
  options.mLocalOffset = properties.x4d_;
  options.mKeepRotation = properties.x49_;
  options.mAddRotation = properties.x4a_;
  options.mRelativeToGenerator = properties.x4b_;
  options.mSetAreaTransform = properties.x48_;
  options.x89_ = x10a_;
  options.x8a_ = x8a;
  options.mFaceHorizontally = faceHorizontally;
  options.mRelativeToPlace = properties.x4c_;
  return options;
}

void CGeneratorGOC::GenerateObjectsInternal_Pooled(CStateManager& mgr, const rstl::vector< CGuid >& ids,
                                                   const rstl::growable_reserved_vector< CTransform4f, 16 >& places,
                                                   const NScriptMsg::SOriginator& originator,
                                                   rstl::vector< TUniqueId >& out) {
  if (!mPooledDeleters.empty()) {
    if (CGeneratorDeleterGOC* const deleter =
            CGeneratorDeleterGOC::CastToPtr(mgr.ObjectManager().ComponentById(mPooledDeleters.back()))) {
      mPooledDeleters.pop_back();
      const NGeneration::SGenerateOptions options =
          MakeOptions(mgr, originator, deleter->GetGeneration(), NGeneration::kGM_Pooled, false);
      EntityGOC()->GetArea()->GenerateScriptObjectSet_Pooled(mgr, deleter->GetPooledObjects(), places, options, out);
      const rstl::memory_array< const TUniqueId > set(out.data(), out.size());
      if (Properties< SLdrGenerator >().x4c_) {
        MakeObjectsTemplateRelative(mgr, places, out);
      }
      deleter->ResetForGeneration(mgr, options);
      deleter->SetPooledObjects(set);
      deleter->AssignSet(mgr, set);
      deleter->QueueScriptMsgToSelf(skActivate, rstl::rc_ptr< const SLdrActionPayload >());
      if (Properties< SLdrGenerator >().x4f_) {
        SendActiveStateEvents(mgr, originator, set);
      }
      return;
    }
  }
  GenerateObjectsInternal(mgr, ids, places, originator, out, true);
}

void CGeneratorGOC::GenerateObjectsInternal(CStateManager& mgr, const rstl::vector< CGuid >& ids,
                                            const rstl::growable_reserved_vector< CTransform4f, 16 >& places,
                                            const NScriptMsg::SOriginator& originator, rstl::vector< TUniqueId >& out,
                                            bool x) {
  const NGeneration::SGenerateOptions options = MakeOptions(
      mgr, originator, mGeneration++, NGeneration::EGenerationMode(int(Properties< SLdrGenerator >().x45_)), x);
  EntityGOC()->GetArea()->GenerateScriptObjectSet(
      mgr, ids, places, options, CGameArea::TGeneratedCallback(this, &CGeneratorGOC::CreateDeleterIfNecessary), out);
  if (Properties< SLdrGenerator >().x4c_) {
    MakeObjectsTemplateRelative(mgr, places, out);
  }
  if (Properties< SLdrGenerator >().x4f_) {
    SendActiveStateEvents(mgr, originator, rstl::memory_array< const TUniqueId >(out.data(), out.size()));
  }
}

rstl::optional_object< CVector3f > CGeneratorGOC::CalculateFacingTarget(CStateManager& mgr, bool& horizontally) {
  const int target = int(Properties< SLdrGenerator >().mGeneratorRotationOverride);
  horizontally = target == 2 || target == 4 || target == 6 || target == 7;
  switch (target) {
  case 1:
  case 2:
    if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
      return player->Placement().mTranslation;
    }
    break;
  case 3:
  case 4:
    return mgr.GetDisplayManager()->GetCurrentCameraTransform(mgr).GetTranslation();
  case 5:
  case 6:
    if (const CEntityGOC* const entity = NGOCUtils::GetRepresentativeEntity(
            FindLinkedObject_if(mgr.GetObjectManager(), skFacingTarget, NGOCUtils::CIsActiveGOCPredicate()), mgr)) {
      return entity->Placement().mTranslation;
    }
    break;
  default:
    break;
  }
  return rstl::optional_object< CVector3f >();
}

void CGeneratorGOC::SendActiveStateEvents(CStateManager& mgr, const NScriptMsg::SOriginator& originator,
                                          const rstl::memory_array< const TUniqueId >& set) {
  for (const TUniqueId id : set) {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
    if (component != nullptr && component->EntityGOC() != nullptr) {
      component->EntityGOC()->SendActiveStateEvent(mgr, originator);
    }
  }
}

void CGeneratorGOC::CreateDeleterIfNecessary(CStateManager& mgr, const NGeneration::SGenerateOptions& options,
                                             const rstl::memory_array< const TUniqueId >& set) {
  if (Properties< SLdrGenerator >().x50_ && set.size() != 0) {
    const CGeneratorDeleterGOC* const deleter = CreateDeleter(mgr, options, set);
    if (deleter != nullptr && options.mGeneration.mMode == NGeneration::kGM_Pooled && !options.x8a_) {
      mPooledDeleters.push_back(deleter->GetUniqueId());
    }
  }
}

// Each stands to its place as it did to the template's root before.
void CGeneratorGOC::MakeObjectsTemplateRelative(CStateManager& mgr,
                                                const rstl::growable_reserved_vector< CTransform4f, 16 >& places,
                                                const rstl::vector< TUniqueId >& set) {
  if (set.size() < 2) {
    return;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  int place = 0;
  for (int i = 0; i != set.size();) {
    const CGameObjectComponent* const component = objects.GetComponentById(set[i]);
    const CGameObjectComponent* manager = nullptr;
    if (component != nullptr && component->EntityGOC() != nullptr) {
      const TUniqueId id = component->EntityGOC()->GetFirstComponentByInterfaceType(objects, kCI_TemplateManager);
      if (id != kInvalidUniqueId) {
        manager = objects.ComponentById(id);
      }
    }
    if (manager != nullptr) {
      const CEntityGOC::SPlacement& root = component->EntityGOC()->Placement();
      const CTransform4f& to = places[place];
      rstl::vector< TUniqueId > parts;
      parts.reserve(set.size() - 1);
      static_cast< const CTemplateManagerGOC* >(manager)->GetAllEntitiesWithFlag(mgr, CEntityGOC::EEntityFlag(0),
                                                                                 parts);
      for (int j = 0; j < parts.size(); ++j) {
        CGameObjectComponent* const part = objects.ComponentById(parts[j]);
        if (part != nullptr && part->EntityGOC() != nullptr) {
          CEntityGOC& entity = *part->EntityGOC();
          const CTransform4f xf = to * (root.mTransform.GetInverse() * entity.Placement().mTransform);
          entity.SetTransform(xf);
          if (Properties< SLdrGenerator >().x48_) {
            entity.SetAreaTransform(xf);
          }
          ++i; // it is in the set too
        }
      }
    } else {
      ++i;
    }
    place = place + 1 < places.size() ? place + 1 : 0;
  }
}

void CGeneratorGOC::DeleteGenerated(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  for (const CGuid& object : mObjects) {
    const CUniqueIdEnumerator::TRange made = objects.GetUniqueIdListForEditorId(object);
    for (TEditorIdMap::const_iterator it = made.first; it != made.second; ++it) {
      const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(objects.GetComponentByIdEvenIfInLimbo(it->second));
      if (entity != nullptr && entity->GetGeneration().mGeneratorId == GetEntityUniqueId()) {
        objects.DeleteComponentRequest(it->second);
      }
    }
  }
  const CUniqueIdEnumerator::TRange deleters = objects.GetUniqueIdListForEditorId(mDeleterId);
  for (TEditorIdMap::const_iterator it = deleters.first; it != deleters.second; ++it) {
    objects.DeleteComponentRequest(it->second);
  }
  QueueScriptMsgs(skGeneratedDeleted, mgr);
}

CGeneratorDeleterGOC* CGeneratorGOC::CreateDeleter(CStateManager& mgr, const NGeneration::SGenerateOptions& options,
                                                   const rstl::memory_array< const TUniqueId >& set) {
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  RemapConnectionsToDeleter(mgr, set, id);
  int count = 0;
  for (const SConnection& connection : GetConnections()) {
    if (connection.mEvent == skSetDeleted) {
      ++count;
    }
  }
  rstl::vector< SConnection, SScriptAllocator > connections;
  if (count != 0) {
    connections.reserve(count);
    for (const SConnection& connection : GetConnections()) {
      if (connection.mEvent == skSetDeleted) {
        connections.push_back(connection);
        connections.back().mEvent = CGeneratorDeleterGOC::GetSetDeletedEvent();
      }
    }
  }
  CEntityGOC& entity = *EntityGOC();
  SScriptLinkList links;
  SLdrGeneratorDeleter* const properties = NEW SLdrGeneratorDeleter();
  properties->mGenerateDeleterOptions =
      SLdrGenerateDeleterOptions::MakeCopy(Properties< SLdrGenerator >().mGenerateDeleterOptions);
  SGOComponentInfo info(id, mDeleterId, entity.GetAreaAssetId(),
                        SGOComponentInfo::EActiveOnConstruction(int(options.x8a_)), rstl::move(connections),
                        rstl::move(links), rstl::auto_ptr< const SGOComponentProperties >(properties));
  CGeneratorDeleterGOC* const deleter = NEW CGeneratorDeleterGOC(info, set, options.mGeneration.x14_);
  if (Properties< SLdrGenerator >().x45_) {
    deleter->SetGeneratorId(GetUniqueId());
    deleter->SetPooledObjects(set);
  }
  mgr.ObjectManager().RegisterComponent(*deleter);
  entity.AddComponentRequest(mgr, *deleter);
  return deleter;
}

// What talks to the generator among the new objects means their deleter.
bool CGeneratorGOC::RemapConnectionsToDeleter(CStateManager& mgr, const rstl::memory_array< const TUniqueId >& set,
                                              TUniqueId deleterId) {
  bool changed = false;
  for (const TUniqueId id : set) {
    CEntityGOC* const entity = CEntityGOC::CastToPtr(mgr.ObjectManager().ComponentByIdEvenIfInLimbo(id));
    if (entity == nullptr) {
      continue;
    }
    changed |= RemapDeleterConnections(mgr, entity->ConnectionListOwnedCopy(), deleterId);
    for (const TUniqueId componentId : entity->GetComponentIds()) {
      if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentByIdEvenIfInLimbo(componentId)) {
        changed |= RemapDeleterConnections(mgr, component->ConnectionListOwnedCopy(), deleterId);
      }
    }
  }
  return changed;
}

bool CGeneratorGOC::RemapDeleterConnections(const CStateManager& mgr,
                                            rstl::vector< SConnection, SScriptAllocator >& connections,
                                            TUniqueId deleterId) {
  static const struct {
    NScriptMsg::EScriptAction mGenerators;
    NScriptMsg::EScriptAction mDeleters;
  } skActions[] = {
      {skDeleteMySet, CGeneratorDeleterGOC::GetDeleteMySetAction()},
      {skDeleteMySetAfterOneShots, CGeneratorDeleterGOC::GetDeleteMySetAfterOneShotsAction()},
      {skAddSenderAsOneShot, CGeneratorDeleterGOC::GetAddSenderAsOneShotAction()},
      {skRemoveSenderAsOneShot, CGeneratorDeleterGOC::GetRemoveSenderAsOneShotAction()},
  };
  bool changed = false;
  for (SConnection& connection : connections) {
    for (const auto& actions : skActions) {
      if (!(connection.mAction == actions.mGenerators)) {
        continue;
      }
      if (connection.mTarget.mEditorId == GetInstanceData().mEditorId) {
        connection.mTarget = SConnectionTarget(kInvalidEditorId, deleterId);
        connection.mAction = actions.mDeleters;
        changed = true;
      } else {
        CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(connection.mTarget);
        while (ids.HasNext()) {
          const CGameObjectComponent* const component =
              mgr.GetObjectManager().GetComponentByIdEvenIfInLimbo(ids.GetNext());
          if (component != nullptr && component->GetComponentType() == kGOC_Generator) {
            connection.mTarget = SConnectionTarget(kInvalidEditorId, kInvalidUniqueId); // another one's
          }
        }
      }
    }
  }
  return changed;
}

void CGeneratorGOC::GetGeneratedObjects(CStateManager& mgr, rstl::vector< TUniqueId >& out) const {
  for (const CGuid& object : mObjects) {
    const CUniqueIdEnumerator::TRange made = mgr.GetObjectManager().GetUniqueIdListForEditorId(object);
    for (TEditorIdMap::const_iterator it = made.first; it != made.second; ++it) {
      const CEntityGOC* const entity =
          CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentByIdEvenIfInLimbo(it->second));
      if (entity != nullptr && entity->GetGeneration().mGeneratorId == GetEntityUniqueId()) {
        rstl::make_room(out);
        out.push_back(entity->GetUniqueId());
      }
    }
  }
}

bool CGeneratorGOC::HasActiveDeleter(const CStateManager& mgr) const {
  rstl::vector< TUniqueId > deleters;
  EntityGOC()->GetAllComponentsByInterfaceType(mgr.GetObjectManager(), kCI_GeneratorDeleter, deleters);
  for (const TUniqueId id : deleters) {
    const CGameObjectComponent* const deleter = mgr.GetObjectManager().GetComponentById(id);
    if (deleter != nullptr && deleter->IsReallyActive()) {
      return true;
    }
  }
  return false;
}

void CGeneratorGOC::NotifyDeleterEnteringPool(TUniqueId id) {
  mPooledDeleters.reserve_by_double_for_push_back_if_overflowed();
  mPooledDeleters.push_back(id);
}

CGameObjectComponent* LoadGeneratorGOC(CInputStream& in, SGOComponentInfo& info) {
  return NScriptLoader::ConstructComponent< CGeneratorGOC >(in, info, CGuid(in));
}
