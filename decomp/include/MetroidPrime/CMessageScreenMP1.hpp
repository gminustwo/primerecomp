#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "types.h"

class CGuiFrame;
class CGuiRenderCommandState;
class CGuiTextPane;
class CGuiWidget;
class CStateManager;
enum EColorAssistMode : int;

// A message over the whole screen, turned page by page. The names are the GameCube game's, or its
// widgets' names.
class CMessageScreenMP1 {
public:
  CMessageScreenMP1(uint message, float time, bool largeText);
  ~CMessageScreenMP1();

  // False once it is over.
  bool Update(const CStateManager& mgr, float dt, float blurAmount);
  void ProcessControllerInput(const CStateManager& mgr);
  void Draw(CGuiRenderCommandState& state) const;
  void SetColorAssistModeForTextPanes(EColorAssistMode mode);
  inline void Exit() { mExit = true; } // the name is a guess

private:
  CStringTableMPT mMessage;
  TCachedToken< CGuiFrame > mFrame;
  CGuiFrame* mLoadedFrame;
  CGuiTextPane* mTextPaneMessage;
  CGuiWidget* mBaseWidgetTop;
  CGuiWidget* mBaseWidgetCenter;
  CGuiWidget* mBaseWidgetBottom;
  CGuiTextPane* mTextPaneButton;
  CGuiWidget* mModelTop;
  CGuiWidget* mModelCenter;
  CGuiWidget* mModelBottom;
  CGuiWidget* mModelBg;
  CGuiWidget* mModelVideoBand;
  CVector3f mTopPos;
  CVector3f mBottomPos;
  CVector3f mVideoBandPos;
  float mVideoBandOffset;
  int mPage;
  float mBlurAmount;
  float mCenterAlpha;
  float mDelayTime;
  bool mExit : 1;
  bool mLargeText : 1;
};
CHECK_SIZEOF(CMessageScreenMP1, 0xc8);
