#include "MetroidPrime/HUD/CScanDisplayMP1.hpp"

#include "GuiSys/CAuiImagePane.hpp"
#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CGameGraphics.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "rstl/algorithm.hpp"

extern "C" int rand();

static const char* const skCategoryNames[] = {
    "",
    "[0552A456]_SpacePirate",
    "[0552A456]_ChozoLore",
    "[0552A456]_Creatures",
    "[0552A456]_Gameplay",
    "[0552A456]_Artifacts",
};

static const float kEpsilon = 1.1920929e-07f;

static inline CColor4f with_alpha(const CColor4f& color, float alpha) {
  return CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), alpha);
}

static inline void play_sound(const CObjectId& id) {
  NMP1AudioUtils::CSfxManager::SfxStart(id, 0x7f, 0x40, true, 0x7f, false, 0);
}

static inline void set_scan_message_type_effect(CGuiTextPane* pane, bool type) {
  if (type) {
    pane->TextSupport().SetTypeWriteEffectOptions(true, 0.1f, 60.0f);
  } else {
    pane->TextSupport().SetTypeWriteEffectOptions(false, 0.0f, 0.0f);
  }
}

static inline int find_bucket_that_uses_panel(const CScannableObjectInfoMP1& info, int panel) {
  for (int i = 0; i < 4; ++i) {
    if (info.GetBucket(i).GetImagePosition() == panel) {
      return i;
    }
  }
  return -1;
}

CScanDisplayMP1::CDataDot::CDataDot()
: mState(kDS_Hidden)
, mStartPos(CVector2f::skZeroVector)
, mCurPos(CVector2f::skZeroVector)
, mDestPos(CVector2f::skZeroVector)
, mTransitionDuration(0.0f)
, mRemainingTime(0.0f)
, mAlpha(0.0f)
, mDesiredAlpha(0.0f) {}

void CScanDisplayMP1::CDataDot::Draw(CGameRenderCommandState& state,
                                     CStreamedGeometrySceneNodeMPTProxy& proxy,
                                     const CToken& texture, const SBlendModeState& blend,
                                     const SDepthModeState& depth, const CColor4f& color,
                                     float radius) const {
  if (mAlpha == 0.0f || mState == kDS_Hidden) {
    return;
  }
  const float width = float(gpGameGraphics->GetContextWidth());
  const float height = float(gpGameGraphics->GetContextHeight());
  const float radiusX = width / 640.0f * radius / width;
  const float radiusY = height / 480.0f * radius / height;
  const CColor4f dotColor = with_alpha(color, mAlpha * color.GetAlpha());
  proxy.BeginDrawRequest(kPrim_TriangleStrip, 4, kCM_None, blend, depth, CTransform4f::skIdentity,
                         texture);
  proxy.SetTextureModColor(color);
  proxy.SetViewProjectionType(SStreamedGeometryDrawRequest::kVPT_Normalized);
  const float left = mCurPos.GetX() - radiusX;
  const float top = radiusY + mCurPos.GetY();
  const float bottom = mCurPos.GetY() - radiusY;
  const float right = radiusX + mCurPos.GetX();
  proxy.AddVertex(CVector3f(left, top, 0.0f), CVector2f(0.0f, 1.0f), dotColor);
  proxy.AddVertex(CVector3f(left, bottom, 0.0f), CVector2f(0.0f, 0.0f), dotColor);
  proxy.AddVertex(CVector3f(right, top, 0.0f), CVector2f(1.0f, 1.0f), dotColor);
  proxy.AddVertex(CVector3f(right, bottom, 0.0f), CVector2f(1.0f, 0.0f), dotColor);
  proxy.EndDrawRequest(state, 0, CStreamedGeometrySceneNodeMPTProxy::kUFBTO_No,
                       CStreamedGeometrySceneNodeMPTProxy::kUDTM_No);
}

void CScanDisplayMP1::CDataDot::StartTransitionTo(const CVector2f& target, float duration) {
  mRemainingTime = duration;
  mTransitionDuration = duration;
  mStartPos = mCurPos;
  mDestPos = target;
}

void CScanDisplayMP1::CDataDot::Update(float dt) {
  if (mRemainingTime > 0.0f) {
    mRemainingTime = CMath::NeonMax(mRemainingTime - dt, 0.0f);
    const float t = GetTransitionFactor();
    mCurPos = CVector2f(mStartPos.GetX() * t + mDestPos.GetX() * (1.0f - t),
                        (1.0f - t) * mDestPos.GetY() + t * mStartPos.GetY());
  }
  if (mAlpha < mDesiredAlpha) {
    mAlpha = rstl::min_val(2.0f * dt + mAlpha, mDesiredAlpha);
  } else if (mAlpha > mDesiredAlpha) {
    mAlpha = rstl::max_val(mAlpha - 2.0f * dt, mDesiredAlpha);
  }
}

void CScanDisplayMP1::CDataDot::SetDestPosition(const CVector2f& dest) {
  if (mRemainingTime > 0.0f) {
    mDestPos = dest;
  } else {
    mCurPos = dest;
  }
}

CScanDisplayMP1::CScanDisplayMP1(const CStateManager& mgr, CGuiFrame& frame)
: mState(kSS_Inactive)
, mObject(kInvalidUniqueId)
, mFrame(frame)
, mTextGroup(nullptr)
, mMessage(nullptr)
, mScrollMessage(nullptr)
, mXMark(nullptr)
, mButton(nullptr)
, mDash(nullptr)
, mDataDots(4, CDataDot())
, mPaneStates(4, SBucketPane())
, mXAlpha(0.0f)
, mBodyAlpha(0.0f)
, mPageCounter(0)
, mButtonPulse(1.0f)
, mScanComplete(false) {
  if (gpResourceStore != nullptr) {
    mDataDotTexture.emplace(gpResourceStore->GetObj(NTextureFormat::build_texture_tag(
        gpTweakGui->GetScanDataDotTexture(), CObjectId::Invalid())));
    mDataDotTexture->Lock();
  }
  mProxy.reset(CStreamedGeometrySceneNodeMPTProxy::Build(
      mgr.SceneManager()->GetMasterScene(), "CScanDisplayMP1_StreamedGeoProxy",
      CTransform4f::skIdentity, true, CStreamedGeometrySceneNodeMPTProxy::kST_ThermalFlare));
}

CScanDisplayMP1::~CScanDisplayMP1() {}

void CScanDisplayMP1::StartScan(TUniqueId id, const CScannableObjectInfoMP1& info,
                                CGuiTextPane* message, CGuiTextPane* scrollMessage,
                                CGuiWidget* textGroup, CGuiWidget* xMark, CGuiWidget* button,
                                CGuiWidget* dash, float scanTime) {
  mScanComplete = scanTime >= info.GetTotalDownloadTime();
  mObject = id;
  mScannableInfo = info;
  mState = kSS_Downloading;
  mPageCounter = 0;
  mXAlpha = 0.0f;
  mMessage = message;
  mScrollMessage = scrollMessage;
  mTextGroup = textGroup;
  mXMark = xMark;
  mButton = button;
  mDash = dash;

  mTextGroup->SetVisibility(true, NGuiUtils::kTM_Children);
  mTextGroup->SetColor(CColor4f(1.0f, 1.0f, 1.0f, 0.0f));

  for (int i = 0; i < 20; ++i) {
    const rstl::string name(CScannableObjectInfoMP1::GetPanelWidgetName(
        static_cast< CScannableObjectInfoMP1::EPanelType >(i)));
    CAuiImagePane* pane = static_cast< CAuiImagePane* >(mFrame.FindWidget(name.data()));
    pane->SetVisibility(false, NGuiUtils::kTM_Children);
    pane->SetColor(with_alpha(gpTweakGuiColors->GetScanDisplayImagePaneColor(), 0.0f));
    pane->SetTextureID0(gkInvalidAssetId);
    pane->SetAnimationParms(CVector2f::skZeroVector, 0.0f, 0.0f);
    const int bucket = find_bucket_that_uses_panel(*mScannableInfo, i);
    if (bucket >= 0) {
      mPaneStates[bucket].mImagePane = pane;
    }
  }

  for (int i = 0; i < mPaneStates.size(); ++i) {
    SBucketPane& state = mPaneStates[i];
    if (CAuiImagePane* pane = state.mImagePane) {
      const CScannableObjectInfoMP1::SBucket& bucket = mScannableInfo->GetBucket(i);
      pane->SetVisibility(true, NGuiUtils::kTM_Children);
      if (bucket.mInterval > 0.0f) {
        pane->SetAnimationParms(CVector2f(float(bucket.mSize.GetX()), float(bucket.mSize.GetY())),
                                bucket.mInterval, bucket.mFadeDuration);
      }
      pane->SetTextureID0(bucket.GetTextureId());
      pane->SetFlashFactor(0.0f);
      state.mAlpha = scanTime >= GetDownloadStartTime(i) ? 0.0f : -1.0f;
    }
  }

  const uint stringId = mScannableInfo->GetStringTableId();
  if (stringId != 0) {
    mScanString.assign(CStringTableMPT(stringId));
  }

  for (int i = 0; i < 4; ++i) {
    CDataDot& dot = mDataDots[i];
    if (mScannableInfo->GetBucket(i).GetImagePosition() != CScannableObjectInfoMP1::kPT_Invalid) {
      if (GetDownloadStartTime(i) - gpTweakGui->GetScanAppearanceDuration() < scanTime) {
        dot.SetAlpha(0.0f);
        dot.SetDotState(CDataDot::kDS_Done);
      } else {
        dot.SetDesiredAlpha(1.0f);
        dot.SetDotState(CDataDot::kDS_Seek);
        dot.StartTransitionTo(CVector2f::skZeroVector, kEpsilon);
        dot.Update(kEpsilon);
      }
    } else {
      dot.SetDotState(CDataDot::kDS_Hidden);
    }
  }
}

float CScanDisplayMP1::GetDownloadStartTime(int bucket) const {
  if (!mScannableInfo.valid()) {
    return 0.0f;
  }
  const float appearance = mScannableInfo->GetBucket(bucket).GetAppearanceRange();
  float start = 0.0f;
  for (int i = 0; i < 4; ++i) {
    const float other = mScannableInfo->GetBucket(i).GetAppearanceRange();
    if (other < appearance) {
      start = rstl::max_val(start, other);
    }
  }
  return start + gpTweakGui->GetScanAppearanceDuration();
}

void CScanDisplayMP1::StopScan() {
  switch (mState) {
  case kSS_Downloading:
  case kSS_DownloadComplete:
  case kSS_ViewingScan:
    mState = kSS_Done;
    for (int i = 0; i < 4; ++i) {
      mDataDots[i].SetDesiredAlpha(0.0f);
    }
    break;
  default:
    break;
  }
}

void CScanDisplayMP1::Update(float dt, float scanningTime) {
  if (mState == kSS_Inactive) {
    return;
  }

  bool active = true;
  if (mState == kSS_Done) {
    mBodyAlpha = CMath::NeonMax(mBodyAlpha - 2.0f * dt, 0.0f);
    active = mBodyAlpha > 0.0f;
  } else {
    mBodyAlpha = CMath::NeonMin(2.0f * dt + mBodyAlpha, 1.0f);
    if (mState == kSS_DownloadComplete) {
      if (mScrollMessage->TextSupport().GetIsTextSupportFinishedLoading()) {
        mXAlpha = CMath::NeonMax(mXAlpha - dt, 0.0f);
      }
      if (mXAlpha < 0.5f) {
        mButtonPulse += 2.0f * dt;
        if (mButtonPulse > 1.0f) {
          mButtonPulse -= 2.0f;
        }
      }
    } else if (mState == kSS_ViewingScan) {
      mButtonPulse += 2.0f * dt;
      if (mButtonPulse > 1.0f) {
        mButtonPulse -= 2.0f;
      }
      if (mXAlpha == 1.0f) {
        mMessage->TextSupport().SetText(mScanString->GetString(0), nullptr, false,
                                        CGuiTextSupport::kFR_No);
        set_scan_message_type_effect(mMessage, !mScanComplete);
      }
    } else if (mState == kSS_Downloading && scanningTime >= mScannableInfo->GetTotalDownloadTime() &&
               mScanString.valid()) {
      if (mScanComplete || mScannableInfo->GetCategory() == 0) {
        mState = kSS_ViewingScan;
        mXAlpha = 1.0f;
        mButtonPulse = 1.0f;
        play_sound(NMP1AudioSounds::SFXui_x_scandone_00_oneshot);
      } else {
        mState = kSS_DownloadComplete;
        mXAlpha = 1.0f;
        mButtonPulse = 1.0f;
        const char* category = skCategoryNames[mScannableInfo->GetCategory()];
        rstl::u16string message;
        rstl::reserved_vector< CMessageTableManager::STextParam, 5 > params;
        CMessageTableManager::STextParam param;
        param.mText = CStringTableMPT::GetString(category);
        params.push_back(param);
        CStringTableMPT::GetString("DownloadedLogBookMsg", params, message);
        mMessage->TextSupport().SetText(message, category, false, CGuiTextSupport::kFR_No);
        set_scan_message_type_effect(mMessage, true);
        play_sound(NMP1AudioSounds::SFXui_x_newlog_00_oneshot);
      }
      if (mScanString->GetNumStrings() > 2) {
        mScrollMessage->TextSupport().SetText(mScanString->GetString(2), nullptr, true,
                                              CGuiTextSupport::kFR_No);
        set_scan_message_type_effect(mScrollMessage, !mScanComplete);
      }
      mScrollMessage->SetIsVisible(false);
    }
  }

  for (int i = 0; i < 4; ++i) {
    SBucketPane& state = mPaneStates[i];
    CAuiImagePane* pane = state.mImagePane;
    if (pane != nullptr && mState != kSS_Done) {
      const float download =
          mState == kSS_Downloading ? GetDownloadFraction(i, scanningTime) : 1.0f;
      if (state.mAlpha > 0.0f) {
        const float fadeIn = gpTweakGui->GetScanPaneFadeInTime();
        const float fadeOut = gpTweakGui->GetScanPaneFadeOutTime();
        const float flashFactor = gpTweakGui->GetScanPaneFlashFactor();
        state.mAlpha = CMath::NeonMax(state.mAlpha - dt, 0.0f);
        const float flash = state.mAlpha > fadeOut ? 1.0f - (state.mAlpha - fadeOut) / fadeIn
                                                   : state.mAlpha / fadeOut;
        pane->SetFlashFactor(flashFactor * flash * mBodyAlpha);
      }
      const float alpha = download * mBodyAlpha;
      const CColor4f& color = gpTweakGuiColors->GetScanDisplayImagePaneColor();
      pane->SetColor(with_alpha(color, alpha * color.GetAlpha()));
      pane->SetDeResFactor(1.0f - alpha);
      if (GetDownloadStartTime(i) - gpTweakGui->GetScanAppearanceDuration() < scanningTime) {
        CDataDot& dot = mDataDots[i];
        switch (dot.GetDotState()) {
        case CDataDot::kDS_Seek:
        case CDataDot::kDS_Hold:
          dot.SetDotState(CDataDot::kDS_RevealPane);
          dot.StartTransitionTo(CVector2f::skZeroVector, gpTweakGui->GetScanAppearanceDuration());
          break;
        case CDataDot::kDS_RevealPane:
          if (dot.GetTransitionFactor() == 0.0f) {
            dot.SetDotState(CDataDot::kDS_Done);
            dot.SetDesiredAlpha(0.0f);
            play_sound(NMP1AudioSounds::SFXui_x_scanup_00_oneshot);
            state.mAlpha =
                gpTweakGui->GetScanPaneFadeOutTime() + gpTweakGui->GetScanPaneFadeInTime();
          }
          break;
        default:
          break;
        }
      }
    }
  }

  const float width = float(gpGameGraphics->GetContextWidth());
  const float height = float(gpGameGraphics->GetContextHeight());
  for (int i = 0; i < 4; ++i) {
    CDataDot& dot = mDataDots[i];
    switch (dot.GetDotState()) {
    case CDataDot::kDS_Hidden:
      continue;
    case CDataDot::kDS_Seek:
    case CDataDot::kDS_Hold:
      if (dot.GetTransitionFactor() == 0.0f) {
        const bool hold = dot.GetDotState() == CDataDot::kDS_Hold;
        const float magnitude = gpTweakGui->GetScanDataDotPosRandMagnitude();
        const float durationMin = hold ? gpTweakGui->GetScanDataDotHoldDurationMin()
                                       : gpTweakGui->GetScanDataDotSeekDurationMin();
        const float durationMax = hold ? gpTweakGui->GetScanDataDotHoldDurationMax()
                                       : gpTweakGui->GetScanDataDotSeekDurationMax();
        CRandom16 random(rand());
        const float x = hold ? dot.GetCurrPosition().GetX()
                             : magnitude * random.RangeF(0.0f, 1.0f) - 0.5f * magnitude;
        const float y = hold ? dot.GetCurrPosition().GetY()
                             : magnitude * random.RangeF(0.0f, 1.0f) - 0.5f * magnitude;
        dot.StartTransitionTo(CVector2f(x / width, y / height),
                              durationMin +
                                  (durationMax - durationMin) * random.RangeF(0.0f, 1.0f));
        dot.SetDotState(hold ? CDataDot::kDS_Seek : CDataDot::kDS_Hold);
      }
      break;
    case CDataDot::kDS_RevealPane:
    case CDataDot::kDS_Done: {
      const CVector3f screen = mFrame.GetFrameCamera()->ConvertToScreenSpace(
          mPaneStates[i].mImagePane->GetWorldTransform().GetTranslation());
      dot.SetDestPosition(CVector2f(screen.GetX(), screen.GetY()));
      break;
    }
    default:
      break;
    }
    dot.Update(dt);
  }

  if (active) {
    mTextGroup->SetColor(CColor4f(1.0f, 1.0f, 1.0f, mBodyAlpha));
  } else {
    mState = kSS_Inactive;
    mObject = kInvalidUniqueId;
    mScannableInfo.clear();
    mMessage->TextSupport().SetText(rstl::u16string_l(u""), nullptr, false,
                                    CGuiTextSupport::kFR_No);
    mScrollMessage->TextSupport().SetText(rstl::u16string_l(u""), nullptr, false,
                                          CGuiTextSupport::kFR_No);
    mTextGroup->SetVisibility(false, NGuiUtils::kTM_Children);
    mXMark->SetVisibility(false, NGuiUtils::kTM_Children);
    mButton->SetVisibility(false, NGuiUtils::kTM_Children);
    mDash->SetVisibility(false, NGuiUtils::kTM_Children);
    mMessage = nullptr;
    mScrollMessage = nullptr;
    mTextGroup = nullptr;
    mXMark = nullptr;
    mButton = nullptr;
    mDash = nullptr;
    mPaneStates = rstl::reserved_vector< SBucketPane, 4 >(4, SBucketPane());
    mScanString.clear();
    mPageCounter = 0;
    mScanComplete = false;
  }
}

float CScanDisplayMP1::GetDownloadFraction(int bucket, float time) const {
  if (!mScannableInfo.valid()) {
    return 0.0f;
  }
  const float appearance = mScannableInfo->GetBucket(bucket).GetAppearanceRange();
  const float startTime = GetDownloadStartTime(bucket);
  if (startTime == appearance) {
    return 1.0f;
  }
  return CMath::Clamp(0.0f, (time - startTime) / (appearance - startTime), 1.0f);
}

void CScanDisplayMP1::ProcessControllerInput(const CStateManager& mgr) {
  if (mState == kSS_Inactive || mState == kSS_Done) {
    return;
  }
  const bool pressed = mgr.GetCommandFrame().GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_NextScanPage),
      mgr.GetFinalInput(), CCommandFrame::kFM_Filtered);
  if (mState == kSS_DownloadComplete && mXAlpha == 0.0f) {
    if (pressed) {
      if (mMessage->TextSupport().GetCurTime() < mMessage->TextSupport().GetTotalAnimationTime()) {
        CGuiTextSupport& support = mMessage->TextSupport();
        support.SetCurTime(support.GetTotalAnimationTime());
      } else {
        mState = kSS_ViewingScan;
        mXAlpha = 1.0f;
        play_sound(NMP1AudioSounds::SFXui_x_textscr_00_oneshot);
      }
    }
  } else if (mState == kSS_ViewingScan) {
    const int oldCounter = mPageCounter;
    const int pages = mScrollMessage->TextSupport().GetNumScrollPages();
    if (pages != -1 && pressed) {
      if (oldCounter == 0 && mMessage->TextSupport().GetCurTime() <
                                 mMessage->TextSupport().GetTotalAnimationTime()) {
        CGuiTextSupport& support = mMessage->TextSupport();
        support.SetCurTime(support.GetTotalAnimationTime());
      } else if (oldCounter != 0 && mScrollMessage->TextSupport().GetCurTime() <
                                        mScrollMessage->TextSupport().GetTotalAnimationTime()) {
        CGuiTextSupport& support = mScrollMessage->TextSupport();
        support.SetCurTime(support.GetTotalAnimationTime());
      } else {
        mPageCounter = rstl::min_val(mPageCounter + 1, pages);
      }
    }
    if (mPageCounter != oldCounter) {
      play_sound(NMP1AudioSounds::SFXui_x_textscr_00_oneshot);
      if (mPageCounter == 0) {
        mMessage->SetIsVisible(true);
        mScrollMessage->SetIsVisible(false);
      } else {
        if (oldCounter == 0) {
          mMessage->SetIsVisible(false);
          mScrollMessage->SetIsVisible(true);
        }
        mScrollMessage->TextSupport().SetScrollPageIndex(mPageCounter - 1);
        set_scan_message_type_effect(mScrollMessage, !mScanComplete);
      }
    }
  }

  float xAlpha = 0.0f;
  float buttonAlpha = 0.0f;
  float dashAlpha = 0.0f;
  if (mState == kSS_DownloadComplete) {
    xAlpha = CMath::NeonMin(2.0f * mXAlpha, 1.0f);
    buttonAlpha = __builtin_fabsf(mButtonPulse) * (1.0f - xAlpha);
  } else if (mState == kSS_ViewingScan) {
    if (mPageCounter < mScrollMessage->TextSupport().GetNumScrollPages()) {
      buttonAlpha = __builtin_fabsf(mButtonPulse);
    } else {
      dashAlpha = 1.0f;
    }
  }
  mXMark->SetVisibility(xAlpha > 0.0f, NGuiUtils::kTM_Children);
  mButton->SetVisibility(buttonAlpha > 0.0f, NGuiUtils::kTM_Children);
  mDash->SetVisibility(dashAlpha > 0.0f, NGuiUtils::kTM_Children);
  mXMark->SetColor(CColor4f(1.0f, 1.0f, 1.0f, xAlpha));
  mButton->SetColor(CColor4f(1.0f, 1.0f, 1.0f, buttonAlpha));
  mDash->SetColor(with_alpha(CColor4f::FromBytes(137, 214, 255, 255), dashAlpha));
}

void CScanDisplayMP1::Draw(CGameRenderCommandState& state) const {
  if (!mDataDotTexture->HasLoaded()) {
    return;
  }
  const SBlendModeState blend(kBM_Additive);
  const SDepthModeState depth(kDM_Always);
  const float radius = gpTweakGui->GetScanDataDotRadius();
  const CColor4f& color = gpTweakGuiColors->GetScanDataDotColor();
  for (int i = 0; i < 4; ++i) {
    mDataDots[i].Draw(state, *mProxy, *mDataDotTexture, blend, depth, color, radius);
  }
}

float CScanDisplayMP1::GetTotalDownloadTime() const {
  return mScannableInfo.valid() ? mScannableInfo->GetTotalDownloadTime() : 0.0f;
}

CScannableObjectInfoMP1::EPanelType CScanDisplayMP1::GetPanelType(int bucket) const {
  return mScannableInfo.valid() ? mScannableInfo->GetBucket(bucket).GetImagePosition()
                                : CScannableObjectInfoMP1::kPT_0;
}
