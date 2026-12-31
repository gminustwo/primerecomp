#pragma once

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CCollisionInfoListMP1.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CMaterialListMP1.hpp"

// Between the GameCube game's collision and the new one.
namespace NGamePhysicsUtilsMP1 {
CCollisionMaterial TranslateMP1Material(const CMaterialListMP1& list);
CCollisionMaterial TranslatePositiveMP1Material(const CMaterialListMP1& list);
CCollisionMaterial TranslateNegativeMP1Material(const CMaterialListMP1& list);
CMaterialListMP1 TranslateCollisionMaterial(const CCollisionMaterial& material);
uint TranslateMP1OrientationFlags(const CMaterialListMP1& list);
CCollisionInfoMP1 TranslateCollisionContacts(const CCollisionContact& own,
                                             const CCollisionContact& other,
                                             const CCollisionInfoList& list);
CCollisionInfoMP1 TranslateCollisionImpact(TPhysicsObjectId own, const CCollisionImpact& impact,
                                           const CCollisionInfoList& list);
CCollisionInfoListMP1 TranslateCollisionInfoList(TPhysicsObjectId own,
                                                 const CCollisionInfoList& list);
} // namespace NGamePhysicsUtilsMP1
