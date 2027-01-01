#include "Kyoto/Materials/NMaterialDecalTrace.hpp"

#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"

namespace NMaterialDecalTrace {

const SMaterialFunctionDesc& get_function_desc() {
  static constexpr CGuid skTypeId(0xc8020550, 0x47b0, 0x4611, 0xbc, 0x15, 0x1b, 0xd5, 0x0a, 0x96, 0xcf, 0xff);
  static const SStaticMaterialFunctionDesc skDesc(skTypeId);
  return skDesc;
}

rstl::single_ptr< CMaterialInstanceData > build_instance() {
  CMaterialInstanceDataBuilder builder;
  return builder.Finalize(get_function_desc().mTypeId, TMaterialFlags());
}

} // namespace NMaterialDecalTrace
