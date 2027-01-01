#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "MetroidPrime/COptionsConsoleMP1.hpp"
#include "MetroidPrime/CPauseScreenMP1.hpp"
#include "MetroidPrime/CYesNoMenu.hpp"
#include "rstl/single_ptr.hpp"

class CGuiGroup;

// The options: control, display and sound, quitting the game, and a picture of the controller with what its buttons
// do. The names of the values are guesses, the fields' are those of their widgets.
class COptionsScreenMP1 : public CPauseScreenMP1 {
public:
  enum ECategory { kOC_Controls, kOC_Display, kOC_Sound, kOC_QuitGame };

  // Everything that can be set. What a way to control the game doesn't have isn't shown.
  enum EOption {
    kO_HudOpacity,
    kO_HelmetVisibility,
    kO_HudLag,
    kO_EnglishHud,
    kO_HintSystem,
    kO_ExtrasAlerts,
    kO_ColorblindMode,
    kO_ColorblindStrength,
    kO_SfxVolume,
    kO_MusicVolume,
    kO_NarrationMode,
    kO_Subtitles,
    kO_ControlScheme,
    kO_SwitchVisorBeam,
    kO_SwapBeamMissile,
    kO_SwapVisorMissile,
    kO_DualStickCameraControl,
    kO_DualStickCameraStickX,
    kO_DualStickCameraStickY,
    kO_DualStickCameraGyroX,
    kO_DualStickCameraGyroY,
    kO_DualStickCursorLock,
    kO_DualStickCursorStickX,
    kO_DualStickCursorStickY,
    kO_DualStickCursorGyroX,
    kO_DualStickCursorGyroY,
    kO_DualStickCameraPitch,
    kO_DualStickJumpPitch,
    kO_DualStickInvertX,
    kO_DualStickInvertY,
    kO_DualStickSpringBall,
    kO_PointerCameraX,
    kO_PointerCameraY,
    kO_PointerCursorX,
    kO_PointerCursorY,
    kO_PointerCursorLock,
    kO_PointerResetCursorLock,
    kO_PointerSpringBall,
    kO_HybridCameraStick,
    kO_HybridCameraGyroX,
    kO_HybridCameraGyroY,
    kO_HybridCursorLock,
    kO_HybridCursorGyroX,
    kO_HybridCursorGyroY,
    kO_HybridCameraPitch,
    kO_HybridJumpPitch,
    kO_HybridInvertX,
    kO_HybridSpringBall,
    kO_ClassicSwapXY,
    kO_ClassicMapButton,
    kO_ClassicInvertX,
    kO_ClassicInvertY,
    kO_ClassicCameraStick,
    kO_ClassicSpringBall,
    kO_RestoreDefaults,
  };

  // What an option is set with.
  enum EOptionType { kOT_Slider, kOT_Double, kOT_Triple, kOT_Quadruple, kOT_RestoreDefaults };

  COptionsScreenMP1(const CPauseScreenManagerMP1* manager, const CStateManager& mgr,
                    CGuiFrame& frame);
  ~COptionsScreenMP1() override;

  void BeginTransitionOut() override;
  bool IsStateTransitioning() const override;
  void Touch() override;
  void Update(CRandom16& random, float dt, CArchitectureQueue& queue) override;
  void ProcessControllerInput(const CFinalInput& input) override;
  void PreRender() override;
  void Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState, float transition,
            float frameAlpha, float outOfHelmet) const override;
  float GetOutOfHelmetFactor() const override;
  bool GetShowingQuitMenu() const override;
  bool GetShowingSubScreenMenu() const override;
  bool TryFinishLoad() override;
  void InitializeFrameScreenSpecific(CStateManager& mgr) override;
  void OnFocusMenuChanged(EFocusMenu old) override;
  void InitializeRightMenu() override;
  int GetNumRightMenuItems() const override;
  bool CanLeftMenuAdvance() const override;
  bool CanRightMenuAdvance() const override;
  void RightMenuSelectionChangedScreenSpecific(int oldSelection, int newSelection) override;

private:
  // The picture of the controller: first a small one, then large with the texts.
  enum EDiagramState {
    kDS_Hidden,
    kDS_FadingIn,
    kDS_Small,
    kDS_FadingOut,
    kDS_ZoomingIn,
    kDS_Large,
    kDS_ZoomingOut,
    kDS_TextFadingOut,
    kDS_TextFadingIn,
  };

  void ProcessDefaultSelectionControllerInput(const CFinalInput& input, int category, int option,
                                              bool startSounds);
  void InitializeDiagramText();
  void InitializeMorphballDiagramText();
  void InitializeFPSDiagramText();
  void UpdateQuitScreen(float dt, CArchitectureQueue& queue);
  void UpdateRestoreDefaultsScreen(float dt);
  void OnSliderSelectionChange(CGuiSliderGroup* const slider, const float value);
  void OnOptionsMenuSelectionChange(CGuiTableGroup* const table, const int oldSelection);
  void SetRightMenuStrings();
  void InitializeOptionController();
  void DeactivateOptionController();

  inline CYesNoMenu* GetActiveMenu() const {
    return mQuitGame.get() != nullptr ? mQuitGame.get() : mRestoreDefaults.get();
  }

  rstl::single_ptr< CYesNoMenu > mQuitGame;
  rstl::single_ptr< CYesNoMenu > mRestoreDefaults;
  rstl::single_ptr< COptionsConsoleMP1 > mConsole;
  CAudioHandle mSliderSound;
  float mOptionAlpha;
  EDiagramState mDiagramState;
  float mDiagramAlpha;
  float mDiagramZoom;
  float mDiagramTextAlpha;
  CGuiWidget* mBaseWidgetDiagramTitle;
  CGuiWidget* mBaseWidgetDiagramText;
  CGuiTextPane* mTextPaneDiagramTitle;
  CGuiTextPane* mTextPaneControlsType;
  CGuiTextPane* mTextPaneToggleMode;
  CGuiTextPane* mTextPaneZL;
  CGuiTextPane* mTextPaneL;
  CGuiTextPane* mTextPaneMinus;
  CGuiTextPane* mTextPaneLeftStick;
  CGuiTextPane* mTextPaneDPadRight;
  CGuiTextPane* mTextPaneDPadUp;
  CGuiTextPane* mTextPaneDPadLeft;
  CGuiTextPane* mTextPaneDPadDown;
  CGuiTextPane* mTextPaneLeftGyro;
  CGuiTextPane* mTextPaneZR;
  CGuiTextPane* mTextPaneR;
  CGuiTextPane* mTextPanePlus;
  CGuiTextPane* mTextPaneX;
  CGuiTextPane* mTextPaneA;
  CGuiTextPane* mTextPaneB;
  CGuiTextPane* mTextPaneY;
  CGuiTextPane* mTextPaneRightStick;
  CGuiTextPane* mTextPaneRightGyro;
  CGuiGroup* mGroupColorAssistMode;
  CGuiGroup* mGroupColorAssistStrength;
  CGuiTextPane* mTextPaneToolTip;
  const char* mNextToolTip;
  float mToolTipDelay;
  bool mMorphballDiagram : 1;
  bool mOptionsVisible : 1;
  bool mDefaultsRestored : 1;

  friend struct COptionsScreenMP1Layout;
};
CHECK_SIZEOF(COptionsScreenMP1, 0x420);

struct COptionsScreenMP1Layout {
  CHECK_OFFSETOF(COptionsScreenMP1, mSliderSound, 0x328);
  CHECK_OFFSETOF(COptionsScreenMP1, mDiagramState, 0x330);
  CHECK_OFFSETOF(COptionsScreenMP1, mBaseWidgetDiagramTitle, 0x340);
  CHECK_OFFSETOF(COptionsScreenMP1, mTextPaneZR, 0x3b0);
  CHECK_OFFSETOF(COptionsScreenMP1, mTextPaneRightGyro, 0x3f0);
  CHECK_OFFSETOF(COptionsScreenMP1, mNextToolTip, 0x410);
};
