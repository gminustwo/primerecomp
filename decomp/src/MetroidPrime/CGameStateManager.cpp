#include "MetroidPrime/CGameStateManager.hpp"

#include "MetroidPrime/NMultiGameSetupManager.hpp"
#include "MetroidPrime/Player/CGameState.hpp"

CGameStateManager::CGameStateManager(const rstl::ncrc_ptr< CUniverseInfo >& info)
: mGameState(CGameState::CreateNewGameState(info, CGameState::SInitialState(info->GetStartArea()))) {}

CGameStateManager::~CGameStateManager() {}

void CGameStateManager::AssignNewGameState(rstl::auto_ptr< CGameState >& state) {
  mGameState = state;
  NMultiGameSetupManager::OnAssignNewGameState(*state);
}
