#pragma once

#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken_NVN.hpp"
#include "Kyoto/Graphics/IGraphicsContext.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "nvn/nvn.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

// The names of the fields are guesses.
struct SGraphicsContextResolution {
  inline SGraphicsContextResolution(const CVector2i& full, const CVector2i& content)
  : mFull(full), mContent(content) {}

  CVector2i mFull;
  CVector2i mContent; // the game's own picture
};
CHECK_SIZEOF(SGraphicsContextResolution, 0x10);

// The console's window, with two pictures that take turns.
class CGraphicsContext_NVN final : public IGraphicsContext {
public:
  CGraphicsContext_NVN(const SGraphicsContextResolution& console,
                       const SGraphicsContextResolution& handheld, uint flags);
  ~CGraphicsContext_NVN() override;
  uint GetCreateFlags() const override;

  const SGraphicsContextResolution& GetResolutionForMode(NHardwareContext::EMode mode) const;
  // These are false when NVN can't.
  bool Resize(CGraphicsDevice_NVN& device, const CVector2i& size);
  bool SetupWindow(CGraphicsDevice_NVN& device, const CVector2i& size, void* window);
  bool AcquireWindow(NVNqueue& queue);
  bool PresentWindow(NVNqueue& queue);
  void Release();
  bool IsSetup() const;

  inline const SGraphicsContextResolution& GetConsoleResolution() const { return mConsole; }
  inline const SGraphicsContextResolution& GetHandheldResolution() const { return mHandheld; }
  inline const rstl::ncrc_ptr< CGraphicsFrameBufferToken_NVN >& GetFrameBuffer() const {
    return mFrameBuffer;
  }
  inline NVNManaged::CWindow& Window() { return *mWindow; }

private:
  SGraphicsContextResolution mConsole;
  SGraphicsContextResolution mHandheld;
  uint mFlags;
  rstl::reserved_vector< rstl::ncrc_ptr< CGraphicsTextureToken_NVN >, 2 > mTextures;
  int mTexture; // the one to draw in, -1 for none
  rstl::ncrc_ptr< CGraphicsFrameBufferToken_NVN > mFrameBuffer;
  rstl::single_ptr< NVNManaged::CWindow > mWindow;
  NVNsync mSync;
  bool mHasSync;
};
CHECK_SIZEOF(CGraphicsContext_NVN, 0xc0);
