#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CProjectedSimpleShadowReceiverSceneNodeData;
class IObjectStore;
class ISceneNodeHandle;

// Something that throws a plain shadow on the receiver. The names of the fields are guesses.
struct SProjectedSimpleShadowCasterData {
  SProjectedSimpleShadowCasterData();

  rstl::ncrc_ptr< ISceneNodeHandle > mShadow; // a node with the shadow's picture
  CAABox mShadowBounds;
  CAABox mVisibleBounds; // nothing outside of it is drawn
  float mOpacityMax;
  SLightDistanceAttenuation mOpacityAttenuation;
  float mSizeScaleMin;
  SLightDistanceAttenuation mSizeScaleAttenuation;
};
CHECK_SIZEOF(SProjectedSimpleShadowCasterData, 0x90);
CHECK_OFFSETOF(SProjectedSimpleShadowCasterData, mOpacityMax, 0x40);

// The names of the fields are guesses.
class CProjectedSimpleShadowReceiverSceneNodeCreateData : public CRenderSceneNodeCreateData {
public:
  CProjectedSimpleShadowReceiverSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore& store,
                                                    const CObjectId& model, const CObjectId& requester,
                                                    const SRenderDepthBiasOverrideData& depthBias);

  IObjectStore* mStore;
  CObjectId mModel;
  CObjectId mRequester;
  SRenderDepthBiasOverrideData mDepthBias;
};
CHECK_SIZEOF(CProjectedSimpleShadowReceiverSceneNodeCreateData, 0x38);

// A model that only shows the shadows on it.
class CProjectedSimpleShadowReceiverSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CProjectedSimpleShadowReceiverSceneNodeProxy*
  Build(const rstl::ncrc_ptr< CSceneProxy >& scene, const CProjectedSimpleShadowReceiverSceneNodeCreateData& data,
        const CTransform4f& xf, bool active);
  CProjectedSimpleShadowReceiverSceneNodeProxy(
      const rstl::ncrc_ptr< CSceneProxy >& scene, const rstl::auto_ptr< ISceneNodeBuilder >& builder,
      const rstl::ncrc_ptr< CProjectedSimpleShadowReceiverSceneNodeData >& data, const CTransform4f& xf, bool active);
  ~CProjectedSimpleShadowReceiverSceneNodeProxy() override;
  void PushTransferData() override;

  void ClearShadowCasters();
  void AddShadowCaster(const SProjectedSimpleShadowCasterData& caster);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  rstl::vector< SProjectedSimpleShadowCasterData > mCasters;
};
CHECK_SIZEOF(CProjectedSimpleShadowReceiverSceneNodeProxy, 0xa8);
