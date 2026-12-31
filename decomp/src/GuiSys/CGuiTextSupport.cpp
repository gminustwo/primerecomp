#include "GuiSys/CGuiTextSupport.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Text/CMessageTable.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "libm.h"

CHECK_SIZEOF(NSceneNodeProxy::graveyard_control_block< CTextSceneNodeProxyMPT >, 0x18);

static const float skAnimationPeriod = 900.0f;

CGuiTextSupport::CGuiTextSupport(CInputStream& in)
: mProperties(in)
, mAnimationAge(0.0f)
, mAdjustLineToImageHeight(false)
, mAge(0.0f)
, mTypeWrite(false)
, mFadeTime(0.1f)
, mCharsPerSecond(10.0f)
, mTextChanged(false)
, mBounds(CAABox::skInvertedBox)
, mPage(0)
, xf0_(false)
, mNoDepthTest(false)
, mColorAssist(EColorAssistMode(0)) {}

CGuiTextSupport::CGuiTextSupport(const CGuiTextProperties& properties)
: mProperties(properties)
, mAnimationAge(0.0f)
, mAdjustLineToImageHeight(false)
, mAge(0.0f)
, mTypeWrite(false)
, mFadeTime(0.1f)
, mCharsPerSecond(10.0f)
, mTextChanged(false)
, mBounds(CAABox::skInvertedBox)
, mPage(0)
, xf0_(false)
, mNoDepthTest(false)
, mColorAssist(EColorAssistMode(0)) {}

CGuiTextSupport::~CGuiTextSupport() {}

bool CGuiTextSupport::GetIsTextSupportFinishedLoading() const { return true; }

void CGuiTextSupport::SetText(const rstl::u16string& text, const char* id, bool xf0,
                              EForceRefresh force) {
  if (force != kFR_Yes && mText == text) {
    return;
  }
  mText = text;
  mAge = 0.0f;
  mAgeOffsets.clear();
  mPage = 0;
  xf0_ = xf0;
  if (HaveValidTextSceneNode()) {
    mTextChanged = true;
  }
}

bool CGuiTextSupport::HaveValidTextSceneNode() const { return mSceneNodeProxy.get() != nullptr; }

void CGuiTextSupport::SetTextByStringId(const char* id, bool xf0, EForceRefresh force) {
  rstl::u16string text;
  if (id != nullptr) {
    text = CMessageTableManager::Instance()->GetString(id);
  }
  SetText(text, id, xf0, force);
}

// Doubles what there is room for when it is full.
template < typename T >
static inline void make_room_for_one(rstl::vector< T >& items) {
  const ulong needed = ulong(long(items.size()) + 1);
  if (needed > ulong(long(items.capacity()))) {
    ulong capacity = ulong(long(items.capacity() == 0 ? 1 : items.capacity() * 2));
    while (capacity < needed) {
      capacity *= 2;
    }
    items.reserve(capacity);
  }
}

void CGuiTextSupport::AddText(const rstl::u16string& text) {
  if (HaveValidTextSceneNode()) {
    make_room_for_one(mAgeOffsets);
    const float over = GetCurrentAnimationOverAge();
    const float age = mAge < over ? over : mAge;
    mAgeOffsets.push_back(rstl::pair< float, int >(age, mSceneNodeProxy->GetNumCharacters()));
  }
  mText += text;
  ClearBuffer();
}

float CGuiTextSupport::GetCurrentAnimationOverAge() const {
  if (!TextSceneNodeReady() || !mTypeWrite) {
    return 0.0f;
  }
  const int count = mSceneNodeProxy->GetNumCharacters();
  float age;
  if (!mAgeOffsets.empty()) {
    const rstl::pair< float, int >& last = mAgeOffsets.back();
    age = last.first + float(count - last.second) / mCharsPerSecond;
  } else {
    age = float(count) / mCharsPerSecond;
  }
  return CMath::NeonMax(age, 0.0f);
}

void CGuiTextSupport::ClearBuffer() { mSceneNodeProxy.reset(); }

void CGuiTextSupport::BuildTextOptions(NRenderText::TTextOptions& options) const {
  options = NRenderText::TTextOptions();
  options.Set(NRenderText::kTO_AlignLeft, mProperties.mJustification == NGuiUtils::kJH_Left);
  options.Set(NRenderText::kTO_AlignCenter, mProperties.mJustification == NGuiUtils::kJH_Center);
  options.Set(NRenderText::kTO_AlignRight, mProperties.mJustification == NGuiUtils::kJH_Right);
  options.Set(NRenderText::kTO_AlignTop,
              mProperties.mVerticalJustification == NGuiUtils::kJV_Top);
  options.Set(NRenderText::kTO_AlignMiddle,
              mProperties.mVerticalJustification == NGuiUtils::kJV_Center);
  options.Set(NRenderText::kTO_AlignBottom,
              mProperties.mVerticalJustification == NGuiUtils::kJV_Bottom);
  options.Set(NRenderText::kTO_Outline,
              mProperties.mOutlineSize > 0 && mProperties.mOutlineColor.GetAlpha() > 0.0f);
  options.Set(NRenderText::kTO_NoDepthTest, mNoDepthTest);
  options.Set(NRenderText::kTO_Wrap, mProperties.mWrap);
  options.Set(NRenderText::kTO_WordSeparation,
              CMessageTable::LanguageUsesWordSeparation(COsContext::GetLanguage()));
  options.Set(NRenderText::kTO_RenderDuringRebuild, mProperties.mRenderDuringRebuild);
  options.Set(NRenderText::kTO_TypeWrite, mTypeWrite);
  options.Set(NRenderText::kTO_ColorAssist1, mColorAssist == 1);
  options.Set(NRenderText::kTO_ColorAssist2, mColorAssist == 2);
  options.Set(NRenderText::kTO_ColorAssist3, mColorAssist == 3);
}

inline void CGuiTextSupport::UpdateTextOptions() {
  if (HaveValidTextSceneNode()) {
    NRenderText::TTextOptions options;
    BuildTextOptions(options);
    mSceneNodeProxy->SetTextOptions(options);
  }
}

void CGuiTextSupport::SetFontName(rstl::string name) {
  if (GetFontName() != name) {
    mProperties.mFont = name;
    ClearBuffer();
  }
}

void CGuiTextSupport::SetIsWrap(bool wrap) {
  if (mProperties.mWrap != wrap) {
    mProperties.mWrap = wrap;
    UpdateTextOptions();
  }
}

void CGuiTextSupport::SetIsAdjustLineToImageHeight(bool adjust) {
  if (mAdjustLineToImageHeight != adjust) {
    mAdjustLineToImageHeight = adjust;
    ClearBuffer();
  }
}

void CGuiTextSupport::SetShouldRenderDuringRebuild(bool render) {
  if (mProperties.mRenderDuringRebuild != render) {
    mProperties.mRenderDuringRebuild = render;
    UpdateTextOptions();
  }
}

void CGuiTextSupport::SetIsLeftToRight(bool leftToRight) {
  if (mProperties.mLeftToRight != leftToRight) {
    mProperties.mLeftToRight = leftToRight;
    ClearBuffer();
  }
}

void CGuiTextSupport::SetJustification(NGuiUtils::EJustificationH justification) {
  if (mProperties.mJustification != justification) {
    mProperties.mJustification = justification;
    UpdateTextOptions();
  }
}

void CGuiTextSupport::SetVerticalJustification(NGuiUtils::EJustificationV justification) {
  if (mProperties.mVerticalJustification != justification) {
    mProperties.mVerticalJustification = justification;
    UpdateTextOptions();
  }
}

void CGuiTextSupport::SetTextScale(float scale) {
  if (mProperties.mScale != scale) {
    mProperties.mScale = scale;
    ClearBuffer();
  }
}

static inline bool is_same_color(const CColor4f& a, const CColor4f& b) {
  return a.GetRed() == b.GetRed() && a.GetGreen() == b.GetGreen() && a.GetBlue() == b.GetBlue() &&
         a.GetAlpha() == b.GetAlpha();
}

void CGuiTextSupport::SetFontColor(const CColor4f& color) {
  if (!is_same_color(mProperties.mFontColor, color)) {
    mProperties.mFontColor = color;
    ClearBuffer();
  }
}

void CGuiTextSupport::SetOutlineColor(const CColor4f& color) {
  if (!is_same_color(mProperties.mOutlineColor, color)) {
    mProperties.mOutlineColor = color;
    ClearBuffer();
  }
}

void CGuiTextSupport::SetGeometryColor(const CColor4f& color) {
  mProperties.mGeometryColor = color;
}

// Null when there is nothing to show or nothing to show it with.
static CTextSceneNodeProxyMPT* build_text_scene_node(
    IObjectStore& store, const rstl::ncrc_ptr< CSceneProxy >& scene, const CObjectId& id,
    const CObjectId& font, const rstl::u16string& text,
    const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images, const CVector2f& extents,
    const CVector2f& x34, const CColor4f& fontColor, const CColor4f& outlineColor, int outlineSize,
    float fadeTime, float charsPerSecond,
    const rstl::vector< rstl::pair< float, int > >& ageOffsets,
    const NRenderText::TTextOptions& options) {
  if (text.empty() || font == CObjectId::Invalid()) {
    return nullptr;
  }
  const NMessageTableManager::CTextElementInfo info(text, images);
  const NRenderText::SFontColors colors(fontColor, outlineColor);
  const CTextSceneNodeCreateData data(
      CRenderSceneNodeCreateData("CGuiTextSupport"), store, info, 4.0f, extents, x34, font, id,
      CFont::GetAtlasFromLanguage(COsContext::GetLanguage()), colors, outlineSize,
      CVector3f::skZeroVector, fadeTime, charsPerSecond, ageOffsets, options);
  return CTextSceneNodeProxyMPT::Build(scene, data, CTransform4f::skIdentity, true);
}

void CGuiTextSupport::CheckAndRebuildTextSceneNode(
    IObjectStore& store, const IFactory& factory, const CObjectId& id,
    const rstl::ncrc_ptr< CSceneProxy >& scene,
    const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images) {
  if (HaveValidTextSceneNode()) {
    if (mTextChanged) {
      const NMessageTableManager::CTextElementInfo info(mText, images);
      mSceneNodeProxy->SetTextElementInfo(info);
      mSceneNodeProxy->SetAge(mAge);
      mSceneNodeProxy->SetAgeOffsets(mAgeOffsets);
      mSceneNodeProxy->SetPageNo(mPage);
      NRenderText::TTextOptions options;
      BuildTextOptions(options);
      mSceneNodeProxy->SetTextOptions(options);
      mTextChanged = false;
    }
    return;
  }
  if (mText.empty()) {
    return;
  }
  const CObjectTag* font = factory.GetResourceIdByName(GetFontName().data());
  if (font == nullptr) {
    return;
  }
  const float scale = __builtin_fabsf(mProperties.mScale) < 1e-5f ? 1.0f : mProperties.mScale;
  const CVector2f extents(float(mProperties.mExtents.GetX()) / scale,
                          float(mProperties.mExtents.GetY()) / scale);
  const CVector2f x6c(float(mProperties.x6c_.GetX()), float(mProperties.x6c_.GetY()));
  NRenderText::TTextOptions options;
  BuildTextOptions(options);
  mSceneNodeProxy = NSceneNodeProxy::make_scene_node_proxy_ptr(build_text_scene_node(
      store, scene, id, font->GetId(), mText, images, extents, x6c, mProperties.mFontColor,
      mProperties.mOutlineColor, mProperties.mOutlineSize, mFadeTime, mCharsPerSecond, mAgeOffsets,
      options));
  mSceneNodeProxy->Set92(10);
  mSceneNodeProxy->SetActive(true);
}

bool CGuiTextSupport::TextSceneNodeReady() const {
  return HaveValidTextSceneNode() && mSceneNodeProxy->GetNumPages() > 0 &&
         mSceneNodeProxy->GetNumCharacters() > 0;
}

void CGuiTextSupport::ReleaseSceneNodeProxies() { mSceneNodeProxy.reset(); }

void CGuiTextSupport::HUDRender(CGuiRenderCommandState& state, const CTransform4f& xf,
                                const CColor4f& color, const SDepthModeState& depth,
                                const SBlendModeState& blend) const {
  mSceneNodeProxy->SetTransform(xf);
  mSceneNodeProxy->QueueRender_HUD(state, CColor4f::Modulate(color, mProperties.mGeometryColor),
                                   depth, blend);
}

void CGuiTextSupport::HUDRenderOrtho(CGuiRenderCommandState& state, const CAABox& box,
                                     const CTransform4f& xf, const CColor4f& color,
                                     const SDepthModeState& depth,
                                     const SBlendModeState& blend) const {
  const CMatrix4f projection =
      CGraphicsMath::BuildProjectionMatrix(SProjectionState::BuildOrthographic(box));
  mSceneNodeProxy->SetTransform(xf);
  mSceneNodeProxy->QueueRender_HUDWithProj(
      state, projection, CVector3f::skZeroVector, CVector3f::skBackVector,
      CColor4f::Modulate(color, mProperties.mGeometryColor), depth, blend);
}

void CGuiTextSupport::Update(float dt) {
  if (!TextSceneNodeReady()) {
    return;
  }
  if (mTypeWrite) {
    mSceneNodeProxy->SetAge(mAge);
    mAge += dt;
  }
  mAnimationAge = fmodf(mAnimationAge + dt, skAnimationPeriod);
  mSceneNodeProxy->SetAnimationAge(mAnimationAge);
}

void CGuiTextSupport::SetTypeWriteEffectOptions(bool typeWrite, float fadeTime,
                                                float charsPerSecond) {
  mTypeWrite = typeWrite;
  mFadeTime = __builtin_fmaxf(fadeTime, 1e-4f);
  mCharsPerSecond = __builtin_fmaxf(charsPerSecond, 1.0f);
  if (HaveValidTextSceneNode()) {
    mSceneNodeProxy->SetTypeWriteOptions(typeWrite, mFadeTime, mCharsPerSecond);
  }
}

float CGuiTextSupport::GetTotalAnimationTime() const {
  if (TextSceneNodeReady() && mTypeWrite) {
    return float(mSceneNodeProxy->GetNumCharacters()) / mCharsPerSecond;
  }
  return 0.0f;
}

float CGuiTextSupport::GetNumCharactersPrinted() const {
  if (TextSceneNodeReady() && mTypeWrite) {
    const float count = float(mSceneNodeProxy->GetNumCharacters());
    const float printed = mAge * mCharsPerSecond;
    return printed > count ? count : printed;
  }
  return 0.0f;
}

float CGuiTextSupport::GetTotalNumCharacters() const {
  if (TextSceneNodeReady()) {
    return mTypeWrite ? float(mSceneNodeProxy->GetNumCharacters()) : 0.0f;
  }
  return 0.0f;
}

const CAABox& CGuiTextSupport::GetTextBounds() const {
  mSceneNodeProxy->GetBoundsIfChanged(mBounds);
  return mBounds;
}

int CGuiTextSupport::GetNumScrollPages() const {
  return TextSceneNodeReady() ? mSceneNodeProxy->GetNumPages() : -1;
}

void CGuiTextSupport::SetScrollPageIndex(int page) {
  mPage = page;
  mAge = 0.0f;
  mAgeOffsets.clear();
  if (HaveValidTextSceneNode()) {
    mSceneNodeProxy->SetPageNo(page);
    mSceneNodeProxy->SetAge(mAge);
    mSceneNodeProxy->SetAgeOffsets(mAgeOffsets);
  }
}
