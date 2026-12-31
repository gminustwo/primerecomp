#pragma once

#include "Kyoto/Materials/CClusteredLightingMaterialData.hpp"
#include "rstl/auto_ptr.hpp"

class CClusteredData;
class CTransform4f;

namespace NClusteredLighting {
rstl::auto_ptr< CClusteredLightingMaterialData > build_clustered_light_material_data(const CClusteredData& data,
                                                                                     const CTransform4f& worldToView);
} // namespace NClusteredLighting
