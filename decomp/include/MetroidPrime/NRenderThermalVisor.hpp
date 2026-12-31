#pragma once

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Graphics/CGraphicsState.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

class CGameRenderCommandState;
class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;
class CGraphicsTextureToken;
class CMaterialInstance;
class CModelFlagsMPT;
class CScene;
class CSceneRenderContext;
class CSceneRenderQuery;
class ISceneNodeHandle;
struct SModelThermalParams;

// The picture through the Thermal Visor.
namespace NRenderThermalVisor {
typedef rstl::vector< rstl::rc_ptr< ISceneNodeHandle >, rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(7) > >
    TInstances; // the name is a guess

// Where the materials of the visor have their data.
namespace NMaterialThermalBlendPassCold {
EMaterialDataId get_static_texture_data_id();
EMaterialDataId get_static_params_data_id();
} // namespace NMaterialThermalBlendPassCold

namespace NMaterialThermalBlendPassHot {
EMaterialDataId get_cold_color_id();
EMaterialDataId get_hot_params_data_id();
} // namespace NMaterialThermalBlendPassHot

namespace NMaterialThermalBlendPassUpscale {
EMaterialDataId get_upscale_params_id();
int get_inv_scan_line_interval_channel();
} // namespace NMaterialThermalBlendPassUpscale

namespace NMaterialModelThermalOverride {
EMaterialDataId get_clip_plane_id();
} // namespace NMaterialModelThermalOverride

// What it is drawn with, for whoever keeps it.
class IData {
public:
  virtual ~IData() {}
};

// Lives as long as something is drawn with it. The names are guesses.
struct SModelOverrideMtrlData {
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialColorData > > mHeat;
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialColorData > > mClipPlane;
};
CHECK_SIZEOF(SModelOverrideMtrlData, 0x88);

struct SVFXOverrideMtrlData {
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialColorData > > mColor;
  rstl::optional_object< TMaterialInstanceData_TypedSingle< CMaterialColorData > > mHeat;
};
CHECK_SIZEOF(SVFXOverrideMtrlData, 0x88);

const rstl::ncrc_ptr< CGraphicsTextureToken >& get_thermal_noise_texture();
rstl::single_ptr< NRenderThermalVisor::IData > create_render_data(); // null when the player's files have none
// Gives what the scene is to be drawn in: coarse at first, while the visor comes up.
rstl::ncrc_ptr< CGraphicsFrameBufferToken > init_frame(const rstl::ncrc_ptr< CGraphicsFrameBufferToken >& target,
                                                       float time, float coldScale, IData& data);
void init_render_context(CSceneRenderContext& renderContext, const IData& data);
void init_render_query_for_cold_pass(CSceneRenderQuery& query);
void init_render_query_for_hot_pass(CSceneRenderQuery& query);

CVector4f build_thermal_params(float heat, float bias, float inverseExposure, const IData& data);
CGraphicsState build_thermal_graphics_state(const CModelFlagsMPT& flags);
void append_scene_thermal_mtrl_data(CMaterialInstance& instance, CMaterialInstance& fallback,
                                    SModelOverrideMtrlData& data, const SModelThermalParams& params,
                                    const CScene& scene, const CSceneRenderContext& renderContext);
void append_model_override_and_fallback_mtrl(CMaterialInstance& instance, CMaterialInstance& fallback,
                                             SModelOverrideMtrlData& data, float heat, float bias,
                                             float inverseExposure, const rstl::optional_object< CVector4f >& clipPlane,
                                             const IData& thermal);
void append_model_fallback_mtrl(CMaterialInstance& fallback, SModelOverrideMtrlData& data, float heat, float bias,
                                float inverseExposure, const rstl::optional_object< CVector4f >& clipPlane,
                                const IData& thermal);
void append_vfx_mtrl(CMaterialInstance& instance, SVFXOverrideMtrlData& data, float heat, float inverseExposure,
                     const IData& thermal);

// First what is cold, then what is hot, then the whole in the size of the screen.
void thermal_blend_cold(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                        IData& data);
void thermal_blend_hot(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                       IData& data);
void thermal_blend_upscale(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           IData& data);

void queue_render_thermal_instances(CGameRenderCommandState& state, TInstances&& instances,
                                    const SModelThermalParams& params, const CModelFlagsMPT& flags);
} // namespace NRenderThermalVisor
