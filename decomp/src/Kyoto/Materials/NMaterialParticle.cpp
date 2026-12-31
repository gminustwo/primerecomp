#include "Kyoto/Materials/NMaterialParticle.hpp"

namespace NMaterialParticle {

const SMaterialFunctionDesc& get_swoosh_function_desc() {
  static constexpr CGuid skTypeId(0x87d528d1, 0x6973, 0x4891, 0x8c, 0x56, 0x40, 0x0d, 0xd9, 0x0b, 0x0c, 0xe0);
  static const SDynamicMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

const SMaterialFunctionDesc& get_sprite_function_desc() {
  static constexpr CGuid skTypeId(0xe17164c6, 0x4e80, 0x4ff5, 0x87, 0xcb, 0x14, 0x41, 0x22, 0x29, 0x1e, 0xcf);
  static const SDynamicMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

const SMaterialFunctionDesc& get_vecsprite_function_desc() {
  static constexpr CGuid skTypeId(0xa7b1fece, 0xe900, 0x4ea4, 0x9c, 0xd7, 0xbe, 0xc4, 0xe7, 0xe5, 0x5f, 0x45);
  static const SDynamicMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

const SMaterialFunctionDesc& get_quad_function_desc() {
  static constexpr CGuid skTypeId(0x6ad6b381, 0xa9ec, 0x469d, 0x80, 0xa7, 0xfe, 0xdb, 0x03, 0x4b, 0xb6, 0xb0);
  static const SDynamicMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

bool is_particle_material(const CGuid& type) {
  return type == get_swoosh_function_desc().mTypeId || type == get_sprite_function_desc().mTypeId ||
         type == get_vecsprite_function_desc().mTypeId || type == get_quad_function_desc().mTypeId;
}

rstl::memory_array< const CGuid > get_particle_mtrl_type_ids() {
  static const std::initializer_list< CGuid > skTypeIds = {
      get_swoosh_function_desc().mTypeId,
      get_sprite_function_desc().mTypeId,
      get_vecsprite_function_desc().mTypeId,
      get_quad_function_desc().mTypeId,
  };
  return rstl::memory_array< const CGuid >(skTypeIds.begin(), int(skTypeIds.size()));
}

// The meaning of the flags isn't known.
uint build_feature_flags_from_4CCs(const rstl::vector< CFourCC >& codes) {
  uint flags = 0;
  for (const CFourCC& code : codes) {
    if (code == CFourCC('P', 'R', 'O', 'T')) {
      flags |= 2;
    } else if (code == CFourCC('A', 'E', 'R', 'O')) {
      flags |= 4;
    } else if (code == CFourCC('P', 'F', 'N', 'M')) {
      flags |= 1;
    }
  }
  return flags;
}

SParticleDebugParams::SParticleDebugParams() { *reinterpret_cast< CVector4f* >(this) = CVector4f::skZeroVector; }

void setup_for_debug_fill(SParticleDebugParams& params, float value) {
  params.mMode = 1;
  params.mValue = value;
}

EMaterialDataId get_debug_control_data_id() { return kMDI_VFXD; }
EMaterialDataId get_particle_orientation_data_id() { return kMDI_PMOD; }

} // namespace NMaterialParticle
