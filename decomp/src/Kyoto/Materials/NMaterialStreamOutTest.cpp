#include "Kyoto/Materials/NMaterialStreamOutTest.hpp"

#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"

namespace NMaterialStreamOutTest {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0x05b60865, 0x2aed, 0x4246, 0x9d, 0xa4, 0x7d, 0xcd, 0xb7, 0xe7, 0xbd, 0x45);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

rstl::single_ptr< CMaterialInstanceData > build_instance(EStreamOutTestShaderMode mode) {
  CMaterialInstanceDataBuilder builder;
  builder.AddInt(kMDI_SHID, mode);
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialStreamOutTest
