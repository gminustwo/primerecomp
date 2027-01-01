#include "MetroidPrime/CAutoSave.hpp"

#include "MetroidPrime/Player/CGameState.hpp"

CAutoSave::CAutoSave(const rstl::ncrc_ptr< CGameStateManager >& gameState)
: mGameState(gameState), mState(GameState().IsAutoSaveDisabled() ? kS_Done : kS_Open) {}

const CGameState& CAutoSave::GetGameState() const { return mGameState->GameState(); }

CAutoSave::~CAutoSave() {}

CGameState& CAutoSave::GameState() { return mGameState->GameState(); }

void CAutoSave::Update(float dt) {
  if (mState == kS_Done) {
    return;
  }
  if (mState > kS_Open) {
    mSaveGameManager->Update(dt);
  }
  switch (mState) {
  case kS_Open:
    if (!CSaveGameManager::GetSingletonAllocated()) {
      mSaveGameManager.reset(NEW CSaveGameManager(GameState()));
      mSaveGameManager->TryOpenExisting();
      mState = kS_Opening;
    }
    break;
  case kS_Opening:
    if (CSaveGameManager::IsFailedState(mSaveGameManager->GetState())) {
      mSaveGameManager->TryCreateInitial(GameState());
      mState = kS_Creating;
    } else if (mSaveGameManager->GetState() == CSaveGameManager::kS_Loaded) {
      mState = kS_Save;
    }
    break;
  case kS_Creating:
    if (CSaveGameManager::IsFailedState(mSaveGameManager->GetState())) {
      mState = kS_Done;
    } else if (mSaveGameManager->GetState() == CSaveGameManager::kS_Loaded) {
      mState = kS_Save;
    }
    break;
  case kS_Save:
    mSaveGameManager->CopyFromGameState(GameState(), GameState().SystemState().GetCurrentSaveGameSlot(),
                                        CSaveGameManager::kSSS_Yes);
    mSaveGameManager->TrySave(GameState());
    mState = kS_Saving;
    break;
  case kS_Saving:
    if (!CSaveGameManager::IsAsyncWritingState(mSaveGameManager->GetState())) {
      mState = kS_Done;
    }
    break;
  default:
    break;
  }
}

bool CAutoSave::IsFinished() const { return mState == kS_Done; }
