#include "Kyoto/Graphics/NSceneRenderGraphs.hpp"

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderGraph.hpp"

namespace NSceneRenderGraphs {
inline CScopedColorMaterialOverride::CScopedColorMaterialOverride(CSceneRenderContext& context, EMaterialDataId id,
                                                                  const CColor4f& color)
: TMaterialInstanceData_TypedSingle(skUnknownMaterialId, TMaterialFlags(), CMaterialColorData(id, color))
, mOverride(context, this, NRenderUtil::CScopedContextOverride::kOM_Before) {}

inline CScopedLodCollapseReferencePointMaterialOverride::CScopedLodCollapseReferencePointMaterialOverride(
    CSceneRenderContext& context, const CScene& scene)
: CScopedColorMaterialOverride(
      context, kMDI_LODP, CColor4f::FromVector3f(scene.GetCullCamera()->GetCameraToWorld().GetTranslation(), 1.0f)) {}

SContext::SContext(const CScene& scene, CSceneRenderContext& renderContext, EMaterialTechnique technique,
                   EMaterialPass pass)
: mPass(renderContext, technique, pass), mReferencePoint(renderContext, scene) {}
} // namespace NSceneRenderGraphs

CSceneRenderGraphData::CSceneRenderGraphData()
: mScene(nullptr)
, mContext(nullptr)
, mRenderContext(nullptr)
, mPass(EMaterialPass(-1))
, mTechnique(EMaterialTechnique(-1))
, mCustom(nullptr) {}

CSceneRenderGraphData::CSceneRenderGraphData(const CScene* scene, CGraphicsDeviceContext* context,
                                             CSceneRenderContext* renderContext, EMaterialPass pass,
                                             EMaterialTechnique technique, NScene::SRenderUnsortedCustom* custom)
: mScene(scene)
, mContext(context)
, mRenderContext(renderContext)
, mPass(pass)
, mTechnique(technique)
, mCustom(custom) {}
