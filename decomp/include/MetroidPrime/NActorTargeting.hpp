#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/key_value_vector.hpp"

class CAiTargetManagerGOC;
class CDataEnumBitField;
class CDataEnumValue;
class CEntityGOC;
class CVector3f;
class CCreatureTargetingGOC;
class CStateManager;

// Whom creatures attack.
namespace NActorTargeting {
struct SPossibleTarget { // the names of the fields are guesses
  TUniqueId mId;
  float mPriority;

  friend inline bool operator<(const SPossibleTarget& a, const SPossibleTarget& b) {
    return a.mPriority == b.mPriority ? a.mId < b.mId : a.mPriority < b.mPriority;
  }
};
typedef rstl::key_value_vector< TUniqueId, SPossibleTarget > TPossibleTargets; // the name is a guess
enum EScriptedOverridePriority : int;

CAiTargetManagerGOC* AiTargetManagerGOC(CStateManager& mgr);
const CAiTargetManagerGOC* GetAiTargetManagerGOC(const CStateManager& mgr);
const CDataEnumValue& TargetType_Player(const CStateManager& mgr);
const CDataEnumBitField& TargetType_AI(const CStateManager& mgr);
const CDataEnumBitField& TargetType_Projectile(const CStateManager& mgr);
bool IsTargetTypeAi(const CStateManager& mgr, const CDataEnumValue& type);

float GetEntityRadius(const CStateManager& mgr, const CEntityGOC& entity);
const CVector3f GetDesiredFaceTargetDir(const CStateManager& mgr, const CEntityGOC& target, float dt);
const CVector3f GetDesiredFaceTargetDir(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC& target, float dt);
const CVector3f GetDesiredFaceTargetDir(const CVector3f& from, const CVector3f& to);
const CVector3f GetDesiredFaceTargetDir(const CStateManager& mgr, const CEntityGOC& target, const CVector3f& from, float dt);
const CVector3f GetDesiredFaceTargetDir(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, float dt);
bool HasPhysicalRadius(const CEntityGOC& entity);
bool IsAlive(const CStateManager& mgr, const CEntityGOC& entity);
bool IsFalling(const CStateManager& mgr, const CEntityGOC& entity);
bool IsInHurlReaction(const CStateManager& mgr, const CEntityGOC& entity);
bool IsInKnockbackReaction(const CStateManager& mgr, const CEntityGOC& entity);
bool IsSpawning(const CStateManager& mgr, const CEntityGOC& entity);
bool IsDespawningCreature(const CStateManager& mgr, const CEntityGOC& entity);
bool IsEvading(const CStateManager& mgr, const CEntityGOC& entity);
bool IsPlayerMoving(const CStateManager& mgr);
bool IsPlayerJumping(const CStateManager& mgr, const CEntityGOC& entity);
bool CreatureIsTargetable(const CStateManager& mgr, const CEntityGOC& entity);
TAreaId GetCurrentAreaIdForEntity(const CStateManager& mgr, const CEntityGOC& entity);
bool ShouldNotAttack(const CStateManager& mgr, const CEntityGOC& entity);
TUniqueId GetTargetOfEntity(const CStateManager& mgr, const CEntityGOC& entity);
TUniqueId GetMostRecentTargetOfEntity(const CStateManager& mgr, const CEntityGOC& entity, float time);
const CEntityGOC* GetTargetEntityGoc(const CStateManager& mgr, const CEntityGOC& entity);
bool IsTargetDistanceWithin(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, float distance);

// Each fills what room there is; the distances are squares.
void AddPlayerAsPossibleTarget(const CStateManager& mgr, TPossibleTargets& targets);
void AddAIAsPossibleTargets(const CStateManager& mgr, TPossibleTargets& targets, const CVector3f& position,
                            TUniqueId self, float distance);
void AddProjectilesAsPossibleTargets(const CStateManager& mgr, TPossibleTargets& targets, const CVector3f& position,
                                     TUniqueId self, float distance);
void AddLinkedTargetsAsPossibleTargets(const CStateManager& mgr, TPossibleTargets& targets,
                                       const rstl::vector< TUniqueId >& linked);
void AddAiTargetTypesAsPossibleTargets(const CStateManager& mgr, TPossibleTargets& targets,
                                       const CDataEnumBitField& types, const CVector3f& position, float distance);
} // namespace NActorTargeting
