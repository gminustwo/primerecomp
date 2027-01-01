#include "MetroidPrime/CLoadingScreenRenderJob.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Math/CColor4f.hpp"

typedef TRenderJobMsg1< CLoadingScreenRenderJob::kM_ChangeScissor, SScissorTestState, 'CHDA' > CChangeScissorMsg;
typedef TRenderJobMsg1< CLoadingScreenRenderJob::kM_SetupData, SLdrLoadingScreenSetup, 'SDAT' > CSetupDataMsg;
typedef TRenderJobMsg1< CLoadingScreenRenderJob::kM_SafeToLoadAreaImage, CObjectId, 'SLAI' > CLoadAreaImageMsg;
typedef TRenderJobMsg1< CLoadingScreenRenderJob::kM_Update, CLoadingScreenIOWin::SUpdateData, 'UPDA' > CUpdateMsg;

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

CRenderJobMsg CLoadingScreenRenderJob::MakeUpdateMsg(const CLoadingScreenIOWin::SUpdateData& data) {
  return CUpdateMsg::Build(data);
}

CLoadingScreenRenderJob::CLoadingScreenRenderJob()
: mScissor(SScissorTestState::Disabled())
, mInitialized(false)
, mReleaseBackground(false)
, mClearScreen(true)
, mTickerAlpha(0.f)
, mBackgroundAlpha(0.f)
, mStaticAlpha(0.f)
, mShowBackground(CLoadingScreenIOWin::kSB_Yes) {}

CLoadingScreenRenderJob::~CLoadingScreenRenderJob() {}

CRenderJobMsg CLoadingScreenRenderJob::MakeChangeScissorMsg(const SScissorTestState& scissor) {
  return CChangeScissorMsg::Build(scissor);
}

CRenderJobMsg CLoadingScreenRenderJob::MakeSetupDataMsg(const SLdrLoadingScreenSetup& setup) {
  return CSetupDataMsg::BuildMoved(SLdrLoadingScreenSetup::MakeCopy(setup));
}

CRenderJobMsg CLoadingScreenRenderJob::MakeSafeToLoadAreaImageMsg(const CObjectId& area) {
  return CLoadAreaImageMsg::Build(area);
}

CRenderJobMsg CLoadingScreenRenderJob::MakeSafeToUseBlendMsg() {
  return CRenderJobMsg(kM_SafeToUseBlend, rstl::rc_ptr< IRenderJobMsgData >());
}

void CLoadingScreenRenderJob::Execute(CRenderManager&, CScene*) {
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  if (mNextBackground.get() != nullptr && mNextBackground->IsReady()) {
    mBackground = mNextBackground;
    mNextBackground = rstl::auto_ptr< CMaterialInstanceData >();
  } else if (mReleaseBackground) {
    mBackground = rstl::auto_ptr< CMaterialInstanceData >();
    mReleaseBackground = false;
  }
  const bool showBackground =
      mBackground.get() != nullptr && mBackground->IsReady() && mShowBackground == CLoadingScreenIOWin::kSB_Yes;
  const float tickerAlpha = mTickerAlpha;
  if (!showBackground && !(tickerAlpha > 0.f)) {
    return;
  }
  CGraphicsFrameBufferToken* const frameBuffer = NRenderTargets::get_main_frame_buffer().get();
  if (frameBuffer == nullptr) {
    return;
  }
  CRender2D::SetupTransforms(context.TransformCache());
  context.BindFrameBuffer(*frameBuffer);
  if (mClearScreen) {
    context.ClearTarget(CClearTargets(uchar(1)));
  }
  if (showBackground) {
    if (mBackgroundAlpha > 0.f) {
      CRender2D::BindStateWithScissor(context, kBM_Alpha, mScissor);
      CMaterialInstanceData& background = *mBackground;
      background.BindColorData(NMaterialSimpleTexture::get_color_sample_data_id(),
                               CColor4f(1.f, 1.f, 1.f, mBackgroundAlpha));
      CGraphicsUtilCache::Get()->DrawUniformQuad_PositionTexCoordOnly(context, *mBackground);
    }
    if (mStaticAlpha > 0.f) {
      CRender2D::BindStateWithScissor(context, kBM_Additive, mScissor);
      mStatic.Render(context, mStaticAlpha);
    }
  }
  if (tickerAlpha > 0.f) {
    CRender2D::BindStateWithScissor(context, kBM_Alpha, mScissor);
    mTicker.Render(context, mTickerAlpha);
  }
  context.UnBindFrameBuffer();
}

void CLoadingScreenRenderJob::HandleMsg(CRenderManager&, const CRenderJobMsg& msg) {
  switch (msg.GetMsg()) {
  case kM_ChangeScissor:
    mScissor = CChangeScissorMsg::Get(msg);
    break;
  case kM_SetupData:
    mSetup = SLdrLoadingScreenSetup::MakeCopy(CSetupDataMsg::Get(msg));
    break;
  case kM_SafeToLoadAreaImage: {
    const CObjectId& area = CLoadAreaImageMsg::Get(msg);
    CObjectId image = CObjectId::Invalid();
    for (const SLdrLoadingScreenAreaImage& entry : mSetup.mAreaImages) {
      if (entry.mArea == area) {
        image = entry.mImage;
        break;
      }
    }
    if (image == mBackgroundTag.GetId()) {
      break;
    }
    if (image == CObjectId::Invalid()) {
      mBackgroundTag = CObjectTag::Invalid();
      mReleaseBackground = true;
    } else {
      mBackgroundTag = CObjectTag(__builtin_bswap32(NTextureFormat::k4CC_TextureAsset.GetValue()), image,
                                  CObjectId::Invalid(), nullptr);
      const TCachedToken< CGraphicsTextureToken > texture(gpResourceStore->GetObj(mBackgroundTag));
      mNextBackground = rstl::auto_ptr< CMaterialInstanceData >(
          NMaterialSimpleTexture::build_texture_sample_mod_color_instance(texture, skWhite).release());
    }
    break;
  }
  case kM_SafeToUseBlend:
    mTicker.Initialize(mSetup);
    mStatic.Initialize(mSetup);
    mInitialized = true;
    break;
  case kM_Update: {
    const CLoadingScreenIOWin::SUpdateData& data = CUpdateMsg::Get(msg);
    mClearScreen = data.mClearScreen;
    mTickerAlpha = data.mTickerAlpha;
    mBackgroundAlpha = data.mBackgroundAlpha;
    mStaticAlpha = data.mStaticAlpha;
    mShowBackground = data.mShowBackground;
    TimerTick(data.mTime);
    break;
  }
  default:
    break;
  }
}

void CLoadingScreenRenderJob::TimerTick(float time) {
  mTicker.Update(time);
  mStatic.Update(time);
}
