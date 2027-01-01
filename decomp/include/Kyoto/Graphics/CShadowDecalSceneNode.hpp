#pragma once

#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/SShadowDecalInfo.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/tracked_allocator.hpp"
#include "types.h"

class CShadowDecalSceneNodeCreateData;

// Where the manager keeps the geometry of a shadow's decal. The names of the fields are guesses.
struct SShadowDecalCache {
  SShadowDecalCache(const CVector3f& position, float radius, uint index, uint x14, uint x18);

  CVector3f mPosition;
  float mRadius;
  uint mIndex;
  uint x14_;
  uint x18_;
};
CHECK_SIZEOF(SShadowDecalCache, 0x1c);

class CShadowDecalSceneNodeData : public CContextSceneNodeData {
public:
  CShadowDecalSceneNodeData();
  ~CShadowDecalSceneNodeData() override;

  SShadowDecalInfo mInfo;
};
CHECK_SIZEOF(CShadowDecalSceneNodeData, 0xe8);

// A shadow that is a decal on what is below its caster. The names of the fields are guesses.
class CShadowDecalSceneNode : public CContextSceneNode {
public:
  typedef TMaterialInstanceData_TypedSingle< CMaterialTextureTokenData > TBlobMaterial;
  typedef rstl::growable_reserved_vector< CRenderSceneNode::TNodeId, 4,
                                          rstl::tracked_allocator< IAllocator::ECategory(7), IAllocator::EHint(0), 8 > >
      TDynamicReceivers;

  CShadowDecalSceneNode(CScene& scene, TNodeId id, const CShadowDecalSceneNodeCreateData& createData,
                        const rstl::ncrc_ptr< CShadowDecalSceneNodeData >& data);
  ~CShadowDecalSceneNode() override;
  void RemovedFromScene(CScene& scene) override;
  void PullTransferData(CScene& scene) override;

  EShadowDecalMode GetMode() const;
  float GetShadowOpacity() const;
  float GetFadeOutStartPercentFromTop() const;
  float GetDepthBiasPushMeters() const;
  const NCustomRender::SShadowMapLodParams& GetLodParams() const;
  const COBBox& GetShadowOBBox() const;
  void SetDecalCache(const SShadowDecalCache* cache);
  const SShadowDecalCache* GetDecalCache() const;
  const SShadowDecalInfo::TCasters& GetCasterNodeHandles() const;
  const CAABox& GetCasterAABox() const;
  const TBlobMaterial* GetOverrideBlobShadowMtrl() const;
  void InitializeProjectedShadowTextures();
  const rstl::ncrc_ptr< CGraphicsTextureToken >& GetProjectedShadowDepth() const;
  void SetWorldToShadowTransform(const CTransform4f& xf);
  const CTransform4f& GetWorldToShadowTransform() const;

  // The names are guesses.
  inline const SShadowDecalInfo& GetInfo() const { return mInfo; }
  inline TDynamicReceivers& DynamicReceivers() { return mDynamicReceivers; }
  inline bool IsStreamOutPending() const { return mStreamOutPending; }
  inline void SetStreamOutPending(bool pending) { mStreamOutPending = pending; }

private:
  SShadowDecalInfo mInfo;
  rstl::optional_object< SShadowDecalCache > mDecalCache;
  TDynamicReceivers mDynamicReceivers;
  rstl::ncrc_ptr< CGraphicsTextureToken > mProjectedShadowDepth;
  uint mResolution;
  CTransform4f mWorldToShadow;
  rstl::optional_object< TBlobMaterial > mBlobMaterial;
  bool mStreamOutPending : 1;
};
CHECK_SIZEOF(CShadowDecalSceneNode, 0x238);
