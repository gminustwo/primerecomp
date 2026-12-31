#include "Kyoto/Graphics/CTextSceneNodeProxy.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Graphics/CTextSceneNode.hpp"

namespace {
inline bool IsAlmostZero(float v) { return __builtin_fabsf(v) < 1e-05f; }

template < typename T >
inline bool AreSame(const rstl::vector< T >& a, const rstl::vector< T >& b) {
  if (a.size() != b.size()) {
    return false;
  }
  for (int i = 0; i < a.size(); ++i) {
    if (!(a[i] == b[i])) {
      return false;
    }
  }
  return true;
}
} // namespace

CTextSceneNodeCreateData::CTextSceneNodeCreateData(
    const CRenderSceneNodeCreateData& data, IObjectStore& store, const NMessageTableManager::CTextElementInfo& text,
    float x28, const CVector2f& extents, const CVector2f& spacing, const CObjectId& font, const CObjectId& requester,
    const CFont::EAtlasTypes& atlas, const NRenderText::SFontColors& colors, int outlineSize,
    const CVector3f& shadowOffset, float fadeTime, float charsPerSecond,
    const rstl::vector< rstl::pair< float, int > >& ageOffsets, const NRenderText::TTextOptions& options)
: mData(data)
, mText(text)
, x28_(x28)
, mExtents(extents)
, mSpacing(spacing)
, mResources{&store, font, requester}
, mAtlas(atlas)
, mColors(colors)
, mOutlineSize(outlineSize)
, mShadowOffset(shadowOffset)
, mFadeTime(fadeTime)
, mCharsPerSecond(charsPerSecond)
, mAgeOffsets(ageOffsets)
, mOptions(options) {
  if (IsAlmostZero(mFadeTime)) {
    mFadeTime = 1.f;
  }
  if (IsAlmostZero(mCharsPerSecond)) {
    mCharsPerSecond = 1.f;
  }
}

CTextSceneNodeData::CTextSceneNodeData()
: mDiffuseColor(1.f, 1.f, 1.f, 1.f)
, mAge(0.f)
, mPageNo(0)
, x8c_(false)
, mFadeTime(0.f)
, mCharsPerSecond(0.f)
, mNumPages(0)
, mNumCharacters(0) {}

CTextSceneNodeProxy* CTextSceneNodeProxy::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                const CTextSceneNodeCreateData& createData, const CTransform4f& xf,
                                                bool active) {
  typedef CTemplatedRenderSceneNodeBuilder_NoScene< CTextSceneNode, CTextSceneNodeCreateData, CTextSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CTextSceneNodeData > data = rstl::make_ncrc_ptr< CTextSceneNodeData >();
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(createData, data));
  return new CTextSceneNodeProxy(scene, builder, data, xf, active, createData);
}

CTextSceneNodeProxy::~CTextSceneNodeProxy() {}

void CTextSceneNodeProxy::SetTextElementInfo(const NMessageTableManager::CTextElementInfo& text) {
  if (!AreSame(mText.GetElements(), text.GetElements())) {
    mText = text;
    mChanges.Set(CTextSceneNodeData::kC_Text, true);
  }
}

void CTextSceneNodeProxy::SetTextOptions(const NRenderText::TTextOptions& options) {
  if (mOptions.GetBits() != options.GetBits()) {
    mOptions = options;
    mChanges.Set(CTextSceneNodeData::kC_Options, true);
  }
}

void CTextSceneNodeProxy::SetDiffuseColor(const CColor4f& color) {
  if (mDiffuseColor.GetRed() != color.GetRed() || mDiffuseColor.GetGreen() != color.GetGreen() ||
      mDiffuseColor.GetBlue() != color.GetBlue() || mDiffuseColor.GetAlpha() != color.GetAlpha()) {
    mDiffuseColor = color;
    mChanges.Set(CTextSceneNodeData::kC_Color, true);
  }
}

void CTextSceneNodeProxy::SetAge(float age) {
  if (mAge != age) {
    mAge = age;
    mChanges.Set(CTextSceneNodeData::kC_Age, true);
  }
}

void CTextSceneNodeProxy::SetAgeOffsets(const rstl::vector< rstl::pair< float, int > >& offsets) {
  if (!AreSame(mAgeOffsets, offsets)) {
    mAgeOffsets = offsets;
    mChanges.Set(CTextSceneNodeData::kC_AgeOffsets, true);
  }
}

void CTextSceneNodeProxy::SetPageNo(uint page) {
  if (mPageNo != page) {
    mPageNo = page;
    mChanges.Set(CTextSceneNodeData::kC_PageNo, true);
  }
}

void CTextSceneNodeProxy::SetTypeWriteOptions(bool typeWrite, float fadeTime, float charsPerSecond) {
  if (IsAlmostZero(fadeTime) || IsAlmostZero(charsPerSecond)) {
    return;
  }
  if (mOptions.Has(NRenderText::kTO_TypeWrite) != typeWrite) {
    mOptions.Set(NRenderText::kTO_TypeWrite, typeWrite);
    mChanges.Set(CTextSceneNodeData::kC_Options, true);
    mChanges.Set(CTextSceneNodeData::kC_TypeWrite, true);
  }
  if (mFadeTime != fadeTime || mCharsPerSecond != charsPerSecond) {
    mFadeTime = fadeTime;
    mCharsPerSecond = charsPerSecond;
    mChanges.Set(CTextSceneNodeData::kC_TypeWrite, true);
  }
}

bool CTextSceneNodeProxy::GetBoundsIfChanged(CAABox& bounds) {
  if (!mChanges.Has(CTextSceneNodeData::kC_Bounds)) {
    return false;
  }
  bounds = mBounds;
  mChanges.Set(CTextSceneNodeData::kC_Bounds, false);
  return true;
}

CTextSceneNodeProxy::CTextSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                         const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                         const rstl::ncrc_ptr< CTextSceneNodeData >& data, const CTransform4f& xf,
                                         bool active, const CTextSceneNodeCreateData& createData)
: CRenderSceneNodeProxy(scene, builder, data, xf, active)
, mText(createData.mText)
, mOptions(createData.mOptions)
, mDiffuseColor(1.f, 1.f, 1.f, 1.f)
, mAge(0.f)
, xe0_(0)
, mPageNo(0)
, mFadeTime(0.f)
, mCharsPerSecond(0.f)
, mNumPages(0)
, mNumCharacters(createData.mText.GetNumCharacters()) {}

void CTextSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (!IsActive()) {
    return;
  }
  CTextSceneNodeData& data = static_cast< CTextSceneNodeData& >(*GetSharedData());
  if (mChanges.GetBits() != 0) {
    if (mChanges.Has(CTextSceneNodeData::kC_Text)) {
      data.mText = mText;
      data.mChanges.Set(CTextSceneNodeData::kC_Text, true);
      mChanges.Set(CTextSceneNodeData::kC_Text, false);
    }
    if (mChanges.Has(CTextSceneNodeData::kC_Options)) {
      data.mOptions = mOptions;
      data.mChanges.Set(CTextSceneNodeData::kC_Options, true);
      mChanges.Set(CTextSceneNodeData::kC_Options, false);
    }
    if (mChanges.Has(CTextSceneNodeData::kC_Color)) {
      data.mDiffuseColor = mDiffuseColor;
      data.mChanges.Set(CTextSceneNodeData::kC_Color, true);
      mChanges.Set(CTextSceneNodeData::kC_Color, false);
    }
    if (mChanges.Has(CTextSceneNodeData::kC_Age)) {
      data.mAge = mAge;
      data.mChanges.Set(CTextSceneNodeData::kC_Age, true);
      mChanges.Set(CTextSceneNodeData::kC_Age, false);
    }
    if (mChanges.Has(CTextSceneNodeData::kC_AgeOffsets)) {
      data.mAgeOffsets = mAgeOffsets;
      data.mChanges.Set(CTextSceneNodeData::kC_AgeOffsets, true);
      mChanges.Set(CTextSceneNodeData::kC_AgeOffsets, false);
    }
    if (mChanges.Has(CTextSceneNodeData::kC_PageNo)) {
      data.mPageNo = mPageNo;
      data.mChanges.Set(CTextSceneNodeData::kC_PageNo, true);
      mChanges.Set(CTextSceneNodeData::kC_PageNo, false);
    }
    if (mChanges.Has(CTextSceneNodeData::kC_TypeWrite)) {
      data.mFadeTime = mFadeTime;
      data.mCharsPerSecond = mCharsPerSecond;
      data.mChanges.Set(CTextSceneNodeData::kC_TypeWrite, true);
      mChanges.Set(CTextSceneNodeData::kC_TypeWrite, false);
    }
  }
  if (data.mChanges.GetBits() != 0) {
    if (data.mChanges.Has(CTextSceneNodeData::kC_NumPages)) {
      mNumPages = data.mNumPages;
      data.mChanges.Set(CTextSceneNodeData::kC_NumPages, false);
    }
    if (data.mChanges.Has(CTextSceneNodeData::kC_NumCharacters)) {
      mNumCharacters = data.mNumCharacters;
      data.mChanges.Set(CTextSceneNodeData::kC_NumCharacters, false);
    }
    if (data.mChanges.Has(CTextSceneNodeData::kC_Bounds)) {
      mBounds = data.mBounds;
      mChanges.Set(CTextSceneNodeData::kC_Bounds, true);
      data.mChanges.Set(CTextSceneNodeData::kC_Bounds, false);
    }
  }
}

CTextSceneNodeData::~CTextSceneNodeData() {}
