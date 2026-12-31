#include "Kyoto/Graphics/SBuildShaderParams.hpp"

#include "Kyoto/Materials/NMaterialFormat.hpp"

SBuildShaderParams::SBuildShaderParams()
: mMaterialId(skInvalidMaterialId)
, mIdentifier(EMaterialTechnique(-1), NMaterialUtil::CPermutation())
, mVertexPart(nullptr)
, mGeometryPart(nullptr)
, mFragmentPart(nullptr)
, mComputePart(nullptr)
, mAdditionalData(nullptr)
, x90_(true) {}
