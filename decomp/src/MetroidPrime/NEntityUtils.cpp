#include "MetroidPrime/NEntityUtils.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CAnimationUserEventRouterGOC.hpp"
#include "MetroidPrime/Components/CLiquidInhabitantGOC.hpp"
#include "MetroidPrime/Components/COrbitTargetGOC.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/IAimTargetGOC.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/ncrc_ptr.hpp"

namespace NEntityUtils {
// The names of these are guesses.
static const EGOComponentType skDynamicCollisionType = EGOComponentType(0x21c57d2b);
static const EGOComponentType skOrbitTargetType = EGOComponentType(0xceafd99c);
static const EGOComponentType skAnimationControllerType = EGOComponentType(0xbca078f7);
static const EGOComponentType skAnimationUserEventRouterType = EGOComponentType(0x917fd37d);
static const EComponentInterfaceType skPhysicsInterface = EComponentInterfaceType(0xfbbdacd);
static const EComponentInterfaceType skTouchableInterface = EComponentInterfaceType(0x3f069be4);
static const EComponentInterfaceType skAimTargetInterface = EComponentInterfaceType(0x646bb281);
static const EComponentInterfaceType skLiquidInhabitantInterface = EComponentInterfaceType(0x3449a5df);
static const EComponentInterfaceType skProjectileInterface = EComponentInterfaceType(0x49ad3e69);
static const EComponentInterfaceType skRenderInterface = EComponentInterfaceType(0xdf31ec16);

FEntityToCharacter sfpTranslateEntityToCharacter = nullptr;

static inline const ITouchableGOC* GetTouchableGOC(const CStateManager& mgr, const CEntityGOC& entity) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const component =
      objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, skTouchableInterface));
  return component != nullptr && component->GetInterfaceType() == skTouchableInterface
             ? static_cast< const ITouchableGOC* >(component)
             : nullptr;
}

// What is touched, or a little box where the entity is.
static inline CAABox GetBoundsOrPoint(const CStateManager& mgr, const CEntityGOC& entity) {
  if (const ITouchableGOC* const touchable = GetTouchableGOC(mgr, entity)) {
    return touchable->GetTouchBounds(mgr);
  }
  const CVector3f& position = entity.Placement().mTranslation;
  return CAABox(position - CVector3f(0.1f, 0.1f, 0.1f), position + CVector3f(0.1f, 0.1f, 0.1f));
}

CVector3f GetOrbitTargetPosition(const CStateManager& mgr, const CEntityGOC& entity, int index, float dt) {
  CVector3f position = entity.Placement().mTranslation;
  if (const CPhysicsObject* const object = GetPhysicsObject(mgr, entity)) {
    position = dt > 0.f ? object->PredictMotionState(*mgr.PhysicsWorld(), dt).GetTranslation()
                        : object->GetState().GetTranslation();
  }
  const TUniqueId id = entity.GetFirstComponentByComponentType(skOrbitTargetType);
  if (id != kInvalidUniqueId) {
    if (const COrbitTargetGOC* const target = static_cast< const COrbitTargetGOC* >(
            const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id))) {
      position += target->GetOrbitPosition(mgr, index) - entity.Placement().mTranslation;
    }
  }
  return position;
}

const CPhysicsObject* GetPhysicsObject(const CStateManager& mgr, const CEntityGOC& entity) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  TUniqueId id = entity.GetFirstComponentByComponentType(skDynamicCollisionType);
  if (id == kInvalidUniqueId) {
    id = entity.GetFirstComponentByInterfaceType(objects, skPhysicsInterface);
  }
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  if (component != nullptr && component->GetInterfaceType() == skPhysicsInterface) {
    return static_cast< const IPhysicsGOC* >(component)->GetPhysicsObject(mgr);
  }
  return nullptr;
}

IAimTargeting::SAimTargetData CalculateAimTargetData(const CStateManager& mgr, const CEntityGOC& entity, int index,
                                                     float dt) {
  const TUniqueId id = entity.GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skAimTargetInterface);
  if (id != kInvalidUniqueId) {
    if (const IAimTargetGOC* const target = static_cast< const IAimTargetGOC* >(
            const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id))) {
      return target->CalculateAimTargetData(mgr, index, dt);
    }
  }
  const CVector3f position = GetOrbitTargetPosition(mgr, entity, index, dt);
  CVector3f velocity = CVector3f(0.f, 0.f, 0.f);
  if (const CPhysicsObject* const object = GetPhysicsObject(mgr, entity)) {
    velocity = object->GetState().GetVelocity();
  }
  return {position, velocity, CVector3f(0.f, 0.f, 0.f)};
}

CVector3f CalculateAimTargetPosition(const CStateManager& mgr, const CEntityGOC& entity, int index, float dt) {
  return CalculateAimTargetData(mgr, entity, index, dt).mPosition;
}

float GetYaw(const CEntityGOC& entity) {
  return CEulerAngles::GetYaw_FromTransform4f(entity.Placement().mTransform, CEulerAngles::kN_Yes).AsRadians();
}

float GetPitch(const CEntityGOC& entity) {
  return CEulerAngles::GetPitch_FromTransform4f(entity.Placement().mTransform, CEulerAngles::kN_Yes).AsRadians();
}

float GetRoll(const CEntityGOC& entity) {
  return CEulerAngles::GetRoll_FromTransform4f(entity.Placement().mTransform, CEulerAngles::kN_Yes).AsRadians();
}

CAudioHandle PlaySoundByObjectId(const CEntityGOC& entity, const CObjectId& sound, float volume, float delay) {
  if (sound == gkInvalidAssetId) {
    return CAudioHandle::NullHandle();
  }
  const CObjectId& area = entity.GetAreaAssetId();
  const TLockedToken< CAudioSoundEffect > effect(
      gpResourceStore->GetObj(CObjectTag(CAudioSoundEffect::ResType(), sound, area, nullptr)));
  NAudioManager::SSoundParameters parms;
  parms.mAreaAssetId = area;
  parms.mOwnerId = entity.GetUniqueId().GetRaw();
  parms.x24_ = volume;
  parms.x30_ = delay;
  return effect->Play(parms);
}

CAudioHandle Play3DSoundByObjectId(const CEntityGOC& entity, const CObjectId& sound, float volume) {
  return Play3DSoundByObjectId(entity, entity.Placement().mTranslation, sound, volume);
}

CAudioHandle Play3DSoundByObjectId(const CEntityGOC& entity, const CVector3f& position, const CObjectId& sound,
                                   float volume) {
  if (sound == gkInvalidAssetId) {
    return CAudioHandle::NullHandle();
  }
  const CObjectId& area = entity.GetAreaAssetId();
  const TLockedToken< CAudioSoundEffect > effect(
      gpResourceStore->GetObj(CObjectTag(CAudioSoundEffect::ResType(), sound, area, nullptr)));
  NAudioManager::SSoundParameters parms;
  parms.mRoutingMode = NAudioManager::kRM_Unknown4;
  parms.mAreaAssetId = area;
  parms.mOwnerId = entity.GetUniqueId().GetRaw();
  parms.x24_ = volume;
  parms.mTransform = CTransform4f::Translate(position);
  parms.x40_ = entity.Placement().mScale.Magnitude();
  return effect->Play(parms);
}

CAudioHandle Play3DSound(const CEntityGOC& entity, const CAudioSoundEffect& sound, float volume) {
  NAudioManager::SSoundParameters parms;
  parms.mRoutingMode = NAudioManager::kRM_Unknown4;
  parms.mAreaAssetId = entity.GetAreaAssetId();
  parms.x24_ = volume;
  parms.mOwnerId = entity.GetUniqueId().GetRaw();
  parms.mTransform = entity.Placement().mTransform;
  parms.x40_ = entity.Placement().mScale.Magnitude();
  return sound.Play(parms);
}

CAudioHandle Play2DSound(const CEntityGOC& entity, const CAudioSoundEffect& sound, float volume) {
  NAudioManager::SSoundParameters parms;
  parms.mAreaAssetId = entity.GetAreaAssetId();
  parms.x24_ = volume;
  parms.x30_ = 0.f;
  parms.mOwnerId = entity.GetUniqueId().GetRaw();
  return sound.Play(parms);
}

bool CIsValidEntityPredicate::IsValid(const CStateManagerObject& objects, TUniqueId id) const {
  return CEntityGOC::CastToConstPtr(objects.GetComponentById(id)) != nullptr;
}

bool CIsActiveEntityPredicate::IsValid(const CStateManagerObject& objects, TUniqueId id) const {
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  return component != nullptr && component->EntityGOC() != nullptr && component->EntityGOC()->IsReallyActive();
}

CIsActiveEntityAndNotEqualPredicate::CIsActiveEntityAndNotEqualPredicate(TUniqueId id) : mId(id) {}

bool CIsActiveEntityAndNotEqualPredicate::IsValid(const CStateManagerObject& objects, TUniqueId id) const {
  if (mId == id) {
    return false;
  }
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  return component != nullptr && component->EntityGOC() != nullptr && component->EntityGOC()->IsReallyActive();
}

bool CIsActiveIgnoreLayerStateEntityPredicate::IsValid(const CStateManagerObject& objects, TUniqueId id) const {
  const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(objects.GetComponentById(id));
  return entity != nullptr && entity->IsReallyActiveButForLayer();
}

bool SSortByDistancePredicate::operator()(const TUniqueId& a, const TUniqueId& b) const {
  const CGameObjectComponent* const first = mMgr->GetObjectManager().GetComponentById(a);
  const CEntityGOC* const firstEntity = first != nullptr ? first->EntityGOC() : nullptr;
  const CGameObjectComponent* const second = mMgr->GetObjectManager().GetComponentById(b);
  const CEntityGOC* const secondEntity = second != nullptr ? second->EntityGOC() : nullptr;
  if (firstEntity == nullptr) {
    return secondEntity != nullptr;
  }
  if (secondEntity == nullptr) {
    return false;
  }
  return (firstEntity->Placement().mTranslation - mPosition).MagSquared() <
         (secondEntity->Placement().mTranslation - mPosition).MagSquared();
}

CTransform4f GetScaledLocatorTransform(const CChar& character, const CEntityGOC& entity, int node) {
  return character.GetTransform(node);
}

CVector3f GetScaledLocatorTranslation(const CChar& character, const CEntityGOC& entity, int node) {
  return character.GetOffset(node);
}

CTransform4f GetLocatorWorldTransform(const CChar& character, const CEntityGOC& entity, int node) {
  return character.GetTransform(node).AsOrthonormalized();
}

CVector3f GetLocatorWorldTranslation(const CChar& character, const CEntityGOC& entity, int node) {
  return character.GetOffset(node);
}

rstl::optional_object< CAABox > GetTouchBounds(const CEntityGOC& entity, const CStateManager& mgr) {
  if (const ITouchableGOC* const touchable = GetTouchableGOC(mgr, entity)) {
    return touchable->GetTouchBounds(mgr);
  }
  return rstl::optional_object< CAABox >();
}

const CLiquidInhabitantGOC* GetLiquidInhabitantGOC(const CStateManager& mgr, const CEntityGOC& entity) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  return CLiquidInhabitantGOC::CastToConstPtr(
      objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, skLiquidInhabitantInterface)));
}

CLiquidInhabitantGOC* LiquidInhabitantGOC(CStateManager& mgr, const CEntityGOC& entity) {
  CStateManagerObject& objects = mgr.ObjectManager();
  return CLiquidInhabitantGOC::CastToPtr(
      objects.ComponentById(entity.GetFirstComponentByInterfaceType(objects, skLiquidInhabitantInterface)));
}

const IProjectileGOC* GetProjectileGOC(const CStateManager& mgr, const CEntityGOC& entity) {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const component =
      objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, skProjectileInterface));
  return component != nullptr && component->GetInterfaceType() == skProjectileInterface
             ? static_cast< const IProjectileGOC* >(component)
             : nullptr;
}

IProjectileGOC* ProjectileGOC(CStateManager& mgr, const CEntityGOC& entity) {
  CStateManagerObject& objects = mgr.ObjectManager();
  CGameObjectComponent* const component =
      objects.ComponentById(entity.GetFirstComponentByInterfaceType(objects, skProjectileInterface));
  return component != nullptr && component->GetInterfaceType() == skProjectileInterface
             ? static_cast< IProjectileGOC* >(component)
             : nullptr;
}

CPhysicsObject* PhysicsObject(CStateManager& mgr, const CEntityGOC& entity) {
  return const_cast< CPhysicsObject* >(GetPhysicsObject(mgr, entity));
}

float GetBoxDistanceOutsideFrustum(const CStateManager& mgr, const CAABox& box) {
  return mgr.DisplayManager()->GetCameraFrustumForVisibility(mgr)->BoxDistanceOutsideFrustum(box);
}

bool IsBoxOnScreen(const CStateManager& mgr, const CAABox& box) {
  return mgr.DisplayManager()->GetCameraFrustumForVisibility(mgr)->BoxInFrustumPlanes(box);
}

bool IsOnScreen(const CStateManager& mgr, const CEntityGOC& entity) {
  return IsBoxOnScreen(mgr, GetBoundsOrPoint(mgr, entity));
}

bool IsOnScreenAndVisible(const CStateManager& mgr, const CEntityGOC& entity) {
  return IsBoxOnScreenAndVisible(mgr, GetBoundsOrPoint(mgr, entity));
}

bool IsBoxOnScreenAndVisible(const CStateManager& mgr, const CAABox& box) {
  return mgr.OcclusionManager()->IsVisible(mgr, box);
}

bool IsBoxFullyOnScreenAndVisible(const CStateManager& mgr, const CAABox& box) {
  return mgr.OcclusionManager()->IsFullyVisible(mgr, box);
}

CGameOcclusionManager::EVisibleState GetVisibleState(const CStateManager& mgr, const CAABox& box) {
  return mgr.OcclusionManager()->GetVisibleState(mgr, box);
}

CGameOcclusionManager::EVisibleState GetVisibleState(const CStateManager& mgr, const CAABox& box, uint id) {
  return mgr.OcclusionManager()->GetVisibleState(mgr, box, id);
}

CChar* CharacterFromEntity(CStateManager& mgr, const CEntityGOC& entity) {
  return const_cast< CChar* >(GetCharacterFromEntity(mgr, entity));
}

const CChar* GetCharacterFromEntity(const CStateManager& mgr, const CEntityGOC& entity) {
  if (const IRenderMethod* const method = entity.GetFirstRenderMethod(mgr)) {
    return method->GetCharacter();
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  if (const CRenderGOC* const render = CRenderGOC::CastToConstPtr(
          objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, skRenderInterface)))) {
    const IRenderMethod* const method = render->GetRenderMethod();
    return method != nullptr ? method->GetCharacter() : nullptr;
  }
  return sfpTranslateEntityToCharacter != nullptr ? sfpTranslateEntityToCharacter(mgr, entity) : nullptr;
}

CChar* CharacterFromEntityById(CStateManager& mgr, TUniqueId id) {
  return const_cast< CChar* >(GetCharacterFromEntityById(mgr, id));
}

const CChar* GetCharacterFromEntityById(const CStateManager& mgr, TUniqueId id) {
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

CAnimationUserEventRouter* AnimUserEventRouterFromEntity(CStateManager& mgr, const CEntityGOC& entity) {
  const TUniqueId controllerId = entity.GetFirstComponentByComponentType(skAnimationControllerType);
  if (controllerId != kInvalidUniqueId) {
    if (CAnimationControllerGOC* const controller =
            static_cast< CAnimationControllerGOC* >(mgr.ObjectManager().ComponentById(controllerId))) {
      return &controller->UserEventRouter();
    }
  }
  const TUniqueId routerId = entity.GetFirstComponentByComponentType(skAnimationUserEventRouterType);
  if (routerId == kInvalidUniqueId) {
    return nullptr;
  }
  CAnimationUserEventRouterGOC* const router =
      static_cast< CAnimationUserEventRouterGOC* >(mgr.ObjectManager().ComponentById(routerId));
  return router != nullptr ? &router->Router() : nullptr;
}

bool IsEntityInAreaFilter(const CStateManager& mgr, const CEntityGOC& entity, EAreaFilter filter) {
  switch (filter) {
  case kAF_CurrentArea:
    return mgr.GetType() == NStateManager::EStateManagerType(1) && IsEntityInCurrentArea(mgr, entity);
  case kAF_CurrentZone:
    return mgr.GetType() == NStateManager::EStateManagerType(1) && IsEntityInCurrentZone(mgr, entity);
  case kAF_Universe:
    return mgr.GetType() == NStateManager::EStateManagerType(1) && IsEntityInUniverse(mgr, entity);
  case kAF_UI:
    return IsEntityInUI(mgr, entity);
  case kAF_Any:
    return true;
  }
  return false;
}

bool IsEntityInCurrentArea(const CStateManager& mgr, const CEntityGOC& entity) {
  return entity.GetAreaId() == mgr.AreaManager()->GetCurrentAreaId();
}

bool IsEntityInCurrentZone(const CStateManager& mgr, const CEntityGOC& entity) {
  const CGameArea* const zone = entity.GetArea();
  const CGameAreaManager& areas = *mgr.AreaManager();
  if (zone->GetRoomType() == NGameArea::kRT_Zone) {
    for (const CGameArea* area = areas.GetCurrentArea().get(); area != nullptr;
         area = areas.GetLoadedAreaByAssetId(area->GetParentAssetId()).get()) {
      if (area == zone) {
        return true;
      }
    }
  }
  return false;
}

bool IsEntityInUniverse(const CStateManager& mgr, const CEntityGOC& entity) {
  return entity.GetArea()->GetRoomType() == NGameArea::kRT_Unknown2;
}

bool IsEntityInUI(const CStateManager& mgr, const CEntityGOC& entity) {
  const NGameArea::ERoomType type = entity.GetArea()->GetRoomType();
  return type >= NGameArea::kRT_Ui3 && type <= NGameArea::kRT_Ui5;
}

TUniqueId GetFirstEntityUniqueIdForDataEnum(const CStateManager& mgr, const CDataEnumValue& value) {
  return mgr.AreaManager()->GetFirstEntityUniqueIdForDataEnum(value);
}

const CEntityGOC* GetFirstEntityForDataEnum(const CStateManager& mgr, const CDataEnumValue& value) {
  return CEntityGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(GetFirstEntityUniqueIdForDataEnum(mgr, value)));
}

CEntityGOC* FirstEntityForDataEnum(CStateManager& mgr, const CDataEnumValue& value) {
  return CEntityGOC::CastToPtr(mgr.ObjectManager().ComponentById(GetFirstEntityUniqueIdForDataEnum(mgr, value)));
}

void RegisterEntityToCharacterTranslator(FEntityToCharacter translate) { sfpTranslateEntityToCharacter = translate; }

void UnregisterEntityToCharacterTranslator() { sfpTranslateEntityToCharacter = nullptr; }
} // namespace NEntityUtils
