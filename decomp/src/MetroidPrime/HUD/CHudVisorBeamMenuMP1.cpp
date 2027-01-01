#include "MetroidPrime/HUD/CHudVisorBeamMenuMP1.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"

static const char* const skMenuTitleWidgetNames[] = {"textpane_visormenu", "textpane_beammenu"};
static const char* const skBaseTitleWidgetNames[] = {"basewidget_visormenutitle", "basewidget_beammenutitle"};
static const char* const skBaseWidgetNames[] = {"basewidget_visormenu", "basewidget_beammenu"};
static const char* const skIconsWidgetNames[] = {"basewidget_visormenuicons", "basewidget_beammenuicons"};
static const char* const skWidgetBaseNames[] = {"model_visor", "model_beam"};
static const char* const skDecorWidgetNames[] = {"basewidget_visormenudecor", "basewidget_beammenudecor"};
static const char* const skDecor2WidgetNames[] = {"model_visorDecor2", "model_beamDecor2"};
static const CObjectId* const skSelectionSounds[] = {&NMP1AudioSounds::SFXui_x_visorsel_00_oneshot,
                                                     &NMP1AudioSounds::SFXui_x_weapsel_00_oneshot};
static const char skWidgetIndices[][5] = {"1032", "3210"};
// Where each item is, counted clockwise from the top. The second line is for the classic controls.
static const int skVisorPositions[][4] = {{0, 3, 1, 2}, {0, 1, 3, 2}};
static const int skBeamPositions[][4] = {{0, 2, 1, 3}, {0, 2, 1, 3}};
static const float kEpsilon = 1.1920929e-07f;

static CColor4f get_icon_color(CHudVisorBeamMenuMP1::EVisorBeamMenu type, int idx, const CColor4f& color) {
  if (type == CHudVisorBeamMenuMP1::kVBM_Visor) {
    return color;
  }
  const CColor4f clamped = CColor4f::Clamp(color, 0.0f, 1.0f);
  const CTrilogyUtilMPT::EColorAssistMode mode = gpGameState->GetGameOptions().GetColorAssistMode();
  const bool assist12 = mode == CTrilogyUtilMPT::kCAM_Mode1 || mode == CTrilogyUtilMPT::kCAM_Mode2;
  const bool assist3 = mode == CTrilogyUtilMPT::kCAM_Mode3;
  switch (idx) {
  case 0:
    return CColor4f::Modulate(clamped, assist12  ? gpTweakGuiColors->GetPowerBeamColorAssist1()
                                       : assist3 ? gpTweakGuiColors->GetPowerBeamColorAssist3()
                                                 : gpTweakGuiColors->GetPowerBeamColor());
  case 1:
    return CColor4f::Modulate(clamped, gpTweakGuiColors->GetIceBeamColor());
  case 2:
    return CColor4f::Modulate(clamped, assist12  ? gpTweakGuiColors->GetWaveBeamColorAssist1()
                                       : assist3 ? gpTweakGuiColors->GetWaveBeamColorAssist3()
                                                 : gpTweakGuiColors->GetWaveBeamColor());
  case 3:
    return CColor4f::Modulate(clamped, assist12 ? gpTweakGuiColors->GetPlasmaBeamColorAssist1()
                                                : gpTweakGuiColors->GetPlasmaBeamColor());
  default:
    return clamped;
  }
}

static const char* get_string_id(CHudVisorBeamMenuMP1::EVisorBeamMenu type, int item) {
  const bool english = gpGameState->GetGameOptions().GetIsEnglishHud();
  if (type == CHudVisorBeamMenuMP1::kVBM_Beam) {
    switch (item) {
    case 0:
      return english ? "[0B6267A0]_PowerBeam" : "[6A403A19]_PowerBeam";
    case 1:
      return english ? "[0B6267A0]_IceBeam" : "[6A403A19]_IceBeam";
    case 2:
      return english ? "[0B6267A0]_WaveBeam" : "[6A403A19]_WaveBeam";
    case 3:
      return english ? "[0B6267A0]_PlasmaBeam" : "[6A403A19]_PlasmaBeam";
    }
  } else if (type == CHudVisorBeamMenuMP1::kVBM_Visor) {
    switch (item) {
    case 0:
      return english ? "[0B6267A0]_CombatVisor" : "[6A403A19]_CombatVisor";
    case 1:
      return english ? "[0B6267A0]_XRayVisor" : "[6A403A19]_XRayVisor";
    case 2:
      return english ? "[0B6267A0]_ScanVisor" : "[6A403A19]_ScanVisor";
    case 3:
      return english ? "[0B6267A0]_ThermoVisor" : "[6A403A19]_ThermoVisor";
    }
  }
  return nullptr;
}

static inline bool are_menus_switched() {
  const CGameOptionsMP1& options = gpGameState->GetGameOptions();
  return options.GetIsSwitchVisorBeamControls(options.GetCurrentControllerScheme());
}

static inline CHudVisorBeamMenuMP1::EVisorBeamMenu get_shown_type(CHudVisorBeamMenuMP1::EVisorBeamMenu type,
                                                                  bool switched) {
  return switched ? CHudVisorBeamMenuMP1::EVisorBeamMenu(1 - type) : type;
}

CHudVisorBeamMenuMP1::CHudVisorBeamMenuMP1(CGuiFrame& frame, EVisorBeamMenu type,
                                           const rstl::reserved_vector< bool, 4 >& enables)
: mBaseHud(frame)
, mShownType(get_shown_type(type, are_menus_switched()))
, mType(type)
, mSelectedItem(0)
, mPendingSelection(0)
, mInterp(1.0f)
, mDecorAlpha(1.0f)
, mVisibleDebug(true)
, mVisibleGame(true)
, mDirty(true)
, mShowsDecor(mShownType == kVBM_Visor)
, mClassicControls(gpGameState->GetGameOptions().GetCurrentControllerScheme() == CGameOptionsMP1::kCS_Classic)
, mBaseWidgetMenu(nullptr)
, mBaseWidgetMenuIcons(nullptr)
, mBaseWidgetMenuTitle(nullptr)
, mTextPaneMenu(nullptr)
, mModelGhost(nullptr)
, mBaseWidgetMenuDecor(nullptr)
, mModelDecor2(nullptr)
, mMenuItems(4, SMenuItem())
, mAnimPhase(kAP_Steady)
, xcc_(kEpsilon)
, xd0_(kEpsilon)
, mTextFader(0.0f)
, mAnimDur(gpTweakGui->GetBeamVisorMenuAnimTime())
, mDecorFader(mShowsDecor ? gpTweakGui->GetVisorBeamMenuDecorFadeTime() : 0.0f)
, mDecorFadeTime(gpTweakGui->GetVisorBeamMenuDecorFadeTime()) {
  mTextPaneMenu = static_cast< CGuiTextPane* >(frame.FindWidget(skMenuTitleWidgetNames[mShownType]));
  mBaseWidgetMenuTitle = frame.FindWidget(skBaseTitleWidgetNames[mShownType]);
  mBaseWidgetMenu = frame.FindWidget(skBaseWidgetNames[mShownType]);
  mBaseWidgetMenuIcons = frame.FindWidget(skIconsWidgetNames[mShownType]);
  const char* const baseName = skWidgetBaseNames[mType];
  mModelGhost = static_cast< CGuiModel* >(frame.FindWidget(CBasics::Stringize("%s%s", baseName, "ghost")));
  mBaseWidgetMenuDecor = frame.FindWidget(skDecorWidgetNames[mShownType]);
  mModelDecor2 = frame.FindWidget(skDecor2WidgetNames[mShownType]);
  for (int i = 0; i < 4; ++i) {
    SMenuItem& item = mMenuItems[i];
    const char index = skWidgetIndices[mType][i];
    item.mModelLoz =
        static_cast< CGuiModel* >(frame.FindWidget(CBasics::Stringize("%s%s%c", baseName, "loz", index)));
    item.mModelIcon =
        static_cast< CGuiModel* >(frame.FindWidget(CBasics::Stringize("%s%s%c", baseName, "icon", index)));
    item.mOpacity = enables[i] ? 1.0f : 0.0f;
  }
  if (mType == kVBM_Visor) {
    mTextPaneMenu->TextSupport().SetFontColor(gpTweakGuiColors->GetVisorMenuTextFont());
    mTextPaneMenu->TextSupport().SetOutlineColor(gpTweakGuiColors->GetVisorMenuTextOutline());
  } else {
    mTextPaneMenu->TextSupport().SetFontColor(gpTweakGuiColors->GetBeamMenuTextFont());
    mTextPaneMenu->TextSupport().SetOutlineColor(gpTweakGuiColors->GetBeamMenuTextOutline());
  }
  mBaseWidgetMenuTitle->SetColor(CColor4f(1.0f, 1.0f, 1.0f, 0.0f));
  mTextPaneMenu->TextSupport().SetTextByStringId(get_string_id(mType, mSelectedItem), false,
                                                 CGuiTextSupport::EForceRefresh(0));
  mTextPaneMenu->SetIsAlwaysDepthRead(false);
  CalculateBaseWidgetXForm();
  for (int i = 0; i < 4; ++i) {
    CGuiModel& loz = *mMenuItems[i].mModelLoz;
    loz.SetColor(gpTweakGuiColors->GetVisorBeamMenuLozColor());
    UpdateMenuWidgetTransform(i, loz, 1.0f, are_menus_switched());
  }
  Update(0.0f, true);
}

void CHudVisorBeamMenuMP1::CalculateBaseWidgetXForm() {
  const CGuiWidget& ghost = *mBaseHud.FindWidget(CBasics::Stringize("%s%s", skWidgetBaseNames[mShownType], "ghost"));
  mBaseXf = ghost.GetParent()->GetWorldTransform() * ghost.GetIdleXform();
}

void CHudVisorBeamMenuMP1::UpdateMenuWidgetTransform(int idx, CGuiWidget& widget, float t, bool switched) {
  const float activeScale = gpTweakGui->GetVisorBeamMenuItemActiveScale();
  const float inactiveScale = gpTweakGui->GetVisorBeamMenuItemInactiveScale();
  const float distance = gpTweakGui->GetVisorBeamMenuItemTranslate();
  const int position = mType == kVBM_Visor ? skVisorPositions[mClassicControls][idx] : skBeamPositions[mClassicControls][idx];
  const CTransform4f rotation =
      switched ? CTransform4f::RotateY(CRelAngle::FromRadians(3.1415927f)) : CTransform4f::skIdentity;
  const float amount = __builtin_fabsf(t);
  const float translate = amount * distance;
  const float scale = amount * inactiveScale + (1.0f - amount) * activeScale;
  switch (position) {
  case 0:
    widget.SetO2WTransform(mBaseXf * CTransform4f::Translate(CVector3f(0.0f, translate, -0.0f)) * rotation *
                           CTransform4f::Scale(scale));
    break;
  case 1:
    widget.SetO2WTransform(mBaseXf * CTransform4f::Translate(CVector3f(translate, 0.0f, -0.0f)) * rotation *
                           CTransform4f::Scale(scale));
    break;
  case 2:
    widget.SetO2WTransform(mBaseXf * CTransform4f::Translate(CVector3f(0.0f, -translate, -0.0f)) * rotation *
                           CTransform4f::Scale(scale));
    break;
  case 3:
    widget.SetO2WTransform(mBaseXf * CTransform4f::Translate(CVector3f(-translate, 0.0f, -0.0f)) * rotation *
                           CTransform4f::Scale(scale));
    break;
  }
}

void CHudVisorBeamMenuMP1::Update(float dt, bool init) {
  const CGameOptionsMP1::EControlScheme scheme = gpGameState->GetGameOptions().GetCurrentControllerScheme();
  const bool switched = are_menus_switched();
  const bool classic = scheme == CGameOptionsMP1::kCS_Classic;
  if (switched != (mType != mShownType) || classic != mClassicControls) {
    mClassicControls = classic;
    mShownType = get_shown_type(mType, switched);
    mBaseWidgetMenu = mBaseHud.FindWidget(skBaseWidgetNames[mShownType]);
    mBaseWidgetMenuIcons = mBaseHud.FindWidget(skIconsWidgetNames[mShownType]);
    mTextPaneMenu->TextSupport().SetText(rstl::u16string_l(u""), nullptr, false, CGuiTextSupport::EForceRefresh(0));
    mTextPaneMenu = static_cast< CGuiTextPane* >(mBaseHud.FindWidget(skMenuTitleWidgetNames[mShownType]));
    mBaseWidgetMenuTitle = mBaseHud.FindWidget(skBaseTitleWidgetNames[mShownType]);
    mBaseWidgetMenuDecor = mBaseHud.FindWidget(skDecorWidgetNames[mShownType]);
    mModelDecor2 = mBaseHud.FindWidget(skDecor2WidgetNames[mShownType]);
    CalculateBaseWidgetXForm();
    for (int i = 0; i < 4; ++i) {
      UpdateMenuWidgetTransform(i, *mMenuItems[i].mModelIcon, mMenuItems[i].mPositioner, switched);
      UpdateMenuWidgetTransform(i, *mMenuItems[i].mModelLoz, 1.0f, switched);
    }
    UpdateMenuWidgetTransform(mSelectedItem, *mModelGhost, mMenuItems[mSelectedItem].mPositioner, switched);
  }

  const CColor4f& activeColor = gpTweakGuiColors->GetVisorBeamMenuItemActive();
  const CColor4f inactiveColor = gpTweakGuiColors->GetVisorBeamMenuItemInactive();
  const CColor4f lozColor = gpTweakGuiColors->GetVisorBeamMenuLozColor();
  rstl::reserved_vector< CColor4f, 4 > colors;
  for (int i = 0; i < 4; ++i) {
    SMenuItem& item = mMenuItems[i];
    if (item.mOpacity > 0.0f) {
      item.mOpacity = CMath::NeonMin(item.mOpacity + dt, 1.0f);
    }
    colors.push_back(CColor4f::Lerp(activeColor, CColor4f(0.0f, 0.0f, 0.0f, 0.0f), item.mOpacity));
  }

  switch (mAnimPhase) {
  case kAP_None:
    break;
  case kAP_Steady: {
    for (int i = 0; i < 4; ++i) {
      SMenuItem& item = mMenuItems[i];
      const CColor4f& iconBase = i == mSelectedItem ? activeColor : inactiveColor;
      const CColor4f& lozBase = i == mSelectedItem ? lozColor : inactiveColor;
      const CColor4f icon =
          item.mOpacity == 0.0f ? CColor4f(0.0f, 0.0f, 0.0f, 0.0f) : CColor4f::Add(iconBase, colors[i]);
      const CColor4f loz = item.mOpacity == 0.0f ? lozColor : CColor4f::Add(lozBase, colors[i]);
      item.mModelIcon->SetColor(get_icon_color(mType, i, icon));
      item.mModelLoz->SetColor(loz);
      item.mPositioner = i == mSelectedItem ? 0.0f : 1.0f;
    }
    mModelGhost->SetColor(activeColor);
    break;
  }
  case kAP_SelectFlash: {
    mBaseWidgetMenuTitle->SetColor(CColor4f(1.0f, 1.0f, 1.0f, 0.0f));
    const CColor4f& flashBase = fmodf(mInterp, 0.1f) > 0.05f ? activeColor : inactiveColor;
    const CColor4f flash = CColor4f::Add(flashBase, colors[mPendingSelection]);
    mMenuItems[mPendingSelection].mModelIcon->SetColor(get_icon_color(mType, mPendingSelection, flash));
    mMenuItems[mPendingSelection].mModelLoz->SetColor(flash);
    const CColor4f selected =
        CColor4f::Add(CColor4f::Lerp(inactiveColor, activeColor, mInterp), colors[mSelectedItem]);
    mMenuItems[mSelectedItem].mModelIcon->SetColor(get_icon_color(mType, mSelectedItem, selected));
    mMenuItems[mSelectedItem].mModelLoz->SetColor(lozColor);
    for (int i = 0; i < 4; ++i) {
      mMenuItems[i].mPositioner = i == mSelectedItem ? 1.0f - mInterp : 1.0f;
    }
    mModelGhost->SetColor(CColor4f::Lerp(activeColor, inactiveColor, mMenuItems[mSelectedItem].mPositioner));
    break;
  }
  case kAP_Animate:
    for (int i = 0; i < 4; ++i) {
      SMenuItem& item = mMenuItems[i];
      const CColor4f& iconBase = i == mSelectedItem ? activeColor : inactiveColor;
      const CColor4f icon =
          item.mOpacity == 0.0f ? CColor4f(0.0f, 0.0f, 0.0f, 0.0f) : CColor4f::Add(iconBase, colors[i]);
      item.mModelIcon->SetColor(get_icon_color(mType, i, icon));
      const CColor4f loz = item.mOpacity == 0.0f || i == mSelectedItem ? lozColor : inactiveColor;
      item.mModelLoz->SetColor(loz);
      item.mPositioner = i == mSelectedItem ? 1.0f - mInterp : 1.0f;
    }
    mModelGhost->SetColor(CColor4f::Lerp(activeColor, inactiveColor, mMenuItems[mSelectedItem].mPositioner));
    break;
  }

  if (mTextFader > 0.0f) {
    mTextFader = rstl::max_val(mTextFader - dt, 0.0f);
    mBaseWidgetMenuTitle->SetColor(CColor4f(1.0f, 1.0f, 1.0f, mTextFader * mDecorAlpha / mAnimDur));
  }
  mDecorFader = CMath::Clamp(0.0f, mDecorFader + (mShowsDecor ? dt : -dt), mDecorFadeTime);
  mBaseWidgetMenuDecor->SetColor(CColor4f(1.0f, 1.0f, 1.0f, mDecorAlpha * (mDecorFader / mDecorFadeTime)));

  if (mDirty || init) {
    mDirty = false;
    for (int i = 0; i < 4; ++i) {
      UpdateMenuWidgetTransform(i, *mMenuItems[i].mModelIcon, mMenuItems[i].mPositioner, switched);
    }
    UpdateMenuWidgetTransform(mSelectedItem, *mModelGhost, mMenuItems[mSelectedItem].mPositioner, switched);
  }
  if (!GetIsVisible()) {
    return;
  }
  mBaseWidgetMenuTitle->SetVisibility(mBaseWidgetMenuTitle->GetModifiedColor().GetAlpha() > 0.0f,
                                      NGuiUtils::kTM_Children);
  for (int i = 0; i < 4; ++i) {
    CGuiModel& icon = *mMenuItems[i].mModelIcon;
    icon.SetIsVisible(icon.GetModifiedColor().GetAlpha() > 0.0f);
  }
}

CHudVisorBeamMenuMP1::~CHudVisorBeamMenuMP1() {}

void CHudVisorBeamMenuMP1::ReinitializeStrings() {
  mTextPaneMenu->TextSupport().SetTextByStringId(get_string_id(mType, mSelectedItem), false,
                                                 CGuiTextSupport::EForceRefresh(0));
  mTextPaneMenu->TextSupport().SetTypeWriteEffectOptions(true, 0.1f, 16.0f);
}

void CHudVisorBeamMenuMP1::SetSelection(int selection, int pending, float interp) {
  if (mSelectedItem == selection && mPendingSelection == pending && mInterp == interp) {
    return;
  }
  if (pending != selection) {
    if (mAnimPhase != kAP_SelectFlash) {
      NMP1AudioUtils::CSfxManager::SfxStart(*skSelectionSounds[mType], 0x7f, 0x40, true, 0x7f, false, 0);
    }
    mAnimPhase = kAP_SelectFlash;
  } else if (interp < 1.0f) {
    mAnimPhase = kAP_Animate;
    mTextPaneMenu->TextSupport().SetTextByStringId(get_string_id(mType, mSelectedItem), false,
                                                   CGuiTextSupport::EForceRefresh(0));
    mTextPaneMenu->TextSupport().SetTypeWriteEffectOptions(true, 0.1f, 16.0f);
  } else {
    if (mAnimPhase != kAP_Steady) {
      mTextFader = mAnimDur;
    }
    mAnimPhase = kAP_Steady;
  }
  mDirty = true;
  mSelectedItem = selection;
  mPendingSelection = pending;
  mInterp = interp;
}

void CHudVisorBeamMenuMP1::SetPlayerHas(const rstl::reserved_vector< bool, 4 >& enables) {
  for (int i = 0; i < 4; ++i) {
    if (mMenuItems[i].mOpacity == 0.0f && enables[i]) {
      mMenuItems[i].mOpacity = kEpsilon;
    }
  }
}

void CHudVisorBeamMenuMP1::SetAlpha(float alpha, float decorAlpha) {
  const float hudAlpha = gpGameState->GetGameOptions().GetHudAlphaF();
  mBaseWidgetMenuIcons->SetColor(CColor4f(1.0f, 1.0f, 1.0f, hudAlpha * alpha));
  mDecorAlpha = hudAlpha * decorAlpha;
  mModelDecor2->SetColor(CColor4f(1.0f, 1.0f, 1.0f, mDecorAlpha));
}

void CHudVisorBeamMenuMP1::SetIsVisibleDebug(bool visible) {
  mVisibleDebug = visible;
  const bool isVisible = GetIsVisible();
  mBaseWidgetMenu->SetVisibility(isVisible, NGuiUtils::kTM_Children);
  if (isVisible) {
    Update(0.0f, true);
  }
}

void CHudVisorBeamMenuMP1::SetIsVisibleGame(bool visible) {
  mVisibleGame = visible;
  const bool isVisible = GetIsVisible();
  mBaseWidgetMenu->SetVisibility(isVisible, NGuiUtils::kTM_Children);
  if (isVisible) {
    Update(0.0f, true);
  }
}
