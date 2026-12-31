#pragma once

#include "Kyoto/Graphics/CGraphicsPoolAllocator.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "nvn/nvn.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

// Keeps what is no longer needed until the graphics card is done with the frames that use it.
class CFrameDelayedKiller_NVN {
public:
  static void Initialize(CGraphicsDevice_NVN& device, NVNqueue& queue);
  static void Shutdown(NVNqueue& queue);
  static bool IsInitialized();
  static void InitializeFrame();
  static void FinalizeFrame(NVNqueue& queue);
  static void StallAndFlushAllAllocations(NVNqueue& queue);

  static void AddTextureDescriptors(const uint* ids, uint count);
  static void AddSamplerDescriptors(const uint* ids, uint count);
  static void AddBuffer(rstl::single_ptr< NVNManaged::CBuffer >&& buffer);
  static void AddTexture(rstl::single_ptr< NVNManaged::CTexture >&& texture);
  static void AddSampler(rstl::single_ptr< NVNManaged::CSampler >&& sampler);
  static void AddProgram(rstl::single_ptr< NVNManaged::CProgram >&& program);
  static void AddWindow(rstl::single_ptr< NVNManaged::CWindow >&& window);
  static void AddBuffer(const rstl::ncrc_ptr< NVNManaged::CBuffer >& buffer);
  static void AddPoolAlloc(const rstl::ncrc_ptr< IGraphicsPoolAlloc >& memory);
};
