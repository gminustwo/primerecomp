#define MPR_GUID_TEXT
#include "MetroidPrime/CTrilogyUtilMPT.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "MetroidPrime/NExtendedGameState.hpp"
#include "rstl/string.hpp"

static const CDataEnumValue skColorAssistModeEnum(0x469cf71b);
static const CDataEnumValue skColorAssistStrengthEnum(0xd27466f3);
static const CDataEnumValue skColorAssistStrengths[] = { // by EColorAssistStrength
    CDataEnumValue(0xfc732548), CDataEnumValue(0xef013745), CDataEnumValue(0xb188b853)};
static const CDataEnumValue skColorAssistModes[] = { // by EColorAssistMode
    CDataEnumValue(0x6e3782c8), CDataEnumValue(0xabbfd90a), CDataEnumValue(0x5a9fded6), CDataEnumValue(0x53902f80)};
static const CDataEnumValue skSuits[] = { // by ESamusSuit
    CDataEnumValue(0xf332ec2e), CDataEnumValue(0x1596a40c), CDataEnumValue(0x037c5abc), CDataEnumValue(0x8a5c26f5),
    CDataEnumValue(0x8e9b2a65)};
static const CDataEnumValue skBeams[] = { // by ESamusBeam
    CDataEnumValue(0xf4754c2d), CDataEnumValue(0x950c0dfb), CDataEnumValue(0xc413c0f7), CDataEnumValue(0x2f734b2f),
    CDataEnumValue(0xbe36d295)};

CObjectId CTrilogyUtilMPT::BuildObjectIdFromLegacyId(EPrimeGame game, uint id, ulong extra) {
  return BuildObjectIdFromLegacyId(game, ulong(id), extra);
}

CObjectId CTrilogyUtilMPT::BuildObjectIdFromLegacyId(EPrimeGame game, ulong id, ulong extra) {
  static const rstl::string skTemplate = rstl::string_l("00000000-0000-F000-F000-000000000000");
  if (extra >> 52 != 0) {
    return CObjectId::Invalid();
  }
  rstl::string text = CStringExtras::AllocateIdenticalString(skTemplate);
  text.replace(0, 1, 1, char('0' + game));
  if (extra != 0) {
    const rstl::string digits = CStringExtras::PadLeft(CStringExtras::CreateHexFromUInt64(extra, false), 13, '0');
    text.replace(1, 7, digits, 0, 7);
    text.replace(9, 4, digits, 7, 4);
    text.replace(15, 2, digits, 11, 2);
  }
  const rstl::string digits = CStringExtras::PadLeft(CStringExtras::CreateHexFromUInt64(id, false), 16, '0');
  text.replace(17, 1, digits, 0, 1);
  text.replace(20, 3, digits, 1, 3);
  text.replace(24, 12, digits, 4, 12);
  return CObjectId::FromString(text);
}

void CTrilogyUtilMPT::UpdateFrontEndDataEntries(NExtendedGameState::CDataModelDictionary& entries, EPrimeGame game,
                                                int difficulty, uint completed, int percentage, int energyTanks,
                                                ESamusSuit suit) {
  entries.AddEntry(GetFrontEndDataEntryKey(kFDE_Game), game);
  entries.AddEntry(GetFrontEndDataEntryKey(kFDE_Difficulty), difficulty);
  entries.AddEntry(GetFrontEndDataEntryKey(kFDE_DifficultyCompleted), completed);
  entries.AddEntry(GetFrontEndDataEntryKey(kFDE_CompletionPercentage), percentage);
  entries.AddEntry(GetFrontEndDataEntryKey(kFDE_TankCount), energyTanks);
  entries.AddEntry(GetFrontEndDataEntryKey(kFDE_SamusSuit), suit);
}

// Its last four bytes, the first of them on top.
uint CTrilogyUtilMPT::GetLegacyIdFromObjectId(CObjectId id) {
  const uchar* const bytes = reinterpret_cast< const uchar* >(&id) + 12;
  return uint(bytes[0]) << 24 | uint(bytes[1]) << 16 | uint(bytes[2]) << 8 | uint(bytes[3]);
}

const char* CTrilogyUtilMPT::GetFrontEndDataEntryKey(EFrontEndDataEntry entry) {
  static const char* const skKeys[] = {"MPT_Game",       "MPT_Difficulty", "MPT_DifficultyCompleted",
                                       "MPT_CompletionPercentage", "MPT_TankCount",  "MPT_SamusSuit"};
  return skKeys[entry];
}

CDataEnumValue CTrilogyUtilMPT::GetDataEnumForSuit(ESamusSuit suit) { return skSuits[suit]; }

CDataEnumValue CTrilogyUtilMPT::GetDataEnumForBeam(ESamusBeam beam) { return skBeams[beam]; }

const CDataEnumValue& CTrilogyUtilMPT::GetColorAssistModeDataEnum() { return skColorAssistModeEnum; }

CTrilogyUtilMPT::EColorAssistMode CTrilogyUtilMPT::ConvertColorAssistModeToEnum(const CDataEnumValue& mode) {
  for (int i = 0; i < 4; ++i) {
    if (skColorAssistModes[i].GetId() == mode.GetId()) {
      return EColorAssistMode(i);
    }
  }
  return EColorAssistMode(-1);
}

const CDataEnumValue& CTrilogyUtilMPT::ConvertColorAssistModeToDataEnum(EColorAssistMode mode) {
  return skColorAssistModes[mode];
}

const CDataEnumValue& CTrilogyUtilMPT::GetColorAssistStrengthDataEnum() { return skColorAssistStrengthEnum; }

CTrilogyUtilMPT::EColorAssistStrength CTrilogyUtilMPT::ConvertColorAssistStrengthToEnum(const CDataEnumValue& strength) {
  for (int i = 0; i < 3; ++i) {
    if (skColorAssistStrengths[i].GetId() == strength.GetId()) {
      return EColorAssistStrength(i);
    }
  }
  return EColorAssistStrength(-1);
}

const CDataEnumValue& CTrilogyUtilMPT::ConvertColorAssistStrengthToDataEnum(EColorAssistStrength strength) {
  return skColorAssistStrengths[strength];
}

// Three strengths of each mode, and one without any.
NColorAccessibilityProduction::EColorBlindType
CTrilogyUtilMPT::GetColorBlindTypeFromOptions(EColorAssistMode mode, EColorAssistStrength strength) {
  static const int skTypes[] = {0, 6, 4, 5, 3, 1, 2, 9, 7, 8, 10};
  const uint index = mode == kCAM_Off ? 0 : mode * 3 + strength - 2;
  return NColorAccessibilityProduction::EColorBlindType(index < 11 ? skTypes[index] : 0);
}
