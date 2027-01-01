#include "MetroidPrime/CMessageScreenMP1.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"

extern "C" int rand();

CMessageScreenMP1::CMessageScreenMP1(uint message, float time, bool largeText)
: mMessage(message)
, mFrame(gpResourceStore->GetObj("FRME_MsgScreen"))
, mLoadedFrame(nullptr)
, mTextPaneMessage(nullptr)
, mBaseWidgetTop(nullptr)
, mBaseWidgetCenter(nullptr)
, mBaseWidgetBottom(nullptr)
, mTextPaneButton(nullptr)
, mModelTop(nullptr)
, mModelCenter(nullptr)
, mModelBottom(nullptr)
, mModelBg(nullptr)
, mModelVideoBand(nullptr)
, mTopPos(0.f, 0.f, 0.f)
, mBottomPos(0.f, 0.f, 0.f)
, mVideoBandPos(0.f, 0.f, 0.f)
, mVideoBandOffset(10.f)
, mPage(0)
, mBlurAmount(0.f)
, mCenterAlpha(0.f)
, mDelayTime(time)
, mExit(false)
, mLargeText(largeText) {
  mFrame.Lock();
}

CMessageScreenMP1::~CMessageScreenMP1() {
  if (mLoadedFrame != nullptr) {
    mLoadedFrame->ReleaseSceneNodeProxies();
  }
}

bool CMessageScreenMP1::Update(const CStateManager& mgr, float dt, float blurAmount) {
  mBlurAmount = blurAmount;
  if (mLoadedFrame == nullptr && mFrame.TryToCache()) {
    mLoadedFrame = mFrame.GetLast();
    mTextPaneMessage = static_cast< CGuiTextPane* >(mLoadedFrame->FindWidget(
        mLargeText ? "textpane_message_largetext" : "textpane_message"));
    mBaseWidgetTop = mLoadedFrame->FindWidget("basewidget_top");
    mBaseWidgetCenter = mLoadedFrame->FindWidget("basewidget_center");
    mBaseWidgetBottom = mLoadedFrame->FindWidget("basewidget_bottom");
    mTextPaneButton = static_cast< CGuiTextPane* >(mLoadedFrame->FindWidget("textpane_button"));
    mModelTop = mLoadedFrame->FindWidget("model_top");
    mModelBottom = mLoadedFrame->FindWidget("model_bottom");
    mModelCenter = mLoadedFrame->FindWidget("model_center");
    mModelBg = mLoadedFrame->FindWidget("model_bg");
    mModelVideoBand = mLoadedFrame->FindWidget("model_videoband");
    mTopPos = mBaseWidgetTop->GetLocalPosition();
    mBottomPos = mBaseWidgetBottom->GetLocalPosition();
    mVideoBandPos = mModelVideoBand->GetLocalPosition();
    if (CGuiWidget* const widget = mLoadedFrame->FindWidget("basewidget_top")) {
      widget->SetColor(gpTweakGuiColors->GetHudFrameColor());
    }
    if (CGuiWidget* const widget = mLoadedFrame->FindWidget("basewidget_centerdeco")) {
      widget->SetColor(gpTweakGuiColors->GetHudFrameColor());
    }
    if (CGuiWidget* const widget = mLoadedFrame->FindWidget("model_bottom")) {
      widget->SetColor(gpTweakGuiColors->GetHudFrameColor());
    }
    mModelVideoBand->SetIsDepthBackwards(true);
    mModelTop->SetIsAlwaysDepthWrite(true);
    mModelBottom->SetIsAlwaysDepthWrite(true);
    mModelCenter->SetIsAlwaysDepthWrite(true);
    mModelBg->SetIsAlwaysDepthWrite(true);
    mTextPaneMessage->SetDrawFlags(CGuiWidget::kGMDF_Alpha);
    if (mMessage.GetNumStrings() > 0) {
      CGuiTextSupport& text = mTextPaneMessage->TextSupport();
      text.SetTypeWriteEffectOptions(false, 0.1f, 30.f);
      text.SetText(mMessage.GetString(0), nullptr, false, CGuiTextSupport::kFR_No);
      text.SetFontColor(gpTweakGuiColors->GetHudMessageFill());
    }
    mTextPaneButton->TextSupport().SetText(CStringTableMPT::GetString("MenuSelect"), nullptr,
                                           false, CGuiTextSupport::kFR_No);
  }

  if (mLoadedFrame != nullptr) {
    mLoadedFrame->Touch(*gpResourceStore, *gpResourceFactory, CObjectId::Invalid(),
                        mgr.SceneManager()->GetMasterScene(),
                        NControlMapper::GetCommandImageVector(mgr.GetFinalInput()));
    if (mDelayTime > 0.f) {
      mDelayTime -= dt;
    }

    const float open = CMath::NeonMax((mBlurAmount - 0.5f) / 0.5f, 0.f);
    mCenterAlpha =
        CMath::Clamp(0.f, mCenterAlpha + (open < 1.f ? -dt : dt) * 3.f, 1.f);
    mBaseWidgetCenter->SetColor(CColor4f(1.f, 1.f, 1.f, mCenterAlpha));
    mBaseWidgetTop->SetO2PTransform(
        CTransform4f::Translate(CVector3f(0.f, (1.f - open) * 12.f, -0.f)));
    mBaseWidgetBottom->SetO2PTransform(
        CTransform4f::Translate(CVector3f(0.f, (1.f - open) * -12.f, -0.f)));

    const float alpha = CMath::NeonMax((mBlurAmount - 0.7f) / 0.3f, 0.f);
    const CColor4f& frameColor = gpTweakGuiColors->GetHudFrameColor();
    mBaseWidgetTop->SetColor(CColor4f(frameColor.GetRed(), frameColor.GetGreen(),
                                      frameColor.GetBlue(), alpha * frameColor.GetAlpha()));
    mBaseWidgetBottom->SetColor(CColor4f(1.f, 1.f, 1.f, alpha));

    float pulse = 0.f;
    if (mDelayTime <= 0.f) {
      pulse = CMath::Clamp(
          0.f,
          (CMath::FastSinR(NRenderUtilMPT::GetSecondsMod900() * 5.f - CMath::skPi / 2.f) + 1.f) *
              0.5f,
          1.f);
    }
    mTextPaneButton->SetColor(CColor4f(1.f, 1.f, 1.f, pulse));

    const float offset = dt * 12.f + mVideoBandOffset;
    mVideoBandOffset = offset > 10.f ? offset - 20.f : offset;
    CRandom16 random(rand());
    mModelVideoBand->SetColor(CColor4f(1.f, 1.f, 1.f, random.RangeF(0.f, 1.f) * 0.04f + 0.08f));
    mModelVideoBand->SetO2PTransform(CTransform4f::Translate(
        CVector3f(mVideoBandPos.GetX() + 0.f, mVideoBandOffset + mVideoBandPos.GetY(),
                  mVideoBandPos.GetZ())));
    mLoadedFrame->Update(dt);
  }
  return !mExit;
}

void CMessageScreenMP1::ProcessControllerInput(const CStateManager& mgr) {
  if (mLoadedFrame == nullptr || !(mDelayTime <= 0.f) ||
      !mgr.GetCommandFrame().GetDigitalPressedInput(
          NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_NextScanPage),
          mgr.GetFinalInput(), CCommandFrame::kFM_Filtered)) {
    return;
  }
  CGuiTextSupport& text = mTextPaneMessage->TextSupport();
  if (text.GetCurTime() < text.GetTotalAnimationTime()) {
    text.SetCurTime(text.GetTotalAnimationTime());
  } else if (++mPage < mMessage.GetNumStrings()) {
    if (mLargeText) { // only the first page has large letters
      mTextPaneMessage->SetIsVisible(false);
      mTextPaneMessage = static_cast< CGuiTextPane* >(mLoadedFrame->FindWidget("textpane_message"));
      mLargeText = false;
    }
    CGuiTextSupport& next = mTextPaneMessage->TextSupport();
    next.SetTypeWriteEffectOptions(false, 0.1f, 30.f);
    next.SetText(mMessage.GetString(mPage), nullptr, false, CGuiTextSupport::kFR_No);
    next.SetFontColor(gpTweakGuiColors->GetHudMessageFill());
    NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_override_02_oneshot, 127, 64,
                                          true, 127, false, 0);
    mDelayTime = 0.8f;
  } else {
    mExit = true;
  }
}

void CMessageScreenMP1::Draw(CGuiRenderCommandState& state) const {
  if (mLoadedFrame != nullptr) {
    mLoadedFrame->Draw(state, 0.f, 0.0006103497f,
                       CGuiWidgetDrawParms(mBlurAmount, CVector3f::skZeroVector, false));
  }
}

void CMessageScreenMP1::SetColorAssistModeForTextPanes(EColorAssistMode mode) {
  if (mLoadedFrame != nullptr) {
    mLoadedFrame->SetColorAssistModeForTextPanes(mode);
  }
}
