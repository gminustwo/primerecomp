#pragma once

#include "rstl/vector.hpp"

class CDataEnumBitField;
class CDataEnumValue;
class CEntityGOC;
class CFactionGOC;
class CFactionManagerGOC;
class CStateManager;
class CStateManagerObject;
struct SLdrFactionResponse;

// Who is on whose side.
namespace NFaction {
enum EResponse : int;

enum EFaction {
  kFaction_Invalid = -1,
  kFaction_Player,
  kFaction_Ambient,
  kFaction_Boss,
  kFaction_Leader,
  kFaction_IgnoreMe,
  kFaction_Elite,
  kFaction_Minion,
  kFaction_OneShot,
  kFaction_FederationForce,
  kFaction_Count,
};

const char* to_string(EFaction faction);
CDataEnumValue ConvertEnumToFaction(EFaction faction);
CFactionManagerGOC* FactionManagerGOC(CStateManager& mgr);
const CFactionManagerGOC* GetFactionManagerGOC(const CStateManager& mgr);

const CDataEnumBitField& Player(const CStateManager& mgr);
const CDataEnumBitField& AllEnemyAI(const CStateManager& mgr);
void BuildFactionsIfNeeded(const CStateManager& mgr);
const CDataEnumBitField& NonPlayer(const CStateManager& mgr);
const CDataEnumBitField& AllFactions(const CStateManager& mgr);
const rstl::vector< CDataEnumValue >& AllFactionsAsVector(const CStateManager& mgr);
const CDataEnumBitField& AmbientAI(const CStateManager& mgr); // the faction of the ambient creatures
CFactionGOC* FactionGOC(CStateManagerObject& objects, const CEntityGOC& entity);
const CFactionGOC* GetFactionGOC(const CStateManagerObject& objects, const CEntityGOC& entity);
bool HasFactionGOC(const CStateManagerObject& objects, const CEntityGOC& entity);
const CDataEnumBitField& GetFactions(const CStateManagerObject& objects, const CEntityGOC& entity);
bool HasFaction(const CStateManagerObject& objects, const CEntityGOC& entity, const CDataEnumValue& faction);
EResponse GetResponseToFaction(const CStateManagerObject& objects, const CEntityGOC& entity, CDataEnumValue faction);
bool HasResponseToAnyFaction(const CStateManagerObject& objects, const CEntityGOC& entity, const CEntityGOC& other,
                             EResponse response);
void SetResponseToFaction(CStateManager& mgr, const CEntityGOC& entity, CDataEnumValue faction, EResponse response);
const rstl::vector< SLdrFactionResponse >& GetFactionResponses(const CStateManagerObject& objects,
                                                               const CEntityGOC& entity);
} // namespace NFaction
