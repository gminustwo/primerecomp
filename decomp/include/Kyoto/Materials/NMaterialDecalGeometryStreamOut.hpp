#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/MaterialModes.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NMaterialDecalGeometryStreamOut {
// What the shader gets. The names of the fields are guesses.
struct SDecalStreamOutParams {
  SDecalStreamOutParams();

  CVector4f x0_;
  CVector4f mPlanes[6];
  CVector4f mBasePlane;
  CVector4f mOrigin;
  CVector4f mAxisU;
  CVector4f mAxisV;
  float mNormalThreshold; // a cosine
};
CHECK_SIZEOF(SDecalStreamOutParams, 0xb4);

const SMaterialFunctionDesc& get_function_desc();
EMaterialDataId get_mode_id();
EMaterialDataId get_params_id();
EMaterialDataId get_storage_buffer_id();
rstl::single_ptr< CMaterialInstanceData > build_instance(EDecalGeometryStreamOutMode mode);
// Null when the material has none.
SDecalStreamOutParams* params(CMaterialInstanceData& material);

} // namespace NMaterialDecalGeometryStreamOut
