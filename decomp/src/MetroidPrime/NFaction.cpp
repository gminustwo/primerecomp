#include "MetroidPrime/NFaction.hpp"

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CDataEnumObject.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Components/CFactionGOC.hpp"
#include "MetroidPrime/Components/CFactionManagerGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionManager.hpp"
#include "rstl/optional_object.hpp"

namespace NFaction {
// The names of these are guesses.
static const EComponentInterfaceType skFactionInterface = EComponentInterfaceType(0xafd50f72);
static const EResponse skDefaultResponse = EResponse(2);

rstl::vector< CDataEnumValue > sAllFactions;
CDataEnumBitField sAllFactionFlags;
CDataEnumBitField sAllFactionsButPlayer;
TUniqueId sCachedFactionManagerId;
static const rstl::vector< SLdrFactionResponse > sNoResponses;

const char* to_string(EFaction faction) {
  switch (faction) {
  case kFaction_Invalid:
    return "kFaction_Invalid";
  case kFaction_Player:
    return "kFaction_Player";
  case kFaction_Ambient:
    return "kFaction_Ambient";
  case kFaction_Boss:
    return "kFaction_Boss";
  case kFaction_Leader:
    return "kFaction_Leader";
  case kFaction_IgnoreMe:
    return "kFaction_IgnoreMe";
  case kFaction_Elite:
    return "kFaction_Elite";
  case kFaction_Minion:
    return "kFaction_Minion";
  case kFaction_OneShot:
    return "kFaction_OneShot";
  case kFaction_FederationForce:
    return "kFaction_FederationForce";
  case kFaction_Count:
    return "kFaction_Count";
  }
  return "Unknown";
}

CDataEnumValue ConvertEnumToFaction(EFaction faction) {
  static const CDataEnumValue skFactions[kFaction_Count] = {
      CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("f090658a-0c6c-4347-85d0-932d624ee67d")),
      CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("f77258d8-4802-4009-933e-4b4f9a52ac78")),
      CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("45c119a5-6443-450d-8ea5-10eb559151bd")),
      CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("1a243675-4808-4cbe-a21f-8af6f1437a17")),
      CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("514dc47d-1b6c-48c6-a778-0ea89d200287")),
      CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("df93b92f-1fbd-4a04-85bc-18373eedb0f5")),
      CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("5ccfea6a-ffa5-46f7-865a-dcc9e1d6f474")),
      CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("42c27ebf-7886-4ce5-885c-69089e1ff97a")),
      CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("0b40c35a-7b39-49cc-8ed8-aab8578b1d3c")),
  };
  if (uint(faction) < uint(kFaction_Count)) {
    return skFactions[faction];
  }
  return CDataEnumValue::Invalid();
}

CFactionManagerGOC* FactionManagerGOC(CStateManager& mgr) {
  return CFactionManagerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mgr.GameData()->GetFactionManagerId()));
}

const CFactionManagerGOC* GetFactionManagerGOC(const CStateManager& mgr) {
  return CFactionManagerGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mgr.GameData()->GetFactionManagerId()));
}

static inline const SLdrFactionManager& GetFactionManagerProperties(const CFactionManagerGOC& manager) {
  return static_cast< const SLdrFactionManager& >(manager.GetProperties());
}

const CDataEnumBitField& Player(const CStateManager& mgr) {
  if (const CFactionManagerGOC* const manager = GetFactionManagerGOC(mgr)) {
    return GetFactionManagerProperties(*manager).x18_;
  }
  static const CDataEnumBitField skNone;
  return skNone;
}

const CDataEnumBitField& AllEnemyAI(const CStateManager& mgr) {
  if (const CFactionManagerGOC* const manager = GetFactionManagerGOC(mgr)) {
    return GetFactionManagerProperties(*manager).x80_;
  }
  static const CDataEnumBitField skNone;
  return skNone;
}

const CDataEnumBitField& AmbientAI(const CStateManager& mgr) {
  if (const CFactionManagerGOC* const manager = GetFactionManagerGOC(mgr)) {
    return GetFactionManagerProperties(*manager).xe8_;
  }
  static const CDataEnumBitField skNone;
  return skNone;
}

void BuildFactionsIfNeeded(const CStateManager& mgr) {
  const CFactionManagerGOC* const manager = GetFactionManagerGOC(mgr);
  if (manager == nullptr || sCachedFactionManagerId == manager->GetUniqueId()) {
    return;
  }
  sCachedFactionManagerId = manager->GetUniqueId();
  const CObjectId type = GetFactionManagerProperties(*manager).x8_;
  const auto factions = CDataEnumObject::GetFromStore(type, manager->EntityGOC()->GetAreaAssetId());
  if (factions.valid()) {
    (*factions)->GetAllValues(sAllFactions);
    sAllFactionFlags = CDataEnumBitField(sAllFactions, type);
  }
  sAllFactionsButPlayer = sAllFactionFlags;
  sAllFactionsButPlayer.TryToOverrideData(Player(mgr), false);
}

const CDataEnumBitField& NonPlayer(const CStateManager& mgr) {
  BuildFactionsIfNeeded(mgr);
  return sAllFactionsButPlayer;
}

const CDataEnumBitField& AllFactions(const CStateManager& mgr) {
  BuildFactionsIfNeeded(mgr);
  return sAllFactionFlags;
}

const rstl::vector< CDataEnumValue >& AllFactionsAsVector(const CStateManager& mgr) {
  BuildFactionsIfNeeded(mgr);
  return sAllFactions;
}

CFactionGOC* FactionGOC(CStateManagerObject& objects, const CEntityGOC& entity) {
  return static_cast< CFactionGOC* >(
      objects.ComponentById(entity.GetFirstComponentByInterfaceType(objects, skFactionInterface)));
}

const CFactionGOC* GetFactionGOC(const CStateManagerObject& objects, const CEntityGOC& entity) {
  return static_cast< const CFactionGOC* >(
      objects.GetComponentById(entity.GetFirstComponentByInterfaceType(objects, skFactionInterface)));
}

bool HasFactionGOC(const CStateManagerObject& objects, const CEntityGOC& entity) {
  return entity.GetFirstComponentByInterfaceType(objects, skFactionInterface) != kInvalidUniqueId;
}

const CDataEnumBitField& GetFactions(const CStateManagerObject& objects, const CEntityGOC& entity) {
  if (const CFactionGOC* const faction = GetFactionGOC(objects, entity)) {
    return faction->GetFactions();
  }
  static const CDataEnumBitField skNone;
  return skNone;
}

bool HasFaction(const CStateManagerObject& objects, const CEntityGOC& entity, const CDataEnumValue& faction) {
  return GetFactions(objects, entity).IsBitSet(faction);
}

EResponse GetResponseToFaction(const CStateManagerObject& objects, const CEntityGOC& entity, CDataEnumValue faction) {
  if (const CFactionGOC* const goc = GetFactionGOC(objects, entity)) {
    return goc->GetResponseToFaction(faction);
  }
  return skDefaultResponse;
}

bool HasResponseToAnyFaction(const CStateManagerObject& objects, const CEntityGOC& entity, const CEntityGOC& other,
                             EResponse response) {
  if (const CFactionGOC* const goc = GetFactionGOC(objects, entity)) {
    const CDataEnumBitField& factions = GetFactions(objects, other);
    for (const SLdrFactionResponse& each : goc->GetFactionResponses()) {
      if (factions.IsBitSet(each.x0_) && EResponse(each.mResponse) == response) {
        return true;
      }
    }
  }
  return false;
}

void SetResponseToFaction(CStateManager& mgr, const CEntityGOC& entity, CDataEnumValue faction, EResponse response) {
  if (CFactionGOC* const goc = FactionGOC(mgr.ObjectManager(), entity)) {
    goc->SetFactionResponse(faction, response);
  }
}

const rstl::vector< SLdrFactionResponse >& GetFactionResponses(const CStateManagerObject& objects,
                                                               const CEntityGOC& entity) {
  if (const CFactionGOC* const goc = GetFactionGOC(objects, entity)) {
    return goc->GetFactionResponses();
  }
  return sNoResponses;
}
} // namespace NFaction
