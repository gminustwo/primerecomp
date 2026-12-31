#include "Kyoto/Materials/NMaterialCharacter.hpp"

namespace NMaterialCharacter {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x1d152d8e, 0x5a4f, 0x4ec9, 0xb8, 0x50, 0x86, 0xce, 0x9d, 0x57, 0xb8, 0x16);
  static const SDynamicMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

bool is_character_material(const CGuid& type) { return type == get_function_desc().mTypeId; }

} // namespace NMaterialCharacter
