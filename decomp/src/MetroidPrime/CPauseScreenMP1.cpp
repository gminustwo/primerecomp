#include "MetroidPrime/CPauseScreenMP1.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "GuiSys/CGuiSliderGroup.hpp"
#include "GuiSys/CGuiTableGroup.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Factories/CScannableObjectInfoMP1.hpp"
#include "MetroidPrime/NInputConverterMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "rstl/TSignal.hpp"

namespace {

const int skNumVisibleItems = 5;
const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

inline void play_sound(const CObjectId& id) {
  NMP1AudioUtils::CSfxManager::SfxStart(id, 127, 64, true, 127, false, 0);
}

// For everything below a widget; models and texts have colors of their own.
void SetColors(CGuiWidget* widget, CColor4f modelColor, CColor4f textColor) {
  for (CGuiWidget* child = widget->ChildWidget(); child != nullptr; child = child->NextWidget()) {
    switch (child->GetWidgetType()) {
    case CGuiWidget::kWT_Widget:
    case CGuiWidget::kWT_TableGroup:
      SetColors(child, modelColor, textColor);
      break;
    case CGuiWidget::kWT_Model:
      child->SetColor(modelColor);
      break;
    case CGuiWidget::kWT_TextPane:
      static_cast< CGuiTextPane* >(child)->TextSupport().SetFontColor(textColor);
      break;
    default:
      break;
    }
  }
}

inline float GetPulseTime(bool on) { return on ? NRenderUtilMPT::GetSecondsMod900() : 0.f; }

inline float Pulse(float time) {
  return CMath::Clamp(0.f, (CMath::FastSinR(time * 10.f - CMath::skPi / 2.f) + 1.f) * 0.5f, 1.f);
}

} // namespace

CPauseScreenMP1::CPauseScreenMP1(const CPauseScreenManagerMP1* manager, const CStateManager& mgr,
                                 CGuiFrame& frame)
: mStateManager(mgr)
, mFrame(frame)
, mFocusMenu(kFM_Invalid)
, mTransitionState(kTS_In)
, mAlpha(0.f)
, mFirstViewRightSelection(0)
, mRightSelection(0)
, x2c_(CVector3f::skZeroVector)
, mRightTableStart(CVector3f::skZeroVector)
, mHighlightPitch(0.f)
, mSliderStart(CVector3f::skZeroVector)
, mTableDoubleStart(CVector3f::skZeroVector)
, mTableTripleStart(CVector3f::skZeroVector)
, mTableQuadrupleStart(CVector3f::skZeroVector)
, mBaseWidgetPivot(nullptr)
, mBaseWidgetBgFrame(nullptr)
, mBaseWidgetLeftSide(nullptr)
, mBaseWidgetLeftLog(nullptr)
, mTableGroupLeftLog(nullptr)
, mBaseWidgetLeftGauges(nullptr)
, mModelLeftHighlight(nullptr)
, mBaseWidgetRightSide(nullptr)
, mBaseWidgetRightLog(nullptr)
, mTableGroupRightLog(nullptr)
, mBaseWidgetRightGauges(nullptr)
, mModelRightHighlight(nullptr)
, mModelTextArrowTop(nullptr)
, mModelTextArrowBottom(nullptr)
, mModelScrollLeftUp(nullptr)
, mModelScrollLeftDown(nullptr)
, mModelScrollRightUp(nullptr)
, mModelScrollRightDown(nullptr)
, mTextPaneBody(nullptr)
, mTextPaneTitle(nullptr)
, mModelTextAlpha(nullptr)
, mBaseWidgetYIcon(nullptr)
, mTextPaneYIcon(nullptr)
, mTextPaneYText(nullptr)
, mSliderGroup(nullptr)
, mTableGroupDouble(nullptr)
, mTableGroupTriple(nullptr)
, mTableGroupQuadruple(nullptr)
, mTextPanePercent(nullptr)
, mManager(manager)
, mLightingChangeCooldown(0.f)
, mReady(false)
, mHandledInput(false)
, mExitPauseScreen(false)
, mCanDraw(false)
, mPulseTextArrowTop(false)
, mPulseTextArrowBottom(false) {
  InitializeFrame();
}

void CPauseScreenMP1::InitializeFrame() {
  mBaseWidgetPivot = mFrame.FindWidget("basewidget_pivot");
  mBaseWidgetBgFrame = mFrame.FindWidget("basewidget_bgframe");
  mBaseWidgetLeftSide = mFrame.FindWidget("basewidget_leftside");
  mBaseWidgetLeftLog = mFrame.FindWidget("basewidget_leftlog");
  mTableGroupLeftLog = static_cast< CGuiTableGroup* >(mFrame.FindWidget("tablegroup_leftlog"));
  mBaseWidgetLeftGauges = mFrame.FindWidget("basewidget_leftguages");
  mModelLeftHighlight = static_cast< CGuiModel* >(mFrame.FindWidget("model_lefthighlight"));
  mBaseWidgetRightSide = mFrame.FindWidget("basewidget_rightside");
  mBaseWidgetRightLog = mFrame.FindWidget("basewidget_rightlog");
  mTableGroupRightLog = static_cast< CGuiTableGroup* >(mFrame.FindWidget("tablegroup_rightlog"));
  mBaseWidgetRightGauges = mFrame.FindWidget("basewidget_rightguages");
  mModelRightHighlight = static_cast< CGuiModel* >(mFrame.FindWidget("model_righthighlight"));
  mModelTextArrowTop = static_cast< CGuiModel* >(mFrame.FindWidget("model_textarrowtop"));
  mModelTextArrowBottom = static_cast< CGuiModel* >(mFrame.FindWidget("model_textarrowbottom"));
  mModelScrollLeftUp = static_cast< CGuiModel* >(mFrame.FindWidget("model_scrollleftup"));
  mModelScrollLeftDown = static_cast< CGuiModel* >(mFrame.FindWidget("model_scrollleftdown"));
  mModelScrollRightUp = static_cast< CGuiModel* >(mFrame.FindWidget("model_scrollrightup"));
  mModelScrollRightDown = static_cast< CGuiModel* >(mFrame.FindWidget("model_scrollrightdown"));

  mTextPaneTitle = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_title"));
  mTextPaneTitle->TextSupport().SetFontColor(gpTweakGuiColors->GetPauseItemBlueColor());
  mTextPaneBody = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_body"));
  mTextPaneBody->SetVisibility(true, NGuiUtils::kTM_Children);
  mTextPaneBody->SetColor(CColor4f(1.f, 1.f, 1.f, 0.f));
  mTextPaneBody->TextSupport().SetFontColor(gpTweakGuiColors->GetPauseItemBlueColor());
  mTextPaneBody->TextSupport().SetScrollPageIndex(0);
  mTextPaneBody->TextSupport().SetText(rstl::u16string_l(u""), nullptr, false,
                                       CGuiTextSupport::kFR_No);
  mTextPaneBody->TextSupport().SetJustification(NGuiUtils::kJH_Left);
  mTextPaneBody->TextSupport().SetVerticalJustification(NGuiUtils::kJV_Top);

  mBaseWidgetYIcon = mFrame.FindWidget("basewidget_yicon");
  mBaseWidgetYIcon->SetVisibility(false, NGuiUtils::kTM_Children);
  mModelTextAlpha = static_cast< CGuiModel* >(mFrame.FindWidget("model_textalpha"));
  mTextPaneYIcon = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_yicon"));
  mTextPaneYText = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_ytext"));
  mTextPaneYIcon->TextSupport().SetText(CStringTableMPT::GetString("[500EC6A0]_ZoomButton"),
                                        nullptr, false, CGuiTextSupport::kFR_No);
  mTextPaneYText->SetColor(gpTweakGuiColors->GetPauseItemBlueColor());
  if (COsContext::GetLanguage() == COsContext::kLA_Dutch) {
    mTextPaneYIcon->SetO2PTransform(mTextPaneYIcon->GetIdleXform() *
                                    CTransform4f::Translate(0.f, 0.2f, 0.f));
  }

  mSliderGroup = static_cast< CGuiSliderGroup* >(mFrame.FindWidget("slidergroup_slider"));
  mTableGroupDouble = static_cast< CGuiTableGroup* >(mFrame.FindWidget("tablegroup_double"));
  mTableGroupTriple = static_cast< CGuiTableGroup* >(mFrame.FindWidget("tablegroup_triple"));
  mTableGroupQuadruple = static_cast< CGuiTableGroup* >(mFrame.FindWidget("tablegroup_quadruple"));
  mTextPanePercent = static_cast< CGuiTextPane* >(mFrame.FindWidget("textpane_percent"));
  mTextPanePercent->SetColor(skWhite);
  mTextPanePercent->TextSupport().SetFontColor(gpTweakGuiColors->GetPauseItemBlueColor());
  {
    const CPlayerStateMP1* const playerState = GameLogicMP1(mStateManager).GetPlayerState();
    const int items = gpGameState->IsIntroLevel() ? 0 : playerState->GetCurrItemPercentage();
    const rstl::pair< int, int > scans = playerState->CalculateScanPair();
    const int log = scans.second == 0 ? 0 : scans.first * 100 / scans.second;
    rstl::reserved_vector< CMessageTableManager::STextParam, 5 > params;
    CMessageTableManager::STextParam itemParam;
    itemParam.mNumber = CMessageTableManager::SInteger{items, 1};
    params.push_back(itemParam);
    CMessageTableManager::STextParam logParam;
    logParam.mNumber = CMessageTableManager::SInteger{log, 1};
    params.push_back(logParam);
    rstl::u16string text;
    CStringTableMPT::GetString("ItemAndLogPercentMsg", params, text);
    mTextPanePercent->TextSupport().SetText(text, "ItemAndLogPercentMsg", false,
                                            CGuiTextSupport::kFR_No);
  }

  mBaseWidgetControllerDiagram = mFrame.FindWidget("basewidget_controllerdiagram");
  mBaseWidgetControllerDiagram->SetVisibility(false, NGuiUtils::kTM_Children);

  mRightTableStart = mTableGroupRightLog->GetWorkerWidget(0)->GetIdlePosition();
  mHighlightPitch = mTableGroupRightLog->GetWorkerWidget(1)->GetIdlePosition().GetY() -
                    mRightTableStart.GetY();
  mSliderStart = mSliderGroup->GetIdlePosition();
  mTableDoubleStart = mTableGroupDouble->GetIdlePosition();
  mTableTripleStart = mTableGroupTriple->GetIdlePosition();
  mTableQuadrupleStart = mTableGroupQuadruple->GetIdlePosition();
  for (int i = 0; i < 5; ++i) {
    mTableGroupLeftLog->GetWorkerWidget(i)->SetIsEnabled(true);
  }
  for (int i = 0; i < mTableGroupRightLog->GetElementCount(); ++i) {
    CGuiWidget* const worker = mTableGroupRightLog->GetWorkerWidget(i);
    worker->SetO2PTransform(
        CTransform4f::Translate(mRightTableStart + CVector3f(0.f, mHighlightPitch * i, 0.f)));
    worker->SetIsEnabled(true);
  }
  for (int i = 1; i <= 5; ++i) {
    CGuiTextPane* const title =
        static_cast< CGuiTextPane* >(mFrame.FindWidget(CBasics::Stringize("textpane_title%d", i)));
    title->TextSupport().SetText(rstl::u16string_l(u""), nullptr, false, CGuiTextSupport::kFR_No);
    title->TextSupport().SetFontColor(gpTweakGuiColors->GetPauseItemBlueColor());
    mTextPaneTitles.push_back(title);
    mModelTitles.push_back(
        static_cast< CGuiModel* >(mFrame.FindWidget(CBasics::Stringize("model_title%d", i))));
  }
  for (int i = 1; i <= 5; ++i) {
    mModelRightTitleDecos.push_back(static_cast< CGuiModel* >(
        mFrame.FindWidget(CBasics::Stringize("model_righttitledeco%d", i))));
  }
  for (int i = 0; i < 5; ++i) {
    CGuiTextPane* const category = static_cast< CGuiTextPane* >(
        mFrame.FindWidget(CBasics::Stringize("textpane_category%d", i)));
    category->TextSupport().SetText(rstl::u16string_l(u""), nullptr, false,
                                    CGuiTextSupport::kFR_No);
    category->TextSupport().SetFontColor(gpTweakGuiColors->GetPauseItemBlueColor());
    mTextPaneCategories.push_back(category);
    mModelCategories.push_back(
        static_cast< CGuiModel* >(mFrame.FindWidget(CBasics::Stringize("model_category%d", i))));
  }
  for (int i = 0; i < 20; ++i) {
    mImagePanes.push_back(reinterpret_cast< CAuiImagePane* >(
        mFrame.FindWidget(CScannableObjectInfoMP1::GetPanelWidgetName(
            static_cast< CScannableObjectInfoMP1::EPanelType >(i)))));
  }

  mTableGroupLeftLog->SetUserSelection(0);
  mTableGroupRightLog->SetUserSelection(1);
  mBaseWidgetLeftGauges->SetVisibility(false, NGuiUtils::kTM_Children);
  mBaseWidgetRightGauges->SetVisibility(false, NGuiUtils::kTM_Children);
  SetColors(mBaseWidgetLeftLog, gpTweakGuiColors->GetPauseItemAmberColor(),
            gpTweakGuiColors->GetPauseItemBlueColor());
  if (IsOverridingRightMenuColors()) {
    OverrideFrameColors(false, gpTweakGuiColors->GetPauseItemAmberColor(),
                        gpTweakGuiColors->GetPauseItemBlueColor());
  } else {
    SetColors(mBaseWidgetRightLog, gpTweakGuiColors->GetPauseItemAmberColor(),
              gpTweakGuiColors->GetPauseItemBlueColor());
  }
  for (CGuiWidget* child = mBaseWidgetBgFrame->ChildWidget(); child != nullptr;
       child = child->NextWidget()) {
    child->SetColor(gpTweakGuiColors->GetPauseItemAmberColor());
  }

  CColor4f dimColor = gpTweakGuiColors->GetPauseItemAmberColor();
  dimColor.SetAlpha(0.2f);
  mModelScrollLeftUp->SetColor(dimColor);
  mModelScrollLeftDown->SetColor(dimColor);
  mModelScrollRightUp->SetColor(dimColor);
  mModelScrollRightDown->SetColor(dimColor);
  mModelTextArrowTop->SetColor(dimColor);
  mModelTextArrowBottom->SetColor(dimColor);
  SetColors(mSliderGroup, gpTweakGuiColors->GetPauseItemAmberColor(),
            gpTweakGuiColors->GetPauseItemBlueColor());
  SetColors(mTableGroupDouble, gpTweakGuiColors->GetPauseItemAmberColor(),
            gpTweakGuiColors->GetPauseItemBlueColor());
  SetColors(mTableGroupTriple, gpTweakGuiColors->GetPauseItemAmberColor(),
            gpTweakGuiColors->GetPauseItemBlueColor());
  SetColors(mTableGroupQuadruple, gpTweakGuiColors->GetPauseItemAmberColor(),
            gpTweakGuiColors->GetPauseItemBlueColor());
  UpdateMenuHighlights(mTableGroupDouble, gpTweakGuiColors->GetPauseOptionActiveColor(),
                       gpTweakGuiColors->GetPauseOptionInactiveColor());
  UpdateMenuHighlights(mTableGroupTriple, gpTweakGuiColors->GetPauseOptionActiveColor(),
                       gpTweakGuiColors->GetPauseOptionInactiveColor());
  UpdateMenuHighlights(mTableGroupQuadruple, gpTweakGuiColors->GetPauseOptionActiveColor(),
                       gpTweakGuiColors->GetPauseOptionInactiveColor());
  UpdateMenuHighlights(mTableGroupLeftLog, CColor4f(1.f, 1.f, 1.f, 1.f),
                       CColor4f(1.f, 1.f, 1.f, 0.5f));
  UpdateMenuHighlights(mTableGroupRightLog, CColor4f(1.f, 1.f, 1.f, 1.f),
                       CColor4f(1.f, 1.f, 1.f, 0.5f));
  mSliderGroup->SetVisibility(false, NGuiUtils::kTM_Children);
  mTableGroupDouble->SetIsVisible(false);
  mTableGroupTriple->SetIsVisible(false);
  mTableGroupQuadruple->SetIsVisible(false);
  mTableGroupDouble->SetVertical(false);
  mTableGroupTriple->SetVertical(false);
  mTableGroupQuadruple->SetVertical(false);

  mTableGroupLeftLog->SetMenuAdvanceCallback(
      TFunctorR< void, CGuiTableGroup* const >(this, &CPauseScreenMP1::OnLeftMenuAdvance));
  mTableGroupLeftLog->SetMenuSelectionChangeCallback(
      TFunctorR< void, CGuiTableGroup* const, const int >(
          this, &CPauseScreenMP1::OnGenericMenuSelectionChange));
  mTableGroupRightLog->SetMenuAdvanceCallback(
      TFunctorR< void, CGuiTableGroup* const >(this, &CPauseScreenMP1::OnRightMenuAdvance));
  mTableGroupRightLog->SetMenuSelectionChangeCallback(
      TFunctorR< void, CGuiTableGroup* const, const int >(
          this, &CPauseScreenMP1::OnGenericMenuSelectionChange));
  mTableGroupRightLog->SetMenuCancelCallback(
      TFunctorR< void, CGuiTableGroup* const >(this, &CPauseScreenMP1::OnRightMenuCancel));
  mSliderGroup->SetSelectionChangedCallback(
      TFunctorR< void, CGuiSliderGroup* const, const float >());
  mTableGroupDouble->SetMenuSelectionChangeCallback(
      TFunctorR< void, CGuiTableGroup* const, const int >());
  mTableGroupTriple->SetMenuSelectionChangeCallback(
      TFunctorR< void, CGuiTableGroup* const, const int >());
  mTableGroupQuadruple->SetMenuSelectionChangeCallback(
      TFunctorR< void, CGuiTableGroup* const, const int >());
  mTextPanePercent->SetIsAlwaysDepthRead(false);
  mTextPaneYIcon->SetIsAlwaysDepthRead(false);
  mTextPaneYText->SetIsAlwaysDepthRead(false);
}

CPauseScreenMP1::~CPauseScreenMP1() { mTextPaneBody->TextSupport().ReleaseSceneNodeProxies(); }

void CPauseScreenMP1::SetFocusMenu(EFocusMenu menu) {
  if (mFocusMenu == menu) {
    return;
  }
  const EFocusMenu old = mFocusMenu;
  const CColor4f activeColor(1.f, 1.f, 1.f, 1.f);
  const CColor4f textColor = gpTweakGuiColors->GetPauseItemBlueColor();
  const CColor4f inactiveColor(1.f, 1.f, 1.f, 0.5f);
  switch (old) {
  case kFM_LeftMenu:
    mBaseWidgetLeftLog->SetColor(inactiveColor);
    mTableGroupLeftLog->SetIsActive(false);
    break;
  case kFM_Invalid:
  case kFM_RightMenu:
    if (IsOverridingRightMenuColors()) {
      OverrideFrameColors(false, gpTweakGuiColors->GetPauseItemAmberColor(), textColor);
    } else {
      mBaseWidgetRightLog->SetColor(inactiveColor);
    }
    mTableGroupRightLog->SetIsActive(false);
    break;
  case kFM_TextScroll:
    play_sound(NMP1AudioSounds::SFXui_x_invback_00_oneshot);
    break;
  }

  mFocusMenu = menu;
  switch (menu) {
  case kFM_LeftMenu:
    if (old == kFM_RightMenu) {
      play_sound(NMP1AudioSounds::SFXui_x_invback_00_oneshot);
    }
    mBaseWidgetLeftLog->SetColor(activeColor);
    mTableGroupLeftLog->SetIsActive(true);
    UpdateMenuHighlights(mTableGroupLeftLog, CColor4f(1.f, 1.f, 1.f, 1.f),
                         CColor4f(1.f, 1.f, 1.f, 0.5f));
    mFirstViewRightSelection = 0;
    mRightSelection = 0;
    mTableGroupRightLog->SetUserSelection(1);
    UpdateMenuHighlights(mTableGroupRightLog, CColor4f(1.f, 1.f, 1.f, 1.f),
                         CColor4f(1.f, 1.f, 1.f, 0.5f));
    break;
  case kFM_RightMenu:
    if (IsOverridingRightMenuColors()) {
      OverrideFrameColors(true, gpTweakGuiColors->GetPauseItemAmberColor(), textColor);
    } else {
      mBaseWidgetRightLog->SetColor(activeColor);
    }
    mTableGroupRightLog->SetIsActive(true);
    UpdateMenuHighlights(mTableGroupRightLog, CColor4f(1.f, 1.f, 1.f, 1.f),
                         CColor4f(1.f, 1.f, 1.f, 0.5f));
    break;
  case kFM_TextScroll:
    mBaseWidgetLeftLog->SetColor(inactiveColor);
    if (IsOverridingRightMenuColors()) {
      OverrideFrameColors(false, gpTweakGuiColors->GetPauseItemAmberColor(), textColor);
    } else {
      mBaseWidgetRightLog->SetColor(inactiveColor);
    }
    mTableGroupLeftLog->SetIsActive(false);
    mTableGroupRightLog->SetIsActive(false);
    break;
  default:
    break;
  }
  OnFocusMenuChanged(old);
}

void CPauseScreenMP1::UpdateMenuHighlights(CGuiTableGroup* table, CColor4f selected,
                                           CColor4f unselected) {
  if (table == nullptr) {
    return;
  }
  const bool active = table != mTableGroupRightLog || mFocusMenu == kFM_RightMenu;
  table->UpdateWorkerHighlights(selected, unselected);
  if (table == mTableGroupRightLog) {
    const int selection = mRightSelection % skNumVisibleItems;
    mModelRightHighlight->SetO2PTransform(
        mModelRightHighlight->GetIdleXform() *
        CTransform4f::Translate(CVector3f(
            0.f, mHighlightPitch * (mRightSelection - mFirstViewRightSelection), -0.f)));
    mModelRightHighlight->SetVisibility(mFocusMenu == kFM_RightMenu, NGuiUtils::kTM_Children);
    if (IsOverridingRightMenuColors()) {
      OverrideMenuHighlights(active, selection, selected, unselected);
    } else {
      for (int i = 0; i < mModelTitles.size(); ++i) {
        const CColor4f& color = gpTweakGuiColors->GetPauseItemAmberColor();
        const float alpha = active && i == selection ? 1.f : 0.5f;
        mModelTitles[i]->SetColor(CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(),
                                           alpha * color.GetAlpha()));
      }
    }
  } else {
    const int selection = mTableGroupLeftLog->GetUserSelection();
    mModelLeftHighlight->SetO2PTransform(
        mModelLeftHighlight->GetIdleXform() *
        CTransform4f::Translate(CVector3f(0.f, mHighlightPitch * selection, -0.f)));
    for (int i = 0; i < mModelCategories.size(); ++i) {
      const CColor4f& color = gpTweakGuiColors->GetPauseItemAmberColor();
      const float alpha = i == selection ? 1.f : 0.5f;
      mModelCategories[i]->SetColor(CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(),
                                             alpha * color.GetAlpha()));
    }
  }
}

void CPauseScreenMP1::Update(CRandom16& random, float dt, CArchitectureQueue& queue) {
  mCanDraw = true;
  mFrame.Update(dt);
  mAlpha = CMath::NeonMin(dt * 2.f + mAlpha, 1.f);

  const int numItems = GetNumRightMenuItems();
  const float upTime = GetPulseTime(mFocusMenu == kFM_RightMenu && mFirstViewRightSelection > 0);
  const float downTime = GetPulseTime(mFocusMenu == kFM_RightMenu &&
                                      mFirstViewRightSelection + skNumVisibleItems < numItems);
  const float upAlpha = Pulse(upTime);
  const float downAlpha = Pulse(downTime);
  {
    CColor4f dimColor = gpTweakGuiColors->GetPauseItemAmberColor();
    dimColor.SetAlpha(0.2f);
    mModelScrollRightUp->SetColor(
        CColor4f::Lerp(dimColor, gpTweakGuiColors->GetPauseItemAmberColor(), upAlpha));
    mModelScrollRightDown->SetColor(
        CColor4f::Lerp(dimColor, gpTweakGuiColors->GetPauseItemAmberColor(), downAlpha));
  }

  const float topTime = GetPulseTime(mPulseTextArrowTop);
  const float bottomTime = GetPulseTime(mPulseTextArrowBottom);
  const float topAlpha = Pulse(topTime);
  const float bottomAlpha = Pulse(bottomTime);
  CColor4f dimColor = gpTweakGuiColors->GetPauseItemAmberColor();
  dimColor.SetAlpha(0.2f);
  mModelTextArrowTop->SetColor(
      CColor4f::Lerp(dimColor, gpTweakGuiColors->GetPauseItemAmberColor(), topAlpha));
  mModelTextArrowBottom->SetColor(
      CColor4f::Lerp(dimColor, gpTweakGuiColors->GetPauseItemAmberColor(), bottomAlpha));

  if (!(__builtin_fabsf(mLightingChangeCooldown) < 1e-5f)) {
    mLightingChangeCooldown = CMath::NeonMax(mLightingChangeCooldown - dt, 0.f);
  }
}

void CPauseScreenMP1::ProcessControllerInput(const CFinalInput& input) {
  mHandledInput = false;
  if (mTransitionState == kTS_In) {
    mFrame.ProcessControllerInput(
        NInputConverterMP1::ConvertFinalInputToWidgetInput(mStateManager, input));
  }
}

void CPauseScreenMP1::PreRender() {}

void CPauseScreenMP1::Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState,
                           float transition, float frameAlpha, float outOfHelmet) const {
  mBaseWidgetPivot->SetColor(CColor4f(1.f, 1.f, 1.f, mAlpha * transition));
  mBaseWidgetBgFrame->SetColor(CColor4f(1.f, 1.f, 1.f, frameAlpha));
  mFrame.Draw(state, 0.f, 0.0006103497f,
              CGuiWidgetDrawParms(1.f, CVector3f(0.f, 0.f, outOfHelmet * -15.f), false));
}

void CPauseScreenMP1::InitializeRightMenu() {
  mFirstViewRightSelection = 0;
  mRightSelection = 0;
  mTableGroupRightLog->SetUserSelection(1);
  UpdateMenuHighlights(mTableGroupRightLog, CColor4f(1.f, 1.f, 1.f, 1.f),
                       CColor4f(1.f, 1.f, 1.f, 0.5f));
}

void CPauseScreenMP1::RightMenuSelectionChanged(int oldSelection, int newSelection) {
  const int numItems = GetNumRightMenuItems();
  const int old = mRightSelection;
  mRightSelection = CMath::Clamp(0, old + (newSelection - oldSelection), numItems - 1);
  if (old != mRightSelection) {
    play_sound(NMP1AudioSounds::SFXui_x_invsel_00_oneshot);
  }
  if (mRightSelection < mFirstViewRightSelection) {
    mFirstViewRightSelection = mRightSelection;
  } else if (mRightSelection >= mFirstViewRightSelection + skNumVisibleItems) {
    mFirstViewRightSelection = mRightSelection - (skNumVisibleItems - 1);
  }
  mTableGroupRightLog->SetUserSelection(mRightSelection - mFirstViewRightSelection + 1);
  UpdateMenuHighlights(mTableGroupRightLog, CColor4f(1.f, 1.f, 1.f, 1.f),
                       CColor4f(1.f, 1.f, 1.f, 0.5f));
  RightMenuSelectionChangedScreenSpecific(oldSelection, newSelection);
}

void CPauseScreenMP1::RightMenuScrolledSoUpdateChozoIcons() {
  const int first = mFirstViewRightSelection % skNumVisibleItems;
  for (int i = 0; i < mModelTitles.size(); ++i) {
    if (CGuiModel* const model = mModelTitles[i]) {
      const int row = (i < first ? skNumVisibleItems : 0) - first;
      model->SetO2PTransform(
          CTransform4f::Translate(CVector3f(0.f, mHighlightPitch * row, -0.f)) *
          model->GetIdleXform());
    }
  }
}

void CPauseScreenMP1::RightMenuScrollResetSoResetChozoIcons() {
  for (int i = 0; i < mModelTitles.size(); ++i) {
    if (CGuiModel* const model = mModelTitles[i]) {
      model->SetO2PTransform(model->GetIdleXform());
    }
  }
}

void CPauseScreenMP1::StartLightingChangeCooldown() { mLightingChangeCooldown = 0.05f; }

void CPauseScreenMP1::OnLeftMenuAdvance(CGuiTableGroup* table) {
  if (CanLeftMenuAdvance()) {
    SetFocusMenu(kFM_RightMenu);
    mHandledInput = true;
    play_sound(NMP1AudioSounds::SFXui_x_invchoos_00_oneshot);
  }
}

void CPauseScreenMP1::OnGenericMenuSelectionChange(CGuiTableGroup* table, int oldSelection) {
  UpdateMenuHighlights(table, CColor4f(1.f, 1.f, 1.f, 1.f), CColor4f(1.f, 1.f, 1.f, 0.5f));
  if (mTableGroupLeftLog == table) {
    play_sound(NMP1AudioSounds::SFXui_x_invsel_00_oneshot);
    InitializeRightMenu();
  } else {
    RightMenuSelectionChanged(oldSelection, mTableGroupRightLog->GetUserSelection());
  }
}

void CPauseScreenMP1::OnRightMenuAdvance(CGuiTableGroup* table) {
  if (CanRightMenuAdvance() && !mHandledInput) {
    SetFocusMenu(kFM_TextScroll);
    play_sound(NMP1AudioSounds::SFXui_x_invchoos_00_oneshot);
  }
}

void CPauseScreenMP1::OnRightMenuCancel(CGuiTableGroup* table) { SetFocusMenu(kFM_LeftMenu); }
