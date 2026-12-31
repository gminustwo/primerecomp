#include "MetroidPrime/NScriptLoaderMP1.hpp"

#include "rstl/algorithm.hpp"

// Calls an empty function of every structure, so that the linker keeps the objects that add the load entries.
bool workaround_deadcode_clangissueMP1();

NScriptLoaderMP1::SLoadEntryLUT& NScriptLoaderMP1::GetLoadEntryLUT() {
  static SLoadEntryLUT lut;
  return lut;
}

bool NScriptLoaderMP1::AddComplexPropertyLoadEntry(const NScriptLoader::SComplexPropertyLoadEntry& entry) {
  SLoadEntryLUT& lut = GetLoadEntryLUT();
  lut.mEntries[lut.mCount] = entry;
  ++lut.mCount;
  lut.mSorted = false;
  return true;
}

void NScriptLoaderMP1::RegisterComplexPropertyLoaders() {
  SLoadEntryLUT& lut = GetLoadEntryLUT();
  if (!lut.mSorted && workaround_deadcode_clangissueMP1()) {
    rstl::sort(lut.mEntries, lut.mEntries + lut.mCount);
    lut.mSorted = true;
  }
  NScriptLoader::RegisterExtendedComplexPropertyLoadList(lut.mEntries, lut.mCount);
}

void NScriptLoaderMP1::UnregisterComplexPropertyLoaders() {
  NScriptLoader::UnregisterExtendedComplexPropertyLoadList(GetLoadEntryLUT().mEntries);
}
