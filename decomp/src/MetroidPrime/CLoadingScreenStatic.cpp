#include "MetroidPrime/CLoadingScreenStatic.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLoadingScreenSetup.hpp"

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

CLoadingScreenStatic::CLoadingScreenStatic() : mFrameRate(0.f), mImage(0) {}

CLoadingScreenStatic::~CLoadingScreenStatic() {}

void CLoadingScreenStatic::Initialize(const SLdrLoadingScreenSetup& setup) {
  mImages.clear();
  mImages.reserve(ulong(long(setup.mStaticImages.size())));
  for (int i = 0; i < setup.mStaticImages.size(); ++i) {
    const CObjectTag tag(__builtin_bswap32(NTextureFormat::k4CC_TextureAsset.GetValue()), setup.mStaticImages[i],
                         CObjectId::Invalid(), nullptr);
    const TCachedToken< CGraphicsTextureToken > texture(gpResourceStore->GetObj(tag));
    mImages.push_back(NMaterialSimpleTexture::build_texture_sample_mod_color_instance(texture, skWhite));
  }
  mFrameRate = setup.mStaticFrameRate;
}

void CLoadingScreenStatic::Update(float time) {
  if (!GetImagesLoaded()) {
    return;
  }
  if (mFrameRate > 0.f && mImages.size() > 1) {
    mImage = int(mFrameRate * time) % mImages.size();
  }
}

bool CLoadingScreenStatic::GetImagesLoaded() const {
  for (const rstl::single_ptr< CMaterialInstanceData >& image : mImages) {
    if (image.get() == nullptr || !image->IsReady()) {
      return false;
    }
  }
  return true;
}

void CLoadingScreenStatic::Render(CGraphicsDeviceContext& context, float alpha) {
  if (mImages.size() <= mImage) {
    return;
  }
  CMaterialInstanceData* const image = mImages[mImage].get();
  if (image == nullptr) {
    return;
  }
  image->BindColorData(NMaterialSimpleTexture::get_color_sample_data_id(), CColor4f(1.f, 1.f, 1.f, alpha));
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, *image);
}
