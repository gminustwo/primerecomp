#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAABox;
class CCollisionContact;
class CCollisionInfoList;
class CCreatureMovementGOC;
class CDamageInfo;
class CDynamicActorCollisionGOC;
class CEntityGOC;
class CGameObjectComponent;
class CStateManager;

// Where something is hit. Only what the reactions use; the values' names are unknown.
namespace NContactUtils {
bool IsValidForCompositeBoundsInclusion(const CStateManager& mgr, const TUniqueId& id);
bool IsValidForWorldInteraction(const CStateManager& mgr, const CEntityGOC* entity);
bool IsContactAboveStepupHeight(const CStateManager& mgr, const CCollisionContact& contact,
                                const CCollisionInfoList& list, const CDynamicActorCollisionGOC& collision);
// 1 above, 2 below, 3 in front, 4 behind, 5 to the right, 6 to the left, 7 to 10 between those four.
enum EContactZone { kCZ_None = -1, kCZ_Unknown0, kCZ_Unknown1, kCZ_Unknown2, kCZ_Unknown3, kCZ_Unknown4,
                    kCZ_Unknown5, kCZ_Unknown6, kCZ_Unknown7, kCZ_Unknown8, kCZ_Unknown9, kCZ_Unknown10,
                    kCZ_Count };
typedef rstl::enum_bit_field< EContactZone, ushort, kCZ_Count > TContactZones;
enum EUseTouchBoundsForContactZone { kUTB_No, kUTB_Yes };

// Which side of the entity the other one is at or comes from, among those that are asked for.
EContactZone GetContactZone(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC& other,
                            EUseTouchBoundsForContactZone useTouchBounds, const TContactZones& zones,
                            rstl::optional_object< CTransform4f > xf);
EContactZone CalculateContactZone(const CStateManager& mgr, const CVector3f& direction, const CTransform4f& xf,
                                  const TContactZones& zones);
EContactZone CalculateContactZone(const CStateManager& mgr, const CVector3f& position,
                                  const CCreatureMovementGOC* movement, const CTransform4f& xf, const CAABox& bounds,
                                  const TContactZones& zones);
EContactZone CalculateContactZoneKnockAside(const CVector3f& velocity, const CTransform4f& attacker,
                                            const CTransform4f& xf);
EContactZone GetAnimationContactZone(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC& other,
                                     EUseTouchBoundsForContactZone useTouchBounds,
                                     rstl::optional_object< CTransform4f > xf);
EContactZone GetFrontBackContactZone(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC& other,
                                     EUseTouchBoundsForContactZone useTouchBounds,
                                     rstl::optional_object< CTransform4f > xf);
// How far something has to move to stand right for the blow. The name of the parameters are guesses.
CVector3f CalculateSnapVector(EContactZone zone, const CVector3f& direction,
                              const rstl::optional_object< CDamageInfo >& info, const CTransform4f& xf,
                              const CTransform4f& attacker, const CGameObjectComponent& component);

CGameObjectComponent* GetOtherTouchableGOC(CStateManager& mgr, const CCollisionContact& contact);
} // namespace NContactUtils
