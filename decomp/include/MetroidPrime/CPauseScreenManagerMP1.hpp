#pragma once

#include "GuiSys/CGuiFrame.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CPauseScreenMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

class CArchitectureQueue;
class CDependencyGroup;
class CFinalInput;
class CGameRenderCommandState;
class CGuiRenderCommandState;
class CGuiTextPane;
class CRandom16;
class CStateManager;
enum EColorAssistMode : int;

// The pause screens and the line below them that says what the buttons do.
class CPauseScreenManagerMP1 {
public:
  // The values' names are guesses.
  enum EPauseScreen { kPS_LogBook, kPS_Options, kPS_Inventory, kPS_Gameplay, kPS_Map };
  enum ERotateDirection { kRD_Left, kRD_Right, kRD_None };

  CPauseScreenManagerMP1(EPauseScreen screen, const CDependencyGroup& suits,
                         const CDependencyGroup& ballSuits);
  ~CPauseScreenManagerMP1();

  void Touch(const CStateManager& mgr);
  void Update(CStateManager& mgr, CRandom16& random, float dt, CArchitectureQueue& queue);
  void ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input);
  bool IsFullyLoaded() const;
  bool CanBeginTransition() const;
  void BeginTransitionTo(const CStateManager& mgr, EPauseScreen screen, ERotateDirection direction,
                         float time);
  void PreRender(const CStateManager& mgr);
  void Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState) const;
  void SetColorAssistModeForTextPanes(EColorAssistMode mode);
  bool WantsToEnterMapScreen() const;
  bool WantsToEnterGameplay() const;
  float GetOutOfHelmetFactor() const;

  inline bool GetIsInTransition() const { return mCurrentScreen != mNextScreen; }
  // Whether the player chose to use the pointer while the game was paused.
  inline bool GetSwitchedToPointer() const { return mSwitchedToPointer; }

private:
  bool TryFinishLoad(const CStateManager& mgr);
  void CompleteStateTransition(const CStateManager& mgr);
  void InitializeInstructionsFrame();
  CPauseScreenMP1* NewPauseScreen(EPauseScreen screen, const CStateManager& mgr,
                                  CGuiFrame& frame) const;

  static inline bool IsPauseScreen(EPauseScreen screen) {
    return screen != kPS_Gameplay && screen != kPS_Map;
  }

  EPauseScreen mInitialScreen;
  ERotateDirection mRotateDirection;
  EPauseScreen mCurrentScreen;
  EPauseScreen mNextScreen;
  float mTransitionTime;
  const CDependencyGroup& mSuits;
  const CDependencyGroup& mBallSuits;
  TCachedToken< CGuiFrame > mPauseScreen;
  CGuiFrame* mLoadedPauseScreen;
  TCachedToken< CGuiFrame > mInstructions;
  CGuiFrame* mLoadedInstructions;
  CGuiTextPane* mTextPaneL1;
  CGuiTextPane* mTextPaneR;
  CGuiTextPane* mTextPaneA;
  CGuiTextPane* mTextPaneB;
  CGuiTextPane* mTextPaneReturn;
  CGuiTextPane* mTextPaneNext;
  CGuiTextPane* mTextPaneBack;
  CGuiTextPane* mTextPaneNextText;
  CGuiTextPane* mTextPaneExitText;
  CGuiTextPane* mTextPaneBackText;
  rstl::auto_ptr< CPauseScreenMP1 > mScreen;
  bool mFullyLoaded;
  bool mFadeWithScreen; // false once another screen was asked for
  bool mPointerAtStart;
  bool mSwitchedToPointer;
  bool mShowingSubScreenMenu;
};
CHECK_SIZEOF(CPauseScreenManagerMP1, 0xd0);
