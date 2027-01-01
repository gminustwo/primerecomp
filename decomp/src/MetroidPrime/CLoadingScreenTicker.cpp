#include "MetroidPrime/CLoadingScreenTicker.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLoadingScreenSetup.hpp"

#include "libm.h"

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

CLoadingScreenTicker::CLoadingScreenTicker()
: mTime(0.f)
, mAngle(0.f)
, mPosition(CVector2f::skZeroVector)
, mScreenSize(CVector2i::skOneVector)
, mPeriod(1.f)
, mFrameRate(0.f)
, mImage(0) {}

CLoadingScreenTicker::~CLoadingScreenTicker() {}

void CLoadingScreenTicker::Initialize(const SLdrLoadingScreenSetup& setup) {
  mImages.clear();
  mImages.reserve(ulong(long(setup.mTickerImages.size())));
  for (int i = 0; i < setup.mTickerImages.size(); ++i) {
    const CObjectTag tag(__builtin_bswap32(NTextureFormat::k4CC_TextureAsset.GetValue()), setup.mTickerImages[i],
                         CObjectId::Invalid(), nullptr);
    const TCachedToken< CGraphicsTextureToken > texture(gpResourceStore->GetObj(tag));
    mImages.push_back(NMaterialSimpleTexture::build_texture_sample_mod_color_instance(texture, skWhite));
  }
  mPosition = CVector2f(setup.mTickerPositionX, setup.mTickerPositionY);
  mScreenSize = CVector2i(setup.mScreenWidth, setup.mScreenHeight);
  mPeriod = setup.mTickerPeriod;
  mFrameRate = setup.mTickerFrameRate;
}

void CLoadingScreenTicker::Update(float time) {
  if (!GetImagesLoaded()) {
    return;
  }
  if (!(__builtin_fabsf(mPeriod) < 0.00001f)) {
    mTime = fmodf(time, mPeriod);
    mAngle = mTime * FastReciprocalF(mPeriod) * 360.f;
  }
  if (mFrameRate > 0.f && mImages.size() > 1) {
    mAngle = 0.f;
    mImage = int(mFrameRate * time) % mImages.size();
  }
}

bool CLoadingScreenTicker::GetImagesLoaded() const {
  for (const rstl::single_ptr< CMaterialInstanceData >& image : mImages) {
    if (image.get() == nullptr || !image->IsReady()) {
      return false;
    }
  }
  return true;
}

void CLoadingScreenTicker::Render(CGraphicsDeviceContext& context, float alpha) {
  if (mImages.size() <= mImage) {
    return;
  }
  CMaterialInstanceData* const image = mImages[mImage].get();
  if (image == nullptr) {
    return;
  }
  const CMaterialTextureData* const data =
      static_cast< const CMaterialInstanceData* >(image)->GetTextureData(NMaterialSimpleTexture::get_texture_sample_data_id());
  if (data == nullptr) {
    return;
  }
  const CGraphicsTextureToken* const texture = data->GetTexture();
  if (texture == nullptr) {
    return;
  }
  const float width = float(texture->GetWidth());
  const float height = float(texture->GetHeight());
  const CAABox2i bounds = CGraphicsServerDevice::GetCurrentContextBounds();
  const float scaleX = float(bounds.GetWidth()) * FastReciprocalF(float(mScreenSize.GetX()));
  const float scaleY = float(bounds.GetHeight()) * FastReciprocalF(float(mScreenSize.GetY()));
  context.TransformCache().BindModelToWorld(CTransform4f::RotateZ(CRelAngle::FromDegrees(mAngle)));
  context.SetViewport(int(scaleX * (mPosition.GetX() - width * 0.5f)),
                      int((mPosition.GetY() - height * 0.5f) * scaleY), int(scaleX * width), int(scaleY * height));
  image->BindColorData(NMaterialSimpleTexture::get_color_sample_data_id(), CColor4f(1.f, 1.f, 1.f, alpha));
  CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, *image);
}
