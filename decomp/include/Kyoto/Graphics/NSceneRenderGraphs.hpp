#pragma once

#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/NRenderUtil.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "types.h"

class CScene;

namespace NSceneRenderGraphs {

// Gives everything drawn a color, for as long as it lives.
class CScopedColorMaterialOverride : public TMaterialInstanceData_TypedSingle< CMaterialColorData > {
public:
  inline CScopedColorMaterialOverride(CSceneRenderContext& context, EMaterialDataId id, const CColor4f& color);

private:
  NRenderUtil::CScopedContextOverride mOverride;
};
CHECK_SIZEOF(CScopedColorMaterialOverride, 0x260);

// The point from which the shaders work out how far the next level of detail is.
class CScopedLodCollapseReferencePointMaterialOverride : public CScopedColorMaterialOverride {
public:
  inline CScopedLodCollapseReferencePointMaterialOverride(CSceneRenderContext& context, const CScene& scene);
};
CHECK_SIZEOF(CScopedLodCollapseReferencePointMaterialOverride, 0x260);

// What a pass is drawn with. The names of the fields are guesses.
class SContext {
public:
  SContext(const CScene& scene, CSceneRenderContext& renderContext, EMaterialTechnique technique, EMaterialPass pass);

private:
  CSceneRenderContext::CScopedMaterialPass mPass;
  CScopedLodCollapseReferencePointMaterialOverride mReferencePoint;
};
CHECK_SIZEOF(SContext, 0x270);

} // namespace NSceneRenderGraphs
