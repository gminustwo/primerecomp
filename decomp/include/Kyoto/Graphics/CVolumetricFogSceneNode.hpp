#pragma once

#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Graphics/SVolumetricFogData.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CRenderPass_VolumetricFog;

class CVolumetricFogSceneNodeCreateData : public CRenderSceneNodeCreateData {
public:
  explicit CVolumetricFogSceneNodeCreateData(const char* name);
};
CHECK_SIZEOF(CVolumetricFogSceneNodeCreateData, 0x8);

class CVolumetricFogSceneNodeData final : public CRenderSceneNodeData {
public:
  SVolumetricFogDynamicData mDynamicData;
};
CHECK_SIZEOF(CVolumetricFogSceneNodeData, 0x1a0);

// The fog of a scene. It is drawn once, over everything that isn't transparent; what is transparent is drawn with it.
class CVolumetricFogSceneNode final : public CRenderSceneNode {
public:
  CVolumetricFogSceneNode(CScene& scene, TNodeId id, const CVolumetricFogSceneNodeCreateData& createData,
                          const rstl::ncrc_ptr< CVolumetricFogSceneNodeData >& data);
  ~CVolumetricFogSceneNode() override;

  static CSceneNodeMsg BuildAddRegionMsg(uint handle, const SVolumetricFogCreateState& createState,
                                         const SVolumetricFogRegionState& state);
  static CSceneNodeMsg BuildRemoveRegionMsg(uint handle);
  static CSceneNodeMsg BuildChangeRegionStateMsg(uint handle, const SVolumetricFogRegionState& state);

  void PullTransferData(CScene& scene) override;
  void HandleMsg(CScene& scene, const CSceneNodeMsg& msg) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  uint GetRegionCount() const;

private:
  // The names are guesses.
  SVolumetricFogDynamicData mDynamicData;
  SVolumetricFogRegionData mRegions;
  rstl::single_ptr< CRenderPass_VolumetricFog > mPass;
  rstl::ncrc_ptr< CGraphicsTextureToken > mAttenuation;
};
CHECK_SIZEOF(CVolumetricFogSceneNode, 0x200);
