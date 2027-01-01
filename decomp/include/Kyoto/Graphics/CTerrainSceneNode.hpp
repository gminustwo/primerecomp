#pragma once

#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CTerrainSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Terrain/CClipMapAlignment.hpp"
#include "Kyoto/Terrain/CTerrainChannelBuffer.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsTextureToken;
class CMaterialInstanceData;
class CTerrainClutterRenderer;
class CTerrainMaterialData;
class CTerrainMesh;
class CTerrainProjectRuntime;
namespace NRenderDecal {
class CDecalForwardRenderCommand;
}

// The terrain. The names of the fields are guesses.
class CTerrainSceneNode : public CRenderSceneNode {
public:
  CTerrainSceneNode(CScene& scene, TNodeId id, const CTerrainSceneNodeCreateData& createData,
                    const rstl::ncrc_ptr< CTerrainSceneNodeData >& data);
  ~CTerrainSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void RemovedFromScene(CScene& scene) override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext,
                                     const SSceneRenderSortEntry& entry) const override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                              const SSceneRenderSortEntry& entry) const override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  // Has the graphics card put what grows on the ground.
  void PrepareClutterRenderData(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);

private:
  void BuildClipMapTextures(const CTerrainProjectRuntime& runtime, int levelCount, int tileDim);
  void BuildTerrainMaterials(const STerrainMaterialCreateData& createData);
  void RenderDecalCustom(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                         const NRenderDecal::CDecalForwardRenderCommand& command) const;

  rstl::single_ptr< CTerrainClutterRenderer > mClutterRenderer;
  CClipMapAlignment mClipMap;
  int mLevelCount;
  int mHeightMapDim;
  int mActiveLOD;
  float mElemDistance;
  float mElevationMid;
  float mElevationRange;
  float mHalfDimension;
  float mImageryScale;
  CFrustumPlanes mFrustum;
  rstl::ncrc_ptr< CMaterialInstanceData > mStaticMaterial;
  rstl::ncrc_ptr< CMaterialInstanceData > mSplatMaterial;
  rstl::ncrc_ptr< CMaterialInstanceData > mCommonMaterial;
  CTerrainMaterialData* mTerrainData; // the common material's
  rstl::reserved_vector< rstl::ncrc_ptr< CGraphicsTextureToken >, 5 > mTextures; // for each channel
  CAABox mBounds;
  rstl::single_ptr< CTerrainMesh > mMesh;
  CTransform4f mTransform;
  rstl::vector< CVector4f > mToroidalUVs; // for each level
  rstl::rc_ptr< TTerrainChannelBuffers > mChannelBuffers;
  TDrawFlags mDrawFlags;
};
CHECK_SIZEOF(CTerrainSceneNode, 0x270);
