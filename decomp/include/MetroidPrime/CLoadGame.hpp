#pragma once

#include "MetroidPrime/CSaveGameManager.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameOptions;
class CGameStateManager;

// The saved games, while the front end shows them.
class CLoadGame {
public:
  // What it is doing. The names are guesses.
  enum EState : int {
    kS_Opening,
    kS_CreatingInitial,
    kS_Reading,
    kS_Copying,
    kS_Erasing,
    kS_Saving,
    kS_DeletingCorruptedFile,
    kS_FailedCreate,
    kS_FailedRead,
    kS_FailedWrite,
    kS_FailedDelete,
    kS_Finished
  };

  CLoadGame();
  virtual ~CLoadGame();
  virtual const CGameState* GetGameState(int slot) const;
  virtual CGameState* GameState(int slot) const;
  virtual void Update(float dt, const CGameState& gameState);
  virtual bool IsFinished() const;
  virtual void CopyToGameState(rstl::ncrc_ptr< CGameStateManager >& manager,
                               const CGameState::SInitialState& initialState);

  bool IsCopying() const;
  bool IsErasing() const;
  bool IsSaving() const;
  bool IsFailedRead() const;
  int GetActualSlot(int slot) const; // the current one for -1
  int GetFirstValidSlot();
  void CopySlot(const CGameState& gameState, int from, int to);
  void EraseSlot(const CGameState& gameState, int slot);
  bool SaveGameOptionsIfChanged(const CGameState& gameState);
  void UpdateGameOptionsFromSavedCache(rstl::ncrc_ptr< CGameOptions >& options);
  void TryDeleteCorruptedFile();

private:
  rstl::single_ptr< CSaveGameManager > mManager;
  EState mState;
};
CHECK_SIZEOF(CLoadGame, 0x18);
