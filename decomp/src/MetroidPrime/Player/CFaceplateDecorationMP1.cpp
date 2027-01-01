#include "MetroidPrime/Player/CFaceplateDecorationMP1.hpp"

#include "Kyoto/IObjectStore.hpp"

CFaceplateDecorationMP1::CFaceplateDecorationMP1()
: mTextureTag(CObjectTag::Invalid()), mColor(1.f, 1.f, 1.f, 1.f) {}

void CFaceplateDecorationMP1::SetVisorOverlay(const CObjectTag& texture, const CColor4f& color) {
  mColor = color;
  if (texture.GetId() == gkInvalidAssetId && mTexture.valid()) {
    mTexture.clear();
    mTextureTag = texture;
  }
  // The kind of the object isn't asked.
  const bool same = texture.GetId() == mTextureTag.GetId() && texture.GetRequester() == mTextureTag.GetRequester();
  if (!same && texture.GetId() != gkInvalidAssetId) {
    mTextureTag = texture;
    mTexture = gpResourceStore->GetObj(mTextureTag);
    if (mTexture.valid()) {
      mTexture->Lock();
    }
  }
}

bool CFaceplateDecorationMP1::ShouldRenderVisorOverlay() const {
  return mTexture.valid() && mTexture->HasLoaded() && mColor.GetAlpha() > 0.f;
}

const CToken& CFaceplateDecorationMP1::GetOverlayTexture() const { return *mTexture; }

const CColor4f& CFaceplateDecorationMP1::GetOverlayColor() const { return mColor; }
