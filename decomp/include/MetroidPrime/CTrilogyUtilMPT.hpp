#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CColorAccessibilityManager.hpp"
#include "types.h"

class CDataEnumValue;

namespace NExtendedGameState {
class CDataModelDictionary;
}

// Ways from the old games' files and numbers to the new ones. The names of the enums' values are guesses.
class CTrilogyUtilMPT {
public:
  enum EPrimeGame : signed char { kPG_None, kPG_MP1, kPG_MP2, kPG_MP3 };
  enum EColorAssistMode { kCAM_Off, kCAM_Mode1, kCAM_Mode2, kCAM_Mode3 };
  enum EColorAssistStrength { kCAS_Default = 1 };
  enum EFrontEndDataEntry {
    kFDE_Game,
    kFDE_Difficulty,
    kFDE_DifficultyCompleted,
    kFDE_CompletionPercentage,
    kFDE_TankCount,
    kFDE_SamusSuit
  };
  enum ESamusSuit : int { kSS_0, kSS_1, kSS_2, kSS_3, kSS_4 }; // five of each; which is which isn't known
  enum ESamusBeam : int { kSB_0, kSB_1, kSB_2, kSB_3, kSB_4 };

  // The game's number, up to 13 digits of extra and the id's digits, in an id that no new object has.
  static CObjectId BuildObjectIdFromLegacyId(EPrimeGame game, uint id, ulong extra);
  static CObjectId BuildObjectIdFromLegacyId(EPrimeGame game, ulong id, ulong extra);
  static uint GetLegacyIdFromObjectId(CObjectId id);
  static void UpdateFrontEndDataEntries(NExtendedGameState::CDataModelDictionary& entries, EPrimeGame game,
                                        int difficulty, uint completed, int percentage, int energyTanks,
                                        ESamusSuit suit);
  static const char* GetFrontEndDataEntryKey(EFrontEndDataEntry entry);
  static CDataEnumValue GetDataEnumForSuit(ESamusSuit suit);
  static CDataEnumValue GetDataEnumForBeam(ESamusBeam beam);
  static const CDataEnumValue& GetColorAssistModeDataEnum();
  static const CDataEnumValue& GetColorAssistStrengthDataEnum();
  static EColorAssistMode ConvertColorAssistModeToEnum(const CDataEnumValue& mode);
  static const CDataEnumValue& ConvertColorAssistModeToDataEnum(EColorAssistMode mode);
  static EColorAssistStrength ConvertColorAssistStrengthToEnum(const CDataEnumValue& strength);
  static const CDataEnumValue& ConvertColorAssistStrengthToDataEnum(EColorAssistStrength strength);
  static NColorAccessibilityProduction::EColorBlindType GetColorBlindTypeFromOptions(EColorAssistMode mode,
                                                                                     EColorAssistStrength strength);
};
