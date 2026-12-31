#include "Kyoto/Graphics/CGraphicsContext_NVN.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsUtil.hpp"
#include "Kyoto/Graphics/NVNUtil.hpp"

IGraphicsContext* IGraphicsContext::BuildContext(const COsContext& osContext, uint flags) {
  const CVector2i console(COsContext::GetScreenWidth(), COsContext::GetScreenHeight());
  const int fullWidth = COsContext::GetHandheldFullWidth();
  const int fullHeight = COsContext::GetHandheldFullHeight();
  const int contentWidth = COsContext::GetHandheldContentWidth();
  const int contentHeight = COsContext::GetHandheldContentHeight();
  return new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) CGraphicsContext_NVN(
      SGraphicsContextResolution(console, console),
      SGraphicsContextResolution(CVector2i(fullWidth, fullHeight),
                                 CVector2i(contentWidth, contentHeight)),
      flags);
}

CGraphicsContext_NVN::CGraphicsContext_NVN(const SGraphicsContextResolution& console,
                                           const SGraphicsContextResolution& handheld, uint flags)
: mConsole(console), mHandheld(handheld), mFlags(flags), mTexture(-1), mHasSync(false) {}

CGraphicsContext_NVN::~CGraphicsContext_NVN() {}

const SGraphicsContextResolution&
CGraphicsContext_NVN::GetResolutionForMode(NHardwareContext::EMode mode) const {
  return mode == NHardwareContext::kM_Handheld ? mHandheld : mConsole;
}

bool CGraphicsContext_NVN::Resize(CGraphicsDevice_NVN& device, const CVector2i& size) {
  const int width = size.GetX();
  const int height = size.GetY();
  CGraphicsServerDevice::NVN_FlushUnusedGpuAllocations();
  for (const rstl::ncrc_ptr< CGraphicsTextureToken_NVN >& texture : mTextures) {
    // The frame buffer resizes its own.
    const bool own =
        texture.get() == mFrameBuffer->CGraphicsFrameBufferToken_NVN::GetColorAttachment(0).get();
    if (!own && !texture->ResizeWithExistingAllocation(device, width, height)) {
      return false;
    }
  }
  if (!mFrameBuffer->ResizeWithExistingAllocations(device, width, height)) {
    return false;
  }
  pfnc_nvnWindowSetCrop(&mWindow->Window(), 0, 0, width, height);
  return true;
}

void CGraphicsContext_NVN::Release() {
  mFrameBuffer.reset();
  mTextures.clear();
  mTexture = -1;
  if (mHasSync) {
    pfnc_nvnSyncFinalize(&mSync);
    mHasSync = false;
  }
  CFrameDelayedKiller_NVN::AddWindow(rstl::move(mWindow));
}

bool CGraphicsContext_NVN::IsSetup() const { return mFrameBuffer.get() != nullptr; }

static rstl::ncrc_ptr< CGraphicsTextureToken_NVN >
BuildDisplayTexture(CGraphicsDevice_NVN& device,
                    const SGraphicsTextureDisplayContext_NVN& context) {
  rstl::ncrc_ptr< CGraphicsTextureToken_NVN > texture =
      rstl::make_ncrc_ptr< CGraphicsTextureToken_NVN >();
  if (!texture->BuildForDisplay(device, context)) {
    return rstl::ncrc_ptr< CGraphicsTextureToken_NVN >();
  }
  return texture;
}

bool CGraphicsContext_NVN::SetupWindow(CGraphicsDevice_NVN& device, const CVector2i& size,
                                       void* window) {
  Release();

  SGraphicsTextureDisplayContext_NVN context;
  context.mWidth = size.GetX();
  context.mHeight = size.GetY();
  context.mFormat = ETextureFormat(13);
  context.mSampler =
      SBuildTextureSamplerParams::Simple(ETextureFilter(1), ETextureWrap(0), ETextureBorder(-1));
  mTextures.clear();
  for (int i = 0; i < 2; ++i) {
    rstl::ncrc_ptr< CGraphicsTextureToken_NVN > texture = BuildDisplayTexture(device, context);
    if (texture.get() == nullptr) {
      return false;
    }
    mTextures.push_back(texture);
  }

  const rstl::ncrc_ptr< CGraphicsTextureToken > depth = CGraphicsUtil::BuildTextureForRenderTarget(
      context.mWidth, context.mHeight, ETextureFormat(0x12), ETextureFilter(0), ETextureWrap(0),
      ETextureBorder(-1));
  if (depth.get() == nullptr) {
    return false;
  }
  const rstl::ncrc_ptr< CGraphicsTextureToken > color = mTextures[0];
  mFrameBuffer = rstl::ncrc_ptr< CGraphicsFrameBufferToken_NVN >(
      rstl::static_pointer_cast< CGraphicsFrameBufferToken_NVN >(
          CGraphicsUtil::BuildFrameBufferFromTextures({color, depth})));
  if (mFrameBuffer.get() == nullptr) {
    return false;
  }

  rstl::reserved_vector< NVNtexture*, 2 > textures;
  for (const rstl::ncrc_ptr< CGraphicsTextureToken_NVN >& texture : mTextures) {
    textures.push_back(texture->TextureNVN());
  }
  NVNwindowBuilder builder;
  pfnc_nvnWindowBuilderSetDefaults(&builder);
  pfnc_nvnWindowBuilderSetTextures(&builder, textures.size(), textures.data());
  pfnc_nvnWindowBuilderSetNativeWindow(&builder, window);
  mWindow.reset(new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6))
                    NVNManaged::CWindow);
  if (!mWindow->Init(device, builder)) {
    return false;
  }
  mHasSync = true;
  return device.InitializeSync(mSync);
}

bool CGraphicsContext_NVN::AcquireWindow(NVNqueue& queue) {
  int texture = mTexture;
  if (pfnc_nvnWindowAcquireTexture(&mWindow->Window(), &mSync, &texture) != 0 || texture < 0 ||
      texture >= mTextures.size()) {
    rs_nvn_error("Failed to acquire texture. Got index: %i\n", texture);
    return false;
  }
  if (pfnc_nvnQueueWaitSync(&queue, &mSync) == 0) {
    rs_nvn_error("Failed to inject queue wait sync for window sync.\n");
    return false;
  }
  mTexture = texture;
  mFrameBuffer->ReplaceColorAttachment(mTextures[texture], 0);
  return true;
}

bool CGraphicsContext_NVN::PresentWindow(NVNqueue& queue) {
  pfnc_nvnSyncWait(&mSync, ~0ul);
  pfnc_nvnQueuePresentTexture(&queue, &mWindow->Window(), mTexture);
  mTexture = -1;
  return true;
}

uint CGraphicsContext_NVN::GetCreateFlags() const { return mFlags; }

// Nothing else of it is in the game.
struct SWindowSync {
  SWindowSync();
};

SWindowSync::SWindowSync() {}
