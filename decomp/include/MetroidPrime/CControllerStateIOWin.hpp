#pragma once

#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "MetroidPrime/CIOWin.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CCameraSceneNodeProxy;
class CFinalInput;
class CGameStateManager;
class COsContext;
class CRenderJobProxy;
class CSceneProxy;
class CTextPane;

// Opens the system's window for the controllers when one is missing. In demos it also resets the game and shows what
// build it is while some buttons are held. The names of the fields are guesses.
class CControllerStateIOWin : public CIOWin {
public:
  CControllerStateIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState, const COsContext& context);
  ~CControllerStateIOWin() override;

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue, CIOWinUtils& utils) override;
  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;

  EMessageResult UserInput(const CFinalInput& input);
  void ProcessDemoInputs(const CFinalInput& input);
  bool ShowBuildVersionButtonsPressed(const CFinalInput& input) const;
  bool ResetSoftwareButtonsPressed(const CFinalInput& input) const;

private:
  rstl::ncrc_ptr< CGameStateManager > mGameState;
  rstl::ncrc_ptr< CRenderJobProxy > mRenderJob;
  rstl::ncrc_ptr< CSceneProxy > mScene;
  rstl::ncrc_ptr< CCameraSceneNodeProxy > mCamera;
  rstl::single_ptr< CTextPane > mBuildVersion;
  int mFramesToShow; // that the buttons still have to be held
  int mFramesToReset;
  bool mReset;
  bool mShowBuildVersion;
  bool mWantsApplet;
  bool mOpenApplet; // a frame later
};
CHECK_SIZEOF(CControllerStateIOWin, 0x78);
