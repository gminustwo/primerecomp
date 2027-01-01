#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CValidConnectionPredicate.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/NRenderGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"

class CChar;
class CEntityGOC;
class CGameObjectComponent;
class CSceneProxy;
class CStateManager;
struct SLdrObjectTypeFilter;
class CGuid;
class CTransform4f;
class CVector3f;
class IRenderMethodVisitorNc;

// Only what the typedefs use. The creature is some kind of component.
namespace NGOCUtils {
const CChar* GetCharacterForComponentId(TUniqueId id, const CStateManager& mgr);
const CEntityGOC* GetRepresentativeEntity(TUniqueId id, const CStateManager& mgr);
CEntityGOC* RepresentativeEntity(TUniqueId id, CStateManager& mgr);
bool is_linked_to_representative_entity(const CStateManager& mgr, const CGameObjectComponent& component,
                                        NScriptMsg::EScriptLink link, const CEntityGOC& entity);
bool IsPlayer(TUniqueId id, const CStateManager& mgr);
CEntityGOC* GetEntityGOCByPhysicsId(TPhysicsObjectId id, const CStateManager& mgr);
const rstl::ncrc_ptr< CSceneProxy >& get_render_scene(const CStateManager& mgr, const CGameObjectComponent& component,
                                                      NRenderGOC::ERenderTargetScene scene);
const CGameObjectComponent* GetCreatureBaseGOCById(TUniqueId id, const CStateManager& mgr);
CGameObjectComponent* CreatureBaseGOCById(TUniqueId id, CStateManager& mgr);
// Objects of one set name each other by their editor ids: turns those in their connections into the new objects' ids.
void remap_connections_to_uniqueIds(const rstl::growable_reserved_vector< CGameObjectComponent*, 16 >& components,
                                    NGeneration::EGenerationMode mode);

class CIsActiveGOCPredicate : public CValidConnectionPredicate {
public:
  bool IsValid(const CStateManagerObject& objects, TUniqueId id) const override;
};
class CIsUniqueIdPredicate : public CValidConnectionPredicate {
public:
  explicit CIsUniqueIdPredicate(TUniqueId id);
  bool IsValid(const CStateManagerObject& objects, TUniqueId id) const override;

private:
  TUniqueId mId;
};
bool ObjectPassesFilter(const CStateManager& mgr, const CEntityGOC& entity,
                        const SLdrObjectTypeFilter& filter);
CTransform4f build_interpolated_transform_no_scale(const CGameObjectComponent& from,
                                                   const CGameObjectComponent& to, float t);
const CGameObjectComponent* GetCreatureBaseGOCByEntityGOC(const CEntityGOC& entity, const CStateManager& mgr);
CGameObjectComponent* CreatureBaseGOCByEntityGOC(CEntityGOC& entity, CStateManager& mgr);
CChar* CharacterForComponentId(TUniqueId id, CStateManager& mgr);
CEntityGOC* EntityGOCByPhysicsId(TPhysicsObjectId id, const CStateManager& mgr);
bool IsComponentOfType(const CStateManager& mgr, TUniqueId id, EGOComponentType type);
bool IsComponentOfType(const CGameObjectComponent& component, EGOComponentType type);
bool is_linked_to_component(const CGameObjectComponent& component, NScriptMsg::EScriptLink link,
                            const CGameObjectComponent& other);
bool is_editor_id_generated(const CStateManager& mgr, const CGuid& id);
void set_touch_bounds_from_render_bounds(CStateManagerObject& objects, TUniqueId touchable, TUniqueId render,
                                         const CVector3f& padding);
void connect_think(CGameObjectComponent& component,
                   TGOCSlotHandleMemFun< CGameObjectComponent, CStateManager&, const float >& slot);
// Whether all linked objects are there.
bool visit_render_methods_nc(CStateManager& mgr, const CGameObjectComponent& component, NScriptMsg::EScriptLink link,
                             IRenderMethodVisitorNc& visitor);
bool visit_render_methods_in_entity_nc(CStateManager& mgr, CGameObjectComponent& component,
                                       IRenderMethodVisitorNc& visitor);
} // namespace NGOCUtils
