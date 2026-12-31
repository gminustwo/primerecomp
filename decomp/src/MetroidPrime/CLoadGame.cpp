#include "MetroidPrime/CLoadGame.hpp"

#include "MetroidPrime/CGameStateManager.hpp"
#include "rstl/auto_ptr.hpp"

CLoadGame::CLoadGame() : mState(kS_Opening) {}

CLoadGame::~CLoadGame() {}

const CGameState* CLoadGame::GetGameState(int slot) const { return mManager->GetSaveGameState(GetActualSlot(slot)); }

int CLoadGame::GetActualSlot(int slot) const { return slot != -1 ? slot : mManager->GetCurrentSlot(); }

CGameState* CLoadGame::GameState(int slot) const { return mManager->SaveGameState(GetActualSlot(slot)); }

void CLoadGame::Update(float dt, const CGameState& gameState) {
  switch (mState) {
  case kS_Opening:
    if (CSaveGameManager::GetSingletonAllocated()) {
      return;
    }
    mManager.reset(NEW CSaveGameManager(gameState));
    mManager->TryOpenExisting();
    if (!CSaveGameManager::IsFailedState(mManager->GetState())) {
      mState = kS_Reading;
    } else if (CSaveGameManager::IsFailedReadState(mManager->GetState())) {
      if (mManager->GetErrorCode() == CSaveGameManager::kEC_NoFile) {
        mManager->TryCreateInitial(gameState);
        mState = kS_CreatingInitial;
      } else {
        mState = kS_FailedRead;
      }
    }
    break;
  case kS_CreatingInitial:
    mManager->Update(dt);
    if (CSaveGameManager::IsFailedState(mManager->GetState())) {
      mState = kS_FailedCreate;
    } else if (mManager->GetState() == CSaveGameManager::kS_Loaded) {
      mState = kS_Finished;
    }
    break;
  case kS_Reading:
    mManager->Update(dt);
    if (CSaveGameManager::IsFailedState(mManager->GetState())) {
      mState = kS_FailedRead;
    } else if (mManager->GetState() == CSaveGameManager::kS_Loaded) {
      mState = kS_Finished;
    }
    break;
  case kS_Copying:
  case kS_Erasing:
  case kS_Saving:
    mManager->Update(dt);
    if (CSaveGameManager::IsFailedState(mManager->GetState())) {
      mState = kS_FailedWrite;
    } else if (!CSaveGameManager::IsAsyncWritingState(mManager->GetState())) {
      mManager->ResumeAfterSave();
      mState = kS_Finished;
    }
    break;
  case kS_DeletingCorruptedFile:
    mManager->Update(dt);
    if (mManager->GetState() == CSaveGameManager::kS_FailedDeleteCorruptedFile) {
      mState = kS_FailedDelete;
    } else if (CSaveGameManager::IsFailedReadState(mManager->GetState()) &&
               mManager->GetErrorCode() == CSaveGameManager::kEC_NoFile) {
      mManager->TryCreateInitial(gameState);
      mState = kS_CreatingInitial;
    }
    break;
  case kS_FailedCreate:
  case kS_FailedRead:
  case kS_FailedWrite:
  case kS_FailedDelete:
    mState = kS_Finished;
    break;
  default:
    break;
  }
}

bool CLoadGame::IsCopying() const { return mState == kS_Copying; }

bool CLoadGame::IsErasing() const { return mState == kS_Erasing; }

bool CLoadGame::IsSaving() const { return mState == kS_Saving; }

bool CLoadGame::IsFailedRead() const { return mState == kS_FailedRead; }

bool CLoadGame::IsFinished() const { return mState == kS_Finished; }

void CLoadGame::CopyToGameState(rstl::ncrc_ptr< CGameStateManager >& manager,
                                const CGameState::SInitialState& initialState) {
  const int slot = GetActualSlot(initialState.mSaveId);
  rstl::auto_ptr< CGameState > state;
  if (mManager->GetSlotOccupied(slot)) {
    mManager->CopyToGameState(slot, state);
    if (state->GetExtendedState()->GetGameCompleted()) { // a new round
      state->SetDifficulty(manager->GameState().GetDifficulty());
      state->SetTotalPlayTime(0.0);
    }
  } else {
    state = CGameState::ResetGameState(manager->GameState(), initialState, CGameState::kFPD_Yes);
  }
  manager->AssignNewGameState(state);
}

int CLoadGame::GetFirstValidSlot() { return mManager->GetFirstValidSlot(); }

void CLoadGame::CopySlot(const CGameState& gameState, int from, int to) {
  const int slot = GetActualSlot(from);
  if (mManager->GetSlotOccupied(slot)) {
    mManager->CopySlot(from, to);
    mManager->TrySaveExisting(gameState);
    mState = kS_Copying;
  }
}

void CLoadGame::EraseSlot(const CGameState& gameState, int slot) {
  const int actual = GetActualSlot(slot);
  if (mManager->GetSlotOccupied(actual)) {
    mManager->EraseSlot(actual);
    mManager->TrySaveExisting(gameState);
    mState = kS_Erasing;
  }
}

bool CLoadGame::SaveGameOptionsIfChanged(const CGameState& gameState) {
  CSaveGameManager::TGameOptionsBuffer buffer(CSaveGameManager::skGameOptionsSize, 0);
  uint checksum = 0;
  CSaveGameManager::CacheGameOptionsToBuffer(gameState.GetGameOptionsPtr(), buffer, checksum);
  if (checksum == mManager->GetGameOptionsChecksum()) {
    return false;
  }
  mManager->TrySave(gameState);
  mState = kS_Saving;
  return true;
}

void CLoadGame::UpdateGameOptionsFromSavedCache(rstl::ncrc_ptr< CGameOptions >& options) {
  mManager->UpdateGameOptionsFromCache(options);
}

void CLoadGame::TryDeleteCorruptedFile() {
  mManager->TryDeleteCorruptedFile();
  mState = kS_DeletingCorruptedFile;
}
