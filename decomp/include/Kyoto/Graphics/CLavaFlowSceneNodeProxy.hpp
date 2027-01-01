#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class IObjectStore;

// What the scene is told about flowing lava. The names of the numbers aren't known, and those of the rest are guesses.
class CLavaFlowSceneNodeCreateData {
public:
  CLavaFlowSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore* store, const CObjectId& areaId,
                               const CObjectId& model, const CObjectId& patternMap, const CObjectId& flowMap,
                               const CObjectId& gradientMap, const CObjectId& temperatureMap, float f1, float f2,
                               float f3, float f4, float f5, float f6);

  CRenderSceneNodeCreateData mBase;
  IObjectStore* mStore;
  CObjectId mAreaId;
  CObjectId mModel;
  CObjectId mPatternMap;
  CObjectId mFlowMap;
  CObjectId mGradientMap;
  CObjectId mTemperatureMap;
  float mPeriod;
  float x74_;
  float x78_;
  float x7c_;
  float x80_;
  float x84_;
};
CHECK_SIZEOF(CLavaFlowSceneNodeCreateData, 0x88);

// What the game's side leaves for the node.
class CLavaFlowSceneNodeData : public CRenderSceneNodeData {
public:
  CLavaFlowSceneNodeData();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

  float mGradientMin;
  float mGradientMax;
};
CHECK_SIZEOF(CLavaFlowSceneNodeData, 0x48);

// Flowing lava, for the game's side.
class CLavaFlowSceneNodeProxy : public CRenderSceneNodeProxy {
public:
  static CLavaFlowSceneNodeProxy* Build(const rstl::ncrc_ptr< CSceneProxy >& scene,
                                        const CLavaFlowSceneNodeCreateData& data, const CTransform4f& xf, bool active);
  CLavaFlowSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene,
                          const rstl::auto_ptr< ISceneNodeBuilder >& builder,
                          const rstl::ncrc_ptr< CLavaFlowSceneNodeData >& data, const CTransform4f& xf, bool active);
  ~CLavaFlowSceneNodeProxy() override;
  void PushTransferData() override;

  void SetGradientMinMax(float min, float max);

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(6), nullptr);
  }

private:
  float mGradientMin;
  float mGradientMax;
};
CHECK_SIZEOF(CLavaFlowSceneNodeProxy, 0xa0);
