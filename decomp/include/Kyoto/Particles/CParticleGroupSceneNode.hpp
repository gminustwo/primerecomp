#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSceneNodeHandleCollection.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "Kyoto/Particles/CParticleStaticRenderState.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct CParticleDrawParams;

// What the game's side leaves for the node of a group. The names of the fields are guesses.
class CParticleGroupSceneNodeData : public CRenderSceneNodeData {
public:
  CParticleGroupSceneNodeData();
  ~CParticleGroupSceneNodeData() override;

  CSceneNodeHandleCollection mNodes;
  CAABox mBounds;
};
CHECK_SIZEOF(CParticleGroupSceneNodeData, 0x70);

// Draws several effects' particles together. The names of the fields are guesses.
class CParticleGroupSceneNode : public CRenderSceneNode {
public:
  // What an entry to be sorted says about what is drawn for it.
  enum ESortEntryFlag { kSEF_Unsorted = 1, kSEF_DepthSorted = 2 };

  CParticleGroupSceneNode(TNodeId id, const CParticleGroupSceneNodeCreateData& createData,
                          const rstl::ncrc_ptr< CParticleGroupSceneNodeData >& data);
  ~CParticleGroupSceneNode() override;

  void PullTransferData(CScene& scene) override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;
  void Simulate(CScene& scene, float dt) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  void RenderUnsortedEntry(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           const SSceneRenderSortEntry& entry) const override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                              const SSceneRenderSortEntry& entry) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  void RenderUnsortedEntryWithParams(const CScene& scene, CGraphicsDeviceContext& context,
                                     CSceneRenderContext& renderContext, const CParticleDrawParams& params,
                                     const SSceneRenderSortEntry& entry) const;
  void RenderDepthSortedEntryWithParams(const CScene& scene, CGraphicsDeviceContext& context,
                                        CSceneRenderContext& renderContext, const CParticleDrawParams& params,
                                        const SSceneRenderSortEntry& entry) const;

protected:
  const IParticleDescription* mDescription;
  rstl::ncrc_ptr< CParticleGroupSceneNodeData > mGroupData;
  TDrawFlags mGroupDrawFlags;
  CAABox mBounds;
  rstl::vector< TNodeId > mNodes;
  int mRevision;                                  // of the list of nodes
  CParticleStaticRenderState::TFlags mStateFlags; // of all of them
  TLockedToken< IParticleDescription > mDescriptionToken;
};
CHECK_SIZEOF(CParticleGroupSceneNode, 0xa0);
