#pragma once

#include "MetroidPrime/ScriptLoader/SComplexPropertyLoadEntry.hpp"

// What reads the script objects of Prime 1.
namespace NScriptLoaderMP1 {

// The structures that only Prime 1 has. The names of the fields are guesses.
struct SLoadEntryLUT {
  NScriptLoader::SComplexPropertyLoadEntry mEntries[100];
  int mCount;
  bool mSorted;

  inline SLoadEntryLUT() : mCount(0), mSorted(false) {}
};
CHECK_SIZEOF(SLoadEntryLUT, 0x968);

SLoadEntryLUT& GetLoadEntryLUT();
bool AddComplexPropertyLoadEntry(const NScriptLoader::SComplexPropertyLoadEntry& entry);
void RegisterComponentLoaders();
void UnregisterComponentLoaders();
void RegisterComplexPropertyLoaders();
void UnregisterComplexPropertyLoaders();

} // namespace NScriptLoaderMP1
