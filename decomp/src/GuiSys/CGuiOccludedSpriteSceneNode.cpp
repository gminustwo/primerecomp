#include "GuiSys/CGuiOccludedSpriteSceneNode.hpp"

#include "Kyoto/Graphics/CSceneRenderBins.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/NHardwareOcclusion.hpp"
#include "Kyoto/Math/CAABox.hpp"

static inline NHardwareOcclusion::TContextId query_id(const TUniqueId& id) {
  const NHardwareOcclusion::TContextId result = {id.GetRaw()};
  return result;
}

CGuiOccludedSpriteSceneNode::CGuiOccludedSpriteSceneNode(TNodeId id,
                                                         const CGuiOccludedSpriteSceneNodeCreateData& createData,
                                                         const rstl::ncrc_ptr< CGuiOccludedSpriteSceneNodeData >& data)
: CRenderSceneNode(id, createData, data) {
  mInstances.reserve(createData.mMaxInstances);
  mPrevious.reserve(createData.mMaxInstances);
}

CGuiOccludedSpriteSceneNode::~CGuiOccludedSpriteSceneNode() {}

void CGuiOccludedSpriteSceneNode::PullTransferData(CScene& scene) {
  CRenderSceneNode::PullTransferData(scene);
  if (!mActive) {
    return;
  }
  CGuiOccludedSpriteSceneNodeData& data = static_cast< CGuiOccludedSpriteSceneNodeData& >(*mData);
  mInstances.swap(data.mInstances);
  data.mInstances.swap(mPrevious);
}

void CGuiOccludedSpriteSceneNode::PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                                const CSceneRenderContext& renderContext,
                                                                CSceneRenderBins& bins) {
  const NHardwareOcclusion::CQueryStore* queries = renderContext.mOcclusionQueries;
  if (queries == nullptr) {
    return;
  }
  for (NGuiOccludedSprite::SOcclusionInstance& instance : mPrevious) {
    if (!instance.mVisible) {
      const rstl::optional_object< ulong > samples =
          queries->GetLatestResult(query_id(instance.mId));
      instance.mVisible = samples.valid() && *samples != 0;
    }
  }
  for (const NGuiOccludedSprite::SOcclusionInstance& instance : mInstances) {
    if (!instance.mVisible) {
      bins.AddHardwareOcclusionQuery(NHardwareOcclusion::SQueryInfo(
          instance.mPosition, instance.mSize, query_id(instance.mId),
          NHardwareOcclusion::TQueryFlags(1 << NHardwareOcclusion::kQF_DepthTest)));
    }
  }
}

const CAABox& CGuiOccludedSpriteSceneNode::GetBounds() const { return CAABox::skInvertedBox; }

const CTransform4f& CGuiOccludedSpriteSceneNode::GetTransform() const { return CTransform4f::skIdentity; }
