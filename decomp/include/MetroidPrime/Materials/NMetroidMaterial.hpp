#pragma once

#include "Kyoto/Materials/NGraphicsMaterial.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NMaterialUtil {
struct SFeatureDefinitionEntry;
}

// What Prime's own materials add to the renderer's. MPT is how the game calls itself.
namespace NMetroidMaterial {

void AddRendererMPTMaterialTechniqueOverrides();
void AddRendererMPTMaterialFunctionDescs(NGraphicsMaterial::TDescriptions& descriptions);
void AddRendererMPTFeatureDefinitions(rstl::vector< NMaterialUtil::SFeatureDefinitionEntry >& entries);

} // namespace NMetroidMaterial
