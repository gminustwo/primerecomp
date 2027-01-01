#include "Kyoto/Graphics/CModelDataSourceManager.hpp"

#include "Kyoto/Graphics/CWindModelDataSourceManager.hpp"

CModelDataSourceManager::CModelDataSourceManager()
: mWindManager(rstl::make_ncrc_ptr< CWindModelDataSourceManager >()) {}

CModelDataSourceManager::~CModelDataSourceManager() {}

void CModelDataSourceManager::ResetToInitialState() { mWindManager->ResetToInitialState(); }

void CModelDataSourceManager::Simulate(float dt) { mWindManager->Simulate(dt); }

rstl::ncrc_ptr< CWindModelDataSourceManager >& CModelDataSourceManager::WindManager() { return mWindManager; }
