#pragma once

#include "Kyoto/Graphics/NMultiSample.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Materials/NMaterialVariableRateShading.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CGraphicsTextureToken;
class CMaterialInstanceData;
class CRenderTargetStack;

namespace NRenderDebugDefaults {
enum EVariableRateShadingContent : int;
}

// Shades fewer points than the picture has: the scene is drawn at a quarter of its size with four samples a point.
namespace NVariableRateShading {
class CVariableRateData;

enum EShadingMode : uchar { kSM_Quarter, kSM_Full }; // the names are guesses

// What a job keeps for it.
struct SData {
  SData();
  ~SData();

  ulong mData[5]; // a CVariableRateData. The name is a guess
};
CHECK_SIZEOF(SData, 0x28);

CVariableRateData& internal_data(SData& data);
const CVariableRateData& get_internal_data(const SData& data);
bool is_initialized(const CVariableRateData& data);
void init(SData& data);
void shutdown(SData& data);
rstl::ncrc_ptr< CGraphicsTextureToken > build_vrs_buffer_for_render_target(uint width, uint height,
                                                                           ETextureFormat format,
                                                                           EMultiSample multiSample,
                                                                           ETextureFilter filter, ETextureWrap wrap);
void init_vrs_material(CMaterialInstanceData& material, NMaterialVariableRateShading::EMode mode,
                       const rstl::ncrc_ptr< CGraphicsTextureToken >& color,
                       const rstl::ncrc_ptr< CGraphicsTextureToken >& depth);
void bind_target_copy_state(CGraphicsDeviceContext& context);

bool get_is_enabled();
void set_is_enabled(bool enabled);
EShadingMode set_shading_mode(CGraphicsDeviceContext& context, EShadingMode mode); // gives the last one
void set_msaa_grid_enabled(CGraphicsDeviceContext& context, bool enabled);
void full_to_vrs_buffer(SData& data, CGraphicsDeviceContext& context,
                        const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& source);
void vrs_to_buffer(SData& data, CGraphicsDeviceContext& context,
                   const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target, NMaterialVariableRateShading::EMode mode);
void vrs_to_full_buffer(SData& data, CGraphicsDeviceContext& context,
                        const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target);

uchar get_support_tier(); // 0: the graphics card has none of it
bool is_vrs_buffer(const CGraphicsFrameBufferToken& frameBuffer);
CVector2i get_effective_resolution(const CGraphicsFrameBufferToken& frameBuffer);
void resolve_depth_full_res(SData& data, CGraphicsDeviceContext& context, rstl::ncrc_ptr< CGraphicsTextureToken >* out);
void resolve_color_quarter_res(SData& data, CGraphicsDeviceContext& context,
                               rstl::ncrc_ptr< CGraphicsTextureToken >* out);
void init_for_frame(SData& data, CGraphicsDeviceContext& context,
                    const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target, bool copy,
                    rstl::ncrc_ptr< CGraphicsFrameBufferToken >* out);
void finalize_for_frame(SData& data, CGraphicsDeviceContext& context,
                        const rstl::ncrc_ptr< CGraphicsFrameBufferToken >* target);
void init_frame_for_content_option(SData& data, CGraphicsDeviceContext& context, CRenderTargetStack& targets,
                                   NRenderDebugDefaults::EVariableRateShadingContent content);
void finalize_frame_and_pop_rt_stack(SData& data, CGraphicsDeviceContext& context, CRenderTargetStack& targets);

// Shades fewer points than the picture has for as long as it lives. The names of the fields are guesses.
class CScopedShadingMode {
public:
  CScopedShadingMode(CGraphicsDeviceContext& context, EShadingMode mode);
  ~CScopedShadingMode();

private:
  CGraphicsDeviceContext* mContext;
  EShadingMode mPrevious;
};
CHECK_SIZEOF(CScopedShadingMode, 0x10);
} // namespace NVariableRateShading
