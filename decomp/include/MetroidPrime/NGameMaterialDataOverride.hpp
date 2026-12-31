#pragma once

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

class CGameObjectComponent;
struct SLdrDepthBiasOverride;
struct SLdrMaterialDataOverride;
struct SRenderDepthBiasOverrideData;
struct SRenderMaterialOverrideData;

// What the script changes about a model's materials.
namespace NGameMaterialDataOverride {
void make_render_material_override_data(const CGameObjectComponent& component, SRenderMaterialOverrideData* result,
                                        const TSLdrVector< SLdrMaterialDataOverride >& overrides);
} // namespace NGameMaterialDataOverride

namespace NGameDepthBiasOverrideData {
void make_depth_bias_override_data(const CGameObjectComponent& component, SRenderDepthBiasOverrideData* result,
                                   const SLdrDepthBiasOverride& depthBias);
} // namespace NGameDepthBiasOverrideData
