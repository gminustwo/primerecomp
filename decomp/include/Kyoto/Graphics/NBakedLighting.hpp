#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CBakedLightingProbeTexture;
class CGraphicsDeviceContext;
class CResourceLoaderManager;
class CGraphicsStorageBufferToken;
class CToken;
class CVector4f;
class IBakedLightingProbeStorage;

namespace NBakedLighting {
void register_resource_loaders(CResourceLoaderManager* manager);
CObjectTag build_reflection_probe_tag(const CObjectId& id, const CObjectId& owner);
CObjectTag build_light_probe_tag(const CObjectId& id, const CObjectId& owner);
rstl::single_ptr< IBakedLightingProbeStorage > build_light_probe_storage(const CToken& probes);
// What each copy needs to find its light: the function writes it.
void register_baked_lighting_texture_instancing_components(NRenderInstanced::CInstancingRegistration& registration,
                                                           NRenderInstanced::SInstancingSlot& slot,
                                                           NRenderInstanced::FSerialize function,
                                                           const void* context);
void register_baked_lighting_probes_instancing_components(NRenderInstanced::CInstancingRegistration& registration,
                                                          NRenderInstanced::SInstancingSlot& slot,
                                                          NRenderInstanced::FSerialize function,
                                                          const void* context);
// Has the graphics card write the light at each place, as SProbeNonlinearGPU.
void write_probe_storage_buffer_from_probe_texture(CGraphicsDeviceContext& context,
                                                   const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer,
                                                   const rstl::memory_array< const CVector4f >& positions,
                                                   const CBakedLightingProbeTexture& probes);
} // namespace NBakedLighting
