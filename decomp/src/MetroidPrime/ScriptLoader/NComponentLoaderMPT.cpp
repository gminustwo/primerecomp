#include "MetroidPrime/NScriptLoaderMPT.hpp"

#include "MetroidPrime/ScriptLoader/SLoadEntry.hpp"

// The components that only the front end has.
static SLoadEntry sLoadEntries[3] = {
    LOAD_ENTRY(0x72f2a8fe, CFrontEndManagerMPTGOC, SLdrFrontEndManagerMPT),
    LOAD_ENTRY(0x983b318f, CSaveSlotMPTGOC, SLdrSaveSlotMPT),
    LOAD_ENTRY(0x983b318f, CSaveSlotMPTGOC, SLdrSaveSlotMPT),
};
static rstl::ncrc_ptr< SLoadEntryListInfo > sLoadList;

void NScriptLoaderMPT::RegisterComponentLoaders() {
  sLoadList = rstl::make_ncrc_ptr< SLoadEntryListInfo >(3u, sLoadEntries);
  NScriptLoader::RegisterExtendedLoadList(sLoadList);
}

void NScriptLoaderMPT::UnregisterComponentLoaders() {
  NScriptLoader::UnregisterExtendedLoadList(sLoadList);
  sLoadList = rstl::ncrc_ptr< SLoadEntryListInfo >();
}
