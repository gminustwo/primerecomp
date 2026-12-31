#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialStreamOutTest {

const SMaterialFunctionDesc& get_function_desc();
rstl::single_ptr< CMaterialInstanceData > build_instance(EStreamOutTestShaderMode mode);

} // namespace NMaterialStreamOutTest
