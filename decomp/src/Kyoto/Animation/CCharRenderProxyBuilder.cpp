#include "Kyoto/Animation/CCharRenderProxyBuilder.hpp"

#include "Kyoto/CObjectId.hpp"

ICharRenderProxyBuilder::~ICharRenderProxyBuilder() {}

CCharRenderProxyBuilder::CCharRenderProxyBuilder(const CModelLightingData& lighting,
                                                 const NBakedLighting::SAtlasLookup& atlas,
                                                 NModelSceneNode::TFlags flags, const char* name)
: mLighting(lighting), mAtlas(atlas), mFlags(flags), mName(name) {}

ICharRenderProxyBuilder::TNodePtr CCharRenderProxyBuilder::Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                 IObjectStore& store, const CObjectId& model,
                                                                 const CObjectId& area, const CTransform4f& xf,
                                                                 bool active) const {
  const CModelSceneNodeCreateData data(CRenderSceneNodeCreateData(mName != nullptr ? mName : "RenderProxyDefaultName"),
                                       &store, model, area, mLighting, mAtlas, SRenderMaterialOverrideData(),
                                       SRenderDepthBiasOverrideData(), mFlags, 0.f, uint(-1));
  TNodePtr node = BuildNode(scene, data, xf, active);
  if (node.get() != nullptr) {
    node->Set90(2, mLighting.Has(1));
    node->Set90(1, mLighting.Has(2));
  }
  return node;
}

ICharRenderProxyBuilder::TNodePtr CCharRenderProxyBuilder::BuildNode(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                                     const CModelSceneNodeCreateData& data,
                                                                     const CTransform4f& xf, bool active) const {
  return TNodePtr(CSkinnedModelSceneNodeProxy::Build(scene, data, xf, active, CSkinnedModelSceneNodeProxy::kST_Unknown1,
                                                     NSkinnedModelSceneNode::ERenderBoundsSpace(1)));
}
