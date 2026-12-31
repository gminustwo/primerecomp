#include "MetroidPrime/NGOCUtils.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/CCameraProxyGOC.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/IProxyGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrObjectTypeFilter.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/vector.hpp"

namespace NGOCUtils {
// The names of these are guesses.
static const EGOComponentType skCreatureBaseType = EGOComponentType(0x986ad9ea);
static const EGOComponentType skCameraProxyType = EGOComponentType(0x5e3f39ee);
static const EComponentInterfaceType skProxyInterface = EComponentInterfaceType(0x5650b971);
static const EComponentInterfaceType skTouchableInterface = EComponentInterfaceType(0x3f069be4);

const rstl::ncrc_ptr< CSceneProxy >& get_render_scene(const CStateManager& mgr, const CGameObjectComponent& component,
                                                      NRenderGOC::ERenderTargetScene scene) {
  if (scene == NRenderGOC::kRTS_Perspective) {
    if (mgr.GetType() != NStateManager::EStateManagerType(1)) {
      return static_cast< const CUISceneManager* >(mgr.SceneManager())->GetPerspectiveScene();
    }
  } else if (scene == NRenderGOC::kRTS_Orthographic && mgr.GetType() != NStateManager::EStateManagerType(1)) {
    return static_cast< const CUISceneManager* >(mgr.SceneManager())->GetOrthographicScene();
  }
  return component.EntityGOC()->GetArea()->GetSceneProxy();
}

// Whose editor id it is, among the new objects.
static inline void RemapTarget(SConnectionTarget& target, const CGuid* ids,
                               const rstl::growable_reserved_vector< CGameObjectComponent*, 16 >& components, int count) {
  for (int i = 0; i < count; ++i) {
    if (ids[i] == target.mEditorId) {
      target.mUniqueId = components[i]->GetUniqueId();
      break;
    }
  }
}

void remap_connections_to_uniqueIds(const rstl::growable_reserved_vector< CGameObjectComponent*, 16 >& components,
                                    NGeneration::EGenerationMode mode) {
  const int count = components.size();
  CGuid* const ids = static_cast< CGuid* >(__builtin_alloca(sizeof(CGuid) * count));
  for (int i = 0; i < count; ++i) {
    ids[i] = components[i]->GetInstanceData().mEditorId;
  }
  for (int i = 0; i < components.size(); ++i) {
    CGameObjectComponent* const component = components[i];
    if (component == nullptr) {
      continue;
    }
    SGOComponentInstanceData& data = const_cast< SGOComponentInstanceData& >(component->GetInstanceData());
    for (SConnection& connection : data.mConnections) {
      if (mode == NGeneration::kGM_Pooled || connection.mTarget.mUniqueId == kInvalidUniqueId) {
        RemapTarget(connection.mTarget, ids, components, count);
      }
    }
    for (SScriptLink& link : data.mLinks) {
      if (mode == NGeneration::kGM_Pooled || link.mTarget.mUniqueId == kInvalidUniqueId) {
        RemapTarget(link.mTarget, ids, components, count);
      }
    }
  }
}

bool CIsActiveGOCPredicate::IsValid(const CStateManagerObject& objects, TUniqueId id) const {
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  return component != nullptr && component->IsReallyActive();
}

CIsUniqueIdPredicate::CIsUniqueIdPredicate(TUniqueId id) : mId(id) {}

bool CIsUniqueIdPredicate::IsValid(const CStateManagerObject& objects, TUniqueId id) const { return mId == id; }

void set_touch_bounds_from_render_bounds(CStateManagerObject& objects, TUniqueId touchable, TUniqueId render,
                                         const CVector3f& padding) {
  CGameObjectComponent* const component = objects.ComponentById(touchable);
  if (component == nullptr || component->GetInterfaceType() != skTouchableInterface) {
    return;
  }
  const CRenderGOC* const renderGoc = CRenderGOC::CastToConstPtr(objects.GetComponentById(render));
  if (renderGoc != nullptr && renderGoc->GetRenderMethod() != nullptr) {
    static_cast< ITouchableGOC* >(component)
        ->SetBoundingBox(renderGoc->GetRenderMethod()->GetBindPoseRenderModelBounds().MakePaddedAABox(padding));
  }
}

bool visit_render_methods_nc(CStateManager& mgr, const CGameObjectComponent& component, NScriptMsg::EScriptLink link,
                             IRenderMethodVisitorNc& visitor) {
  rstl::vector< TUniqueId > ids;
  component.FindLinkedObjects(mgr.GetObjectManager(), link, ids);
  bool found = true;
  for (const TUniqueId id : ids) {
    CGameObjectComponent* const linked = mgr.ObjectManager().ComponentById(id);
    if (linked != nullptr && linked->EntityGOC() != nullptr) {
      linked->EntityGOC()->VisitRenderMethodsNc(mgr, visitor);
    } else {
      found = false;
    }
  }
  return found;
}

bool visit_render_methods_in_entity_nc(CStateManager& mgr, CGameObjectComponent& component,
                                       IRenderMethodVisitorNc& visitor) {
  component.EntityGOC()->VisitRenderMethodsNc(mgr, visitor);
  return true;
}

bool is_linked_to_component(const CGameObjectComponent& component, NScriptMsg::EScriptLink link,
                            const CGameObjectComponent& other) {
  for (const SScriptLink& each : component.GetInstanceData().mLinks) {
    if (each.mLink != link) {
      continue;
    }
    if (each.mTarget.mUniqueId == kInvalidUniqueId) {
      if (each.mTarget.mEditorId == other.GetInstanceData().mEditorId) {
        return true;
      }
    } else if (each.mTarget.mUniqueId == other.GetUniqueId()) {
      return true;
    }
  }
  return false;
}

bool is_linked_to_representative_entity(const CStateManager& mgr, const CGameObjectComponent& component,
                                        NScriptMsg::EScriptLink link, const CEntityGOC& entity) {
  for (const SScriptLink& each : component.GetInstanceData().mLinks) {
    if (each.mLink != link) {
      continue;
    }
    CUniqueIdEnumerator ids = mgr.GetObjectManager().GetUniqueIdListForConnection(each.mTarget);
    while (ids.HasNext()) {
      const CEntityGOC* const linked = GetRepresentativeEntity(ids.GetNext(), mgr);
      if (linked != nullptr && linked->GetUniqueId() == entity.GetUniqueId()) {
        return true;
      }
    }
  }
  return false;
}

const CEntityGOC* GetRepresentativeEntity(TUniqueId id, const CStateManager& mgr) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  if (component == nullptr) {
    return nullptr;
  }
  const CEntityGOC* const entity = component->EntityGOC();
  if (entity == nullptr) {
    return nullptr;
  }
  if (entity->HasAnyFlag(2)) {
    if (const CCameraProxyGOC* const camera = static_cast< const CCameraProxyGOC* >(
            objects.GetComponentById(entity->GetFirstComponentByComponentType(skCameraProxyType)))) {
      if (const CEntityGOC* const underlying = camera->GetUnderlyingEntityGOC(mgr)) {
        return underlying;
      }
    }
    if (const IProxyGOC* const proxy = static_cast< const IProxyGOC* >(
            objects.GetComponentById(entity->GetFirstComponentByInterfaceType(objects, skProxyInterface)))) {
      if (const CEntityGOC* const represented = proxy->GetRepresentativeEntity(mgr)) {
        return represented;
      }
    }
  }
  return entity;
}

bool is_editor_id_generated(const CStateManager& mgr, const CGuid& id) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const component = objects.GetComponentById(objects.GetUniqueIdForEditorId(id));
  return component != nullptr && component->EntityGOC() != nullptr &&
         component->EntityGOC()->GetArea()->IsGeneratedObject(id);
}

CTransform4f build_interpolated_transform_no_scale(const CGameObjectComponent& from, const CGameObjectComponent& to,
                                                   float t) {
  const CQuaternion start = CQuaternion::FromMatrix(from.EntityGOC()->Placement().mTransform);
  const CQuaternion end = CQuaternion::FromMatrix(to.EntityGOC()->Placement().mTransform);
  const CQuaternion rotation = CQuaternion::Slerp(start, end, t);
  const CVector3f& first = from.EntityGOC()->Placement().mTranslation;
  const CVector3f& last = to.EntityGOC()->Placement().mTranslation;
  const float rest = 1.f - t;
  return rotation.BuildTransform4f(first * rest + last * t);
}

CEntityGOC* GetEntityGOCByPhysicsId(TPhysicsObjectId id, const CStateManager& mgr) {
  if (const CPhysicsObject* const object = mgr.PhysicsWorld()->GetPhysicsObjectById(id)) {
    if (const CGameObjectComponent* const component =
            mgr.GetObjectManager().GetComponentById(object->GetScriptObjectId())) {
      return component->EntityGOC();
    }
  }
  return nullptr;
}

CEntityGOC* EntityGOCByPhysicsId(TPhysicsObjectId id, const CStateManager& mgr) {
  return GetEntityGOCByPhysicsId(id, mgr);
}

const CGameObjectComponent* GetCreatureBaseGOCByEntityGOC(const CEntityGOC& entity, const CStateManager& mgr) {
  if (!entity.HasAnyFlag(0x100)) {
    return nullptr;
  }
  const TUniqueId id = entity.GetFirstComponentByComponentType(skCreatureBaseType);
  return id != kInvalidUniqueId ? const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id) : nullptr;
}

CGameObjectComponent* CreatureBaseGOCByEntityGOC(CEntityGOC& entity, CStateManager& mgr) {
  return const_cast< CGameObjectComponent* >(GetCreatureBaseGOCByEntityGOC(entity, mgr));
}

const CGameObjectComponent* GetCreatureBaseGOCById(TUniqueId id, const CStateManager& mgr) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr && component->EntityGOC() != nullptr
             ? GetCreatureBaseGOCByEntityGOC(*component->EntityGOC(), mgr)
             : nullptr;
}

CGameObjectComponent* CreatureBaseGOCById(TUniqueId id, CStateManager& mgr) {
  return const_cast< CGameObjectComponent* >(GetCreatureBaseGOCById(id, mgr));
}

bool IsPlayer(TUniqueId id, const CStateManager& mgr) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr && component->EntityGOC() != nullptr && component->EntityGOC()->IsPlayer();
}

const CChar* GetCharacterForComponentId(TUniqueId id, const CStateManager& mgr) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  if (const CRenderGOC* const render = CRenderGOC::CastToConstPtr(objects.GetComponentById(id))) {
    const IRenderMethod* const method = render->GetRenderMethod();
    return method != nullptr ? method->GetCharacter() : nullptr;
  }
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
  if (entity == nullptr) {
    return nullptr;
  }
  const IRenderMethod* const method = entity->GetFirstRenderMethod(mgr);
  return method != nullptr ? method->GetCharacter() : nullptr;
}

CChar* CharacterForComponentId(TUniqueId id, CStateManager& mgr) {
  return const_cast< CChar* >(GetCharacterForComponentId(id, mgr));
}

CEntityGOC* RepresentativeEntity(TUniqueId id, CStateManager& mgr) {
  return const_cast< CEntityGOC* >(GetRepresentativeEntity(id, mgr));
}

bool IsComponentOfType(const CStateManager& mgr, TUniqueId id, EGOComponentType type) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr && component->GetComponentType() == type;
}

bool IsComponentOfType(const CGameObjectComponent& component, EGOComponentType type) {
  return component.GetComponentType() == type;
}

bool ObjectPassesFilter(const CStateManager& mgr, const CEntityGOC& entity, const SLdrObjectTypeFilter& filter) {
  return filter.x0_ && entity.IsPlayer();
}

void connect_think(CGameObjectComponent& component,
                   TGOCSlotHandleMemFun< CGameObjectComponent, CStateManager&, const float >& slot) {
  component.EntityGOC()->GetArea()->Think().Connect(slot);
}
} // namespace NGOCUtils
