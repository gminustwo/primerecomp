// Written by tools/instances.py: the game has these wherever they were first used.
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Graphics/ModelDataSourceInstanceCommands.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "rstl/shared_ptr.hpp"

// Only their names matter here.
class CCreatureDamageHook;
class CDataBagManager;

template rstl::strong_ptr<IObjectStore>::~strong_ptr();
template rstl::strong_ptr<NJobSystem::CJob>::~strong_ptr();
template rstl::strong_ptr<NModelAnimUvDataSourceInstanceCommands::CSetAnimUvPhaseCommand>::~strong_ptr();
template rstl::strong_ptr<NModelAnimUvDataSourceInstanceCommands::CSetAnimUvRateCommand>::~strong_ptr();
template rstl::strong_ptr<NModelAnimUvDataSourceInstanceCommands::CSetAnimUvTimeCommand>::~strong_ptr();
template rstl::strong_ptr<NVertAnimModelDataSourceInstanceCommands::CSetCoordCommand>::~strong_ptr();
template void rstl::strong_ptr<CCreatureDamageHook>::ReleaseStrongInternal();
template void rstl::strong_ptr<CDataBagManager>::ReleaseStrongInternal();
template void rstl::strong_ptr<CResourceStore>::ReleaseStrongInternal();
template void rstl::strong_ptr<CTakeDamageGOC::ITakeDamageHook>::ReleaseStrongInternal();
