#pragma once

#include "rstl/optional_object.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGameOcclusionManager.hpp"
#include "MetroidPrime/Typedefs/AimTargeting/IAimTargeting.hpp"
#include "types.h"

class CAABox;
class CChar;
class CDataEnumValue;
class CAnimationUserEventRouter;
class CAudioSoundEffect;
class CEntityGOC;
class IProjectileGOC;
class CPhysicsObject;
class CStateManager;
class CTransform4f;

// Only what the actors use.
class CLiquidInhabitantGOC;

namespace NEntityUtils {
// How the running game finds an entity's character; the name of the type is a guess.
typedef const CChar* (*FEntityToCharacter)(const CStateManager& mgr, const CEntityGOC& entity);
void RegisterEntityToCharacterTranslator(FEntityToCharacter translate);
void UnregisterEntityToCharacterTranslator();

CAnimationUserEventRouter* AnimUserEventRouterFromEntity(CStateManager& mgr, const CEntityGOC& entity);
float GetYaw(const CEntityGOC& entity);
float GetPitch(const CEntityGOC& entity);
float GetRoll(const CEntityGOC& entity);
const CPhysicsObject* GetPhysicsObject(const CStateManager& mgr, const CEntityGOC& entity);
CPhysicsObject* PhysicsObject(CStateManager& mgr, const CEntityGOC& entity);
const CChar* GetCharacterFromEntity(const CStateManager& mgr, const CEntityGOC& entity);
CChar* CharacterFromEntity(CStateManager& mgr, const CEntityGOC& entity);
const CChar* GetCharacterFromEntityById(const CStateManager& mgr, TUniqueId id);
CChar* CharacterFromEntityById(CStateManager& mgr, TUniqueId id);
float GetBoxDistanceOutsideFrustum(const CStateManager& mgr, const CAABox& box);
bool IsBoxOnScreen(const CStateManager& mgr, const CAABox& box);
bool IsBoxOnScreenAndVisible(const CStateManager& mgr, const CAABox& box);
bool IsBoxFullyOnScreenAndVisible(const CStateManager& mgr, const CAABox& box);
const IProjectileGOC* GetProjectileGOC(const CStateManager& mgr, const CEntityGOC& entity);
IProjectileGOC* ProjectileGOC(CStateManager& mgr, const CEntityGOC& entity);
rstl::optional_object< CAABox > GetTouchBounds(const CEntityGOC& entity, const CStateManager& mgr);
CTransform4f GetScaledLocatorTransform(const CChar& character, const CEntityGOC& entity, int node);
CVector3f GetScaledLocatorTranslation(const CChar& character, const CEntityGOC& entity, int node);
CTransform4f GetLocatorWorldTransform(const CChar& character, const CEntityGOC& entity, int node);
CVector3f GetLocatorWorldTranslation(const CChar& character, const CEntityGOC& entity, int node);
bool IsOnScreen(const CStateManager& mgr, const CEntityGOC& entity);
bool IsOnScreenAndVisible(const CStateManager& mgr, const CEntityGOC& entity);
IAimTargeting::SAimTargetData CalculateAimTargetData(const CStateManager& mgr, const CEntityGOC& entity, int index,
                                                     float dt);
CVector3f GetOrbitTargetPosition(const CStateManager& mgr, const CEntityGOC& entity, int index, float dt);
CVector3f CalculateAimTargetPosition(const CStateManager& mgr, const CEntityGOC& entity, int index, float dt);
CAudioHandle PlaySoundByObjectId(const CEntityGOC& entity, const CObjectId& sound, float volume, float delay);
CAudioHandle Play3DSoundByObjectId(const CEntityGOC& entity, const CObjectId& sound, float volume);
CAudioHandle Play3DSoundByObjectId(const CEntityGOC& entity, const CVector3f& position, const CObjectId& sound,
                                   float volume);
CAudioHandle Play3DSound(const CEntityGOC& entity, const CAudioSoundEffect& sound, float volume);
CAudioHandle Play2DSound(const CEntityGOC& entity, const CAudioSoundEffect& sound, float volume);
CGameOcclusionManager::EVisibleState GetVisibleState(const CStateManager& mgr, const CAABox& box);
CGameOcclusionManager::EVisibleState GetVisibleState(const CStateManager& mgr, const CAABox& box, uint id);

enum EAreaFilter { kAF_CurrentArea, kAF_CurrentZone, kAF_Universe, kAF_UI, kAF_Any }; // the names are guesses
bool IsEntityInAreaFilter(const CStateManager& mgr, const CEntityGOC& entity, EAreaFilter filter);
bool IsEntityInCurrentArea(const CStateManager& mgr, const CEntityGOC& entity);
bool IsEntityInCurrentZone(const CStateManager& mgr, const CEntityGOC& entity);
bool IsEntityInUniverse(const CStateManager& mgr, const CEntityGOC& entity);
bool IsEntityInUI(const CStateManager& mgr, const CEntityGOC& entity);

TUniqueId GetFirstEntityUniqueIdForDataEnum(const CStateManager& mgr, const CDataEnumValue& value);
const CEntityGOC* GetFirstEntityForDataEnum(const CStateManager& mgr, const CDataEnumValue& value);
CEntityGOC* FirstEntityForDataEnum(CStateManager& mgr, const CDataEnumValue& value);
struct SSortByDistancePredicate { // the names of the fields are guesses
  inline SSortByDistancePredicate(const CVector3f& position, const CStateManager& mgr) : mPosition(position), mMgr(&mgr) {}
  bool operator()(const TUniqueId& a, const TUniqueId& b) const; // of components; one that is gone is last

  CVector3f mPosition;
  const CStateManager* mMgr;
};
const CLiquidInhabitantGOC* GetLiquidInhabitantGOC(const CStateManager& mgr, const CEntityGOC& entity);
CLiquidInhabitantGOC* LiquidInhabitantGOC(CStateManager& mgr, const CEntityGOC& entity);
} // namespace NEntityUtils
