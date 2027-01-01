#pragma once

#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGameState;
class CUniverseInfo;

// Holds the running game.
class CGameStateManager {
public:
  explicit CGameStateManager(const rstl::ncrc_ptr< CUniverseInfo >& info);
  ~CGameStateManager();

  void AssignNewGameState(rstl::auto_ptr< CGameState >& state);

  // The game inlines these; the names are guesses.
  inline bool HasGameState() const { return mGameState.get() != nullptr; }
  inline CGameState& GameState() const { return *mGameState; }

private:
  rstl::auto_ptr< CGameState > mGameState;
};
CHECK_SIZEOF(CGameStateManager, 0x10);
