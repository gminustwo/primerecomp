#pragma once

#include "GuiSys/CGuiFrame.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/CSaveGameManager.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CFinalInput;
class CGuiRenderCommandState;
class CGuiTableGroup;
class CGuiTextPane;
class CStateManager;

// What saves the game, and the menu that asks about it: the GameCube game's CSaveGameScreen. The names of the values
// and fields are guesses.
class CSaveGameInterfaceMP1 {
public:
  enum EMode {
    kM_Load,
    kM_SaveStation,
    kM_GameCompleted // no menu
  };
  enum EResult { kR_None, kR_Saved, kR_AutoSaved, kR_NotSaved };

  enum ECardMenu {
    kCM_Invalid = -1,
    kCM_None,
    kCM_Reading,
    kCM_Writing,
    kCM_Creating,
    kCM_Four,
    kCM_Five,
    kCM_Corrupted,
    kCM_SaveReady
  };

  explicit CSaveGameInterfaceMP1(EMode mode);
  ~CSaveGameInterfaceMP1();

  static CSaveGameInterfaceMP1* GetActiveSaveGameInterface();
  static bool IsSaveMode(EMode mode);

  EResult Update(CStateManager& mgr, float dt);
  bool CheckLoadComplete(const CStateManager& mgr);
  void ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input);
  void Draw(CGuiRenderCommandState& state) const;
  bool IsSaving() const;
  inline ECardMenu GetCardMenu() const { return mCardMenu; } // the game inlines it
  bool ChoiceMade(const CStateManager& mgr, int choice);
  void AutoSave(CStateManager& mgr);
  void Save(CStateManager& mgr);

private:
  void Reset(const CStateManager& mgr);
  void UpdateBaseGameStateForSave(CStateManager& mgr);
  ECardMenu GetDesiredCardMenu() const;
  void UpdateMenu();
  void UpdateMenuHighlights();
  void ChoiceMadeInternal(int choice);
  void OnMenuAdvance(CGuiTableGroup* const group);
  void OnMenuSelectionChange(CGuiTableGroup* const group, const int previous);

  static CSaveGameInterfaceMP1* sActiveInterface;

  CStringTableMPT mStrings;
  rstl::optional_object< TCachedToken< CGuiFrame > > mFrame;
  CGuiFrame* mLoadedFrame;
  CGuiTextPane* mTextPaneMessage;
  CGuiTableGroup* mTableGroupChoices;
  CGuiTextPane* mTextPaneChoices[4];
  EMode mMode;
  ECardMenu mCardMenu;
  int x78_; // -1, like the next one
  int x7c_;
  rstl::single_ptr< CSaveGameManager > mSaveGameManager;
  EResult mResult;
  CObjectId mChooseSound;
  CObjectId mSelectSound;
  CObjectId mBackSound;
  bool mLoaded : 1;
  bool mAutoSaving : 1;
  bool mMenuChanged : 1;
  bool mAutoSaveOff : 1;
  bool mVisible : 1;
  bool mResetRequested : 1;
  bool mSaveRequested : 1;
  bool mLeaveRequested : 1;
  bool mSaveAgainRequested : 1;
};
CHECK_SIZEOF(CSaveGameInterfaceMP1, 0xc0);
