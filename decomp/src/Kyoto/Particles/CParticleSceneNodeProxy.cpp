#include "Kyoto/Particles/CParticleSceneNodes.hpp"

#include "Kyoto/Graphics/CTemplatedSceneNodeBuilders.hpp"
#include "Kyoto/Particles/CParticleSceneNode.hpp"
#include "rstl/auto_ptr.hpp"

NParticleSceneNode::CVisibilityQueryDesc::CVisibilityQueryDesc(float a, float b) : x0_(a), x4_(b) {}

CParticleSceneNodeCreateData::CParticleSceneNodeCreateData(const CRenderSceneNodeCreateData& data,
                                                           const TLockedToken< CParticleDescription >& description,
                                                           const CModelLightingData& lighting,
                                                           NParticleSceneNode::TCreateFlags flags)
: mBase(data), mDescription(description), mLighting(lighting), mFlags(flags) {}

CParticleSceneNodeData::CParticleSceneNodeData() : mVisibility(1.f) {}

CParticleSceneNodeData::~CParticleSceneNodeData() {}

CParticleSceneNodeProxy* CParticleSceneNodeProxy::Build(const CParticleSceneNodeCreateData& data,
                                                        const rstl::ncrc_ptr< CSceneProxy >& scene, bool active) {
  typedef CTemplatedRenderSceneNodeBuilder< CParticleSceneNode, CParticleSceneNodeCreateData, CParticleSceneNodeData >
      TBuilder;
  const rstl::ncrc_ptr< CParticleSceneNodeData > shared = rstl::allocate_ncrc_ptr< CParticleSceneNodeData >(
      rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(15) >());
  const rstl::auto_ptr< ISceneNodeBuilder > builder(new TBuilder(data, shared));
  return new CParticleSceneNodeProxy(scene, builder, data, shared, active);
}

CParticleSceneNodeProxy::~CParticleSceneNodeProxy() { OnDelete(); }

CParticleSceneNodeProxy::CParticleSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                                 const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                                                 const CParticleSceneNodeCreateData& createData,
                                                 const rstl::ncrc_ptr< CParticleSceneNodeData >& data, bool active)
: CRenderSceneNodeProxy(scene, builder, data, CTransform4f::skIdentity, active), mVisibility(1.f) {
  if (createData.mFlags.Has(NParticleSceneNode::kCF_Grouped)) {
    Set92(100);
  }
}

void CParticleSceneNodeProxy::PushTransferData() {
  CRenderSceneNodeProxy::PushTransferData();
  if (IsActive()) {
    CParticleSceneNodeData& data = static_cast< CParticleSceneNodeData& >(*GetSharedData());
    if (mState.get() != nullptr) {
      data.mState.take(mState);
    }
    mVisibility = data.mVisibility;
  }
}

void CParticleSceneNodeProxy::SetDynamicRenderState(CParticleDynamicRenderState* state) { mState.assign(state); }

CParticleDrawParams::CParticleDrawParams() : mBlendMode(EBlendMode(-1)) {}
