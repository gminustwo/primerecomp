#pragma once

#include "Kyoto/Basics/NHardwareContext.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGraphicsContext_NVN;
class CGraphicsDevice_NVN;
class CGraphicsFrameBufferToken;
class CGraphicsTextureToken;
class CScalableRenderTargetTexture;

// The pictures that the frames are drawn in.
namespace NRenderTargets {

void initialize(const CGraphicsContext_NVN& context);
void shutdown();
// They are made for the first user, and gone after the last.
void add_ref(const CGraphicsContext_NVN& context);
void dec_ref(const CGraphicsContext_NVN& context);
void set_hardware_mode(const CGraphicsContext_NVN& context, CGraphicsDevice_NVN& device,
                       NHardwareContext::EMode mode);

// What goes to the screen, and what the world is drawn in.
rstl::ncrc_ptr< CGraphicsFrameBufferToken > get_main_frame_buffer();
rstl::ncrc_ptr< CGraphicsFrameBufferToken > get_content_frame_buffer();

// Pictures for a while, from a store. The fields' names are guesses.
enum EAllocResidence : uchar { kAR_0, kAR_1 };

struct SAllocDim {
  SAllocDim(uint width, uint height, uint mipCount);
  static SAllocDim FullResolution(uint mipCount);
  static SAllocDim QuarterResolution(uint mipCount);

  uint mWidth;
  uint mHeight;
  uint mMipCount;
};

struct SAllocRequest {
  SAllocRequest(const SAllocDim& maximum, const SAllocDim& size, ETextureFormat format, ETextureFilter filter,
                EAllocResidence residence);

  SAllocDim mMaximum;
  SAllocDim mSize;
  ETextureFormat mFormat;
  ETextureFilter mFilter;
  EAllocResidence mResidence;
};
CHECK_SIZEOF(SAllocRequest, 0x24);

void initialize_render_target_allocator();
void shutdown_render_target_allocator();
void finalize_frame();
rstl::ncrc_ptr< CGraphicsTextureToken > alloc_target_texture_2D(const SAllocRequest& request);
bool alloc_target_texture_2D_batched(const SAllocRequest* requests, uint count,
                                     rstl::ncrc_ptr< CGraphicsTextureToken >* textures);
void get_volumetric_fog_textures(rstl::ncrc_ptr< CScalableRenderTargetTexture >& cells,
                                 rstl::ncrc_ptr< CScalableRenderTargetTexture >& volume,
                                 rstl::ncrc_ptr< CGraphicsTextureToken >& texture);

// Clouds of values from 0 to 0xff.
void generate_perlin_noise(uint width, uint height, uint depth, float scale, rstl::memory_array< uchar > out);
rstl::ncrc_ptr< CGraphicsTextureToken > build_perlin_3D_texture(uint width, uint height, uint depth);

} // namespace NRenderTargets
