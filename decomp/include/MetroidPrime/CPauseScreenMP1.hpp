#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CArchitectureQueue;
class CAuiImagePane;
class CColor4f;
class CFinalInput;
class CGameRenderCommandState;
class CGuiFrame;
class CGuiModel;
class CGuiRenderCommandState;
class CGuiSliderGroup;
class CGuiTableGroup;
class CGuiTextPane;
class CGuiWidget;
class CPauseScreenManagerMP1;
class CRandom16;
class CStateManager;

// What the three pause screens have in common: a menu on the left, one on the right with what is in the selected
// category, and a text. The fields' names are the GameCube game's or their widgets'.
class CPauseScreenMP1 {
public:
  // The values' names are the GameCube game's.
  enum EFocusMenu { kFM_Invalid = -1, kFM_LeftMenu, kFM_RightMenu, kFM_TextScroll };
  enum ETransitionState { kTS_In, kTS_Changing, kTS_Out }; // the names are guesses

  CPauseScreenMP1(const CPauseScreenManagerMP1* manager, const CStateManager& mgr,
                  CGuiFrame& frame);

  virtual ~CPauseScreenMP1();
  virtual void BeginTransitionOut() {}
  virtual bool IsStateTransitioning() const { return false; }
  virtual void Touch() {}
  virtual void Update(CRandom16& random, float dt, CArchitectureQueue& queue);
  virtual void ProcessControllerInput(const CFinalInput& input);
  virtual void PreRender();
  virtual void Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState,
                    float transition, float frameAlpha, float outOfHelmet) const;
  virtual float GetOutOfHelmetFactor() const { return 0.f; }
  virtual bool GetShowingQuitMenu() const { return false; }
  virtual bool GetShowingSubScreenMenu() const { return false; }
  virtual bool TryFinishLoad() = 0;
  virtual void InitializeFrameScreenSpecific(CStateManager& mgr) = 0;
  virtual void OnFocusMenuChanged(EFocusMenu old) {}
  virtual void InitializeRightMenu();
  virtual int GetNumRightMenuItems() const = 0;
  virtual bool IsOverridingRightMenuColors() const { return false; }
  virtual bool CanLeftMenuAdvance() const { return true; }
  virtual bool CanRightMenuAdvance() const { return true; }
  virtual void RightMenuSelectionChangedScreenSpecific(int oldSelection, int newSelection) {}
  virtual void OverrideFrameColors(bool active, const CColor4f& frameColor,
                                   const CColor4f& textColor) {}
  virtual void OverrideMenuHighlights(bool active, int selection, const CColor4f& selected,
                                      const CColor4f& unselected) {}

  // These two are in CPauseScreenManagerMP1.cpp.
  bool CheckLoadComplete(CStateManager& mgr);
  bool WantsToEnterGameplay() const;

  inline bool GetIsReady() const { return mReady; }
  inline bool GetCanDraw() const { return mCanDraw; }
  inline float GetAlpha() const { return mAlpha; }
  inline EFocusMenu GetFocusMenu() const { return mFocusMenu; }
  inline ETransitionState GetTransitionState() const { return mTransitionState; }

protected:
  void InitializeFrame();
  void SetFocusMenu(EFocusMenu menu);
  void UpdateMenuHighlights(CGuiTableGroup* table, CColor4f selected, CColor4f unselected);
  void RightMenuSelectionChanged(int oldSelection, int newSelection);
  void RightMenuScrolledSoUpdateChozoIcons();
  void RightMenuScrollResetSoResetChozoIcons();
  void StartLightingChangeCooldown();
  void OnLeftMenuAdvance(CGuiTableGroup* table);
  void OnGenericMenuSelectionChange(CGuiTableGroup* table, int oldSelection);
  void OnRightMenuAdvance(CGuiTableGroup* table);
  void OnRightMenuCancel(CGuiTableGroup* table);

  const CStateManager& mStateManager;
  CGuiFrame& mFrame;
  EFocusMenu mFocusMenu;
  ETransitionState mTransitionState;
  float mAlpha;
  int mFirstViewRightSelection;
  int mRightSelection;
  CVector3f x2c_;
  CVector3f mRightTableStart;
  float mHighlightPitch;
  CVector3f mSliderStart;
  CVector3f mTableDoubleStart;
  CVector3f mTableTripleStart;
  CVector3f mTableQuadrupleStart;
  CGuiWidget* mBaseWidgetPivot;
  CGuiWidget* mBaseWidgetBgFrame;
  CGuiWidget* mBaseWidgetLeftSide;
  CGuiWidget* mBaseWidgetLeftLog;
  CGuiTableGroup* mTableGroupLeftLog;
  CGuiWidget* mBaseWidgetLeftGauges;
  CGuiModel* mModelLeftHighlight;
  CGuiWidget* mBaseWidgetRightSide;
  CGuiWidget* mBaseWidgetRightLog;
  CGuiTableGroup* mTableGroupRightLog;
  CGuiWidget* mBaseWidgetRightGauges;
  CGuiModel* mModelRightHighlight;
  CGuiModel* mModelTextArrowTop;
  CGuiModel* mModelTextArrowBottom;
  CGuiModel* mModelScrollLeftUp;
  CGuiModel* mModelScrollLeftDown;
  CGuiModel* mModelScrollRightUp;
  CGuiModel* mModelScrollRightDown;
  rstl::reserved_vector< CAuiImagePane*, 20 > mImagePanes;
  rstl::reserved_vector< CGuiTextPane*, 5 > mTextPaneCategories;
  rstl::reserved_vector< CGuiModel*, 5 > mModelCategories;
  rstl::reserved_vector< CGuiTextPane*, 5 > mTextPaneTitles;
  rstl::reserved_vector< CGuiModel*, 5 > mModelTitles;
  rstl::reserved_vector< CGuiModel*, 5 > mModelRightTitleDecos;
  CGuiTextPane* mTextPaneBody;
  CGuiTextPane* mTextPaneTitle;
  CGuiModel* mModelTextAlpha;
  CGuiWidget* mBaseWidgetYIcon;
  CGuiTextPane* mTextPaneYIcon;
  CGuiTextPane* mTextPaneYText;
  CGuiSliderGroup* mSliderGroup;
  CGuiTableGroup* mTableGroupDouble;
  CGuiTableGroup* mTableGroupTriple;
  CGuiTableGroup* mTableGroupQuadruple;
  CGuiTextPane* mTextPanePercent;
  CGuiWidget* mBaseWidgetControllerDiagram;
  const CPauseScreenManagerMP1* mManager;
  float mLightingChangeCooldown;
  bool mReady : 1;
  bool mHandledInput : 1;
  bool mExitPauseScreen : 1;
  bool mCanDraw : 1;
  bool mPulseTextArrowTop : 1;
  bool mPulseTextArrowBottom : 1;

  friend struct CPauseScreenMP1Layout;
};
CHECK_SIZEOF(CPauseScreenMP1, 0x310);

struct CPauseScreenMP1Layout {
  CHECK_OFFSETOF(CPauseScreenMP1, mFocusMenu, 0x18);
  CHECK_OFFSETOF(CPauseScreenMP1, mHighlightPitch, 0x44);
  CHECK_OFFSETOF(CPauseScreenMP1, mBaseWidgetPivot, 0x78);
  CHECK_OFFSETOF(CPauseScreenMP1, mImagePanes, 0x108);
  CHECK_OFFSETOF(CPauseScreenMP1, mTextPaneBody, 0x2a0);
  CHECK_OFFSETOF(CPauseScreenMP1, mManager, 0x300);
};
