#pragma once

#include "Kyoto/CToken.hpp"
#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"
#include "MetroidPrime/NInGameGuiStatesMP1.hpp"
#include "types.h"

class CObjectId;
class CStateManager;

// The blurred picture of the game behind the map, the pause screens and the messages: the GameCube game's
// CPauseScreenBlur. The fields' names are guesses.
class CPauseScreenBackgroundMP1 {
public:
  // The values' names are the GameCube game's.
  enum EPausedStates { kPS_InGame, kPS_MapScreen, kPS_SaveGame, kPS_HUDMessage, kPS_Pause };

  CPauseScreenBackgroundMP1();
  ~CPauseScreenBackgroundMP1();

  void OnNewInGameGuiState(NInGameGuiStatesMP1::EInGameGuiState state, const CStateManager& mgr,
                           const CObjectId& sound);
  void Update(float dt, const CStateManager& mgr, bool canFinish);
  void Draw(const CStateManager& mgr) const;
  float GetPauseFactor() const;

  inline bool IsNotTransitioning() const { return mState == mNextState; }
  inline bool IsGameDraw() const { return mGameDraw; }
  inline bool IsBlurred() const { return mBlur.GetCurType() != NCameraFilterMP1::CCameraBlurPass::kBT_NoBlur; } // guess

private:
  void BeginStateTransition(EPausedStates state, const CObjectId& sound);
  void TryCompleteStateTransition(bool canFinish);
  void DrawGameCaptureFrameBuffer(const CStateManager& mgr) const;

  CToken mMapLightQuarter;
  EPausedStates mState;
  EPausedStates mNextState;
  float mBlurAmount; // from 0 to 1 on the way in, from -1 to 0 on the way out
  float mDisableTime;
  NCameraFilterMP1::CCameraBlurPass mBlur;
  mutable bool mBlurring : 1;
  mutable bool mGameDraw : 1;
};
CHECK_SIZEOF(CPauseScreenBackgroundMP1, 0x40);
