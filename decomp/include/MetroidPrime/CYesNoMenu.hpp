#pragma once

#include "GuiSys/CGuiFrame.hpp"
#include "Kyoto/CToken.hpp"
#include "types.h"

class CFinalInput;
class CGuiRenderCommandState;
class CGuiTableGroup;
class CGuiTextPane;
class CStateManager;

// A question with yes and no as its answers, over the screen that asks. The fields' names and the values' are the
// GameCube game's (CQuitGameScreen) or guesses.
class CYesNoMenu {
public:
  enum EMenu { kM_QuitGame, kM_Continue, kM_RestoreDefaults, kM_SaveGame };
  enum EResult { kR_Continue, kR_Yes, kR_No };

  explicit CYesNoMenu(EMenu menu);
  ~CYesNoMenu();

  void ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input);
  void Touch(const CStateManager& mgr);
  EResult Update(float dt);
  void Draw(CGuiRenderCommandState& state) const;

  inline EMenu GetMenu() const { return mMenu; }
  inline EResult GetResult() const { return mResult; }

private:
  void InitializeFrame();
  void OnMenuAdvance(CGuiTableGroup* const table);
  void OnMenuSelectionChange(CGuiTableGroup* const table, const int oldSelection);
  void UpdateSelectionHighlights();

  EMenu mMenu;
  TCachedToken< CGuiFrame > mFrameToken;
  CGuiFrame* mFrame;
  CGuiTableGroup* mTableGroupQuitGame;
  EResult mResult;
  CGuiTextPane* mTextPaneTitle;
  CGuiTextPane* mTextPaneYes;
  CGuiTextPane* mTextPaneNo;

  friend struct CYesNoMenuLayout;
};
CHECK_SIZEOF(CYesNoMenu, 0x50);

struct CYesNoMenuLayout {
  CHECK_OFFSETOF(CYesNoMenu, mFrame, 0x20);
  CHECK_OFFSETOF(CYesNoMenu, mTextPaneTitle, 0x38);
};
