#pragma once

#include "MetroidPrime/CGameStateManager.hpp"
#include "MetroidPrime/CSaveGameManager.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"

// Saves the game in its current slot while it goes on.
class CAutoSave {
public:
  CAutoSave(const rstl::ncrc_ptr< CGameStateManager >& gameState);
  ~CAutoSave();

  void Update(float dt);
  bool IsFinished() const;
  CGameState& GameState();
  const CGameState& GetGameState() const;

private:
  enum EState { kS_Open, kS_Opening, kS_Creating, kS_Save, kS_Saving, kS_Done }; // names are guesses

  rstl::ncrc_ptr< CGameStateManager > mGameState;
  rstl::single_ptr< CSaveGameManager > mSaveGameManager;
  EState mState;
};
CHECK_SIZEOF(CAutoSave, 0x20);
