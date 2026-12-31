#pragma once

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAudioBusDriverSettings.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// What the components have in common that drive audio busses by a value. The file's name is a guess.

// Adds the busses that the settings name to both, to the first also those below them.
void AddAudioBusDriverSettingsBuses(const SLdrAudioBusDriverSettings& settings, CAudioManager::TBusses& busses,
                                    CAudioManager::TBusses& ownBusses);
const CMayaSpline& GetAudioBusDriverSettingsSpline(const SLdrAudioBusDriverSettings& settings);
void SendAudioBusDriverSettings(const SLdrAudioBusDriverSettings& settings, uint id,
                                const CAudioManager::TBusses& busses, float value);

// None when the frequency is too high to matter. Always inlined; the name is a guess.
inline NAxal::SFilterSettings LowPassAt(int frequency) {
  const int max = int(NAxal::GetMaximumFilterFrequency()) / 2;
  if (max > frequency && frequency > -1) {
    return NAxal::SFilterSettings(NAxal::EFilterType(8), uint(frequency > 200 ? frequency : 200), 0.f, 0.f);
  }
  return NAxal::SFilterSettings();
}
