#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NMaterialParticle {

struct SParticleDebugParams {
  SParticleDebugParams();

  // The names are guesses.
  int mMode;
  float mValue;
  float x8_;
  float xc_;
};

const SMaterialFunctionDesc& get_swoosh_function_desc();
const SMaterialFunctionDesc& get_sprite_function_desc();
const SMaterialFunctionDesc& get_vecsprite_function_desc();
const SMaterialFunctionDesc& get_quad_function_desc();
bool is_particle_material(const CGuid& type);
rstl::memory_array< const CGuid > get_particle_mtrl_type_ids();
uint build_feature_flags_from_4CCs(const rstl::vector< CFourCC >& codes);
void setup_for_debug_fill(SParticleDebugParams& params, float value);
EMaterialDataId get_debug_control_data_id();
EMaterialDataId get_particle_orientation_data_id();

} // namespace NMaterialParticle
