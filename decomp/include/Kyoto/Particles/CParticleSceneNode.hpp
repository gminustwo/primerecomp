#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/NParticleGfxMem.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CParticleDynamicRenderState.hpp"
#include "Kyoto/Particles/CParticleSceneNodes.hpp"
#include "Kyoto/Particles/NParticleSceneNode.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;
class CDataStreamer;
class CGenDescription;
class CGraphicsDebugDraw;
class CGraphicsIndexBufferToken;
class CGraphicsVertexComponentCollector;
class CMaterialInstance;
class CMaterialInstanceData;
class CMatrix4f;
class CParticleStaticRenderState;
class CScopedGraphicsDepthBias;
struct SSwooshIndexBufferParameters;
namespace NMaterialFormat {
class CMaterialResourceToken;
}
namespace NMaterialInstance {
class CMaterialInstanceResource;
}

namespace NParticle {
class CParticle;
}

namespace NParticleSceneNode {
class CModelParticleDataManager;
}

// What the game's side leaves for the node of an effect. The names of the fields are guesses.
class CParticleSceneNodeData : public CRenderSceneNodeData {
public:
  CParticleSceneNodeData();
  ~CParticleSceneNodeData() override;

  rstl::intrusive_ptr< CParticleDynamicRenderState > mState;
  float mVisibility; // how much of it the last pictures showed; the node writes it
};
CHECK_SIZEOF(CParticleSceneNodeData, 0x50);

// What drawing a node's particles depends on besides the node. The name of the field is a guess.
struct CParticleDrawParams {
  CParticleDrawParams();

  EBlendMode mBlendMode; // -1 is the material's own, or the effect's
  uint x4_;              // never set; the size is what the callers' stacks have
};
CHECK_SIZEOF(CParticleDrawParams, 0x8);

// Draws the particles of one effect. The names of the fields are guesses.
class CParticleSceneNode : public CRenderSceneNode {
public:
  enum EFlag { kF_Unsorted, kF_ReadsColor, kF_ReadsDepth, kF_Last }; // guesses
  typedef rstl::enum_bit_field< EFlag, uchar, kF_Last > TFlags;

  // What the functions that prepare the particles get.
  struct SUpdateRenderDataContext {
    CGraphicsDeviceContext& mContext;
    const CScene& mScene;
    const CSceneRenderContext& mRenderContext;
    float mInverseExposure;
    CGraphicsDebugDraw* mDebugDraw;
  };

  CParticleSceneNode(CScene& scene, TNodeId id, const CParticleSceneNodeCreateData& createData,
                     const rstl::ncrc_ptr< CParticleSceneNodeData >& data);
  ~CParticleSceneNode() override;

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

  bool GetHasOverrideCustomMaterial() const;
  void PreRenderDataForScene(CScene& scene);
  void PreRenderDataForFirstVisible(const CScene& scene);
  void PreRenderDataForContext(const CScene& scene, CGraphicsDeviceContext& context,
                               const CSceneRenderContext& renderContext, CSceneRenderBins& bins);
  void Render(NParticleSceneNode::ERenderPass pass, CGraphicsDeviceContext& context,
              CSceneRenderContext& renderContext, const CParticleDrawParams& params) const;
  bool GetUseBakedLightingProbes() const;
  bool GetUsesGroupNode() const;
  int GetMaterialInstanceBlendMode() const;
  const CGenDescription* GetParticleGenDesc() const;
  const NMaterialInstance::CMaterialInstanceResource* GetMaterialInstanceResourceToken() const;
  const NMaterialFormat::CMaterialResourceToken* GetMaterialResourceToken() const;

  // The names of these are guesses.
  inline const CParticleDescription& GetDescription() const { return *mDescription; }
  inline const CParticleStaticRenderState& GetStaticState() const { return *mDescription->mStaticRenderState; }
  inline const CParticleDynamicRenderState& GetState() const { return *mState; }
  inline NParticleSceneNode::CModelParticleDataManager* GetModels() const { return mModels.get(); }
  inline bool IsReady() const { return mReady; }
  inline TFlags GetFlags() const { return mFlags; }

private:
  void BuildModelParticleManager(CScene& scene, const CParticleStaticRenderState& state);
  // Whether there is one.
  static bool BuildParticleMaterialInstance(const CParticleDescription& description, const CParticleStaticRenderState& state,
                                     rstl::single_ptr< CMaterialInstanceData >& data, TFlags& flags);
  static void BuildParticleMaterialInstanceCustom(const CParticleStaticRenderState& state,
                                           const NMaterialInstance::CMaterialInstanceResource& resource,
                                           rstl::single_ptr< CMaterialInstanceData >& data, TFlags& flags);
  void CacheMaterialDataPointers(CMaterialInstanceData& data);
  bool UpdateModelReadyToRender(CScene& scene, const CParticleStaticRenderState& state);
  bool UpdateCustomMaterialReadyToRender(const CParticleStaticRenderState& state);
  void UpdateRenderDataForContext(const CScene& scene, CGraphicsDeviceContext& context,
                                  const CSceneRenderContext& renderContext, CGraphicsDebugDraw* debugDraw);
  void UpdateOcclusionQueries(const CSceneRenderContext& renderContext,
                              const NParticleSceneNode::CVisibilityQueryDesc& desc, CSceneRenderBins& bins);
  void UpdateRenderDataModels(const SUpdateRenderDataContext& context);
  void UpdateRenderData_Sprite(const SUpdateRenderDataContext& context);
  void UpdateRenderData_Swoosh(const SUpdateRenderDataContext& context);
  void UpdateRenderData_Electric2(const SUpdateRenderDataContext& context);
  void UpdateRenderData_PlanarSquareModel(const SUpdateRenderDataContext& context);
  void ConstructDepthBias(CGraphicsDeviceContext& context,
                          rstl::optional_object< CScopedGraphicsDepthBias >& bias) const;
  void BindGraphicsState(CGraphicsDeviceContext& context, const CParticleStaticRenderState& state,
                         const CParticleDrawParams& params) const;
  void AppendBakedLightingIfRequested(const CSceneRenderContext& renderContext, CMaterialInstance& instance) const;
  void AppendCustomMaterialData(CMaterialInstance& instance) const;
  void RenderSpriteEntries(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                           const CParticleDrawParams& params, CMaterialInstance& instance) const;
  void RenderModelEntries(NParticleSceneNode::ERenderPass pass, CGraphicsDeviceContext& context,
                          const CSceneRenderContext& renderContext, const CParticleDrawParams& params,
                          CMaterialInstance& instance) const;
  void RenderSwooshEntries(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           const CParticleDrawParams& params, CMaterialInstance& instance) const;
  // These answer whether there is a buffer.
  bool GenerateInstanceBuffer(CGraphicsVertexComponentCollector&& components, uint count);
  bool UpdateContiguousRibbonIndexBuffer(CGraphicsDeviceContext& context, uint quads);
  bool UpdateSwooshIndexBuffer(const SSwooshIndexBufferParameters& params, uint count,
                               rstl::memory_array< uint > breaks);
  void SetupInstancingComponents_SpriteCustom(CGraphicsVertexComponentCollector& components) const;
  // Write one particle as an instance. The kind of writer is the file's own.
  template < typename TWriter >
  void WriteSprite(const NParticle::CParticle& particle, TWriter& writer, int index,
                   const SUpdateRenderDataContext& context) const;
  template < typename TWriter >
  void WriteSpriteCustom(const NParticle::CParticle& particle, TWriter& writer, int index,
                         const SUpdateRenderDataContext& context) const;
  template < typename TWriter >
  void WritePlanarSquare(TWriter& writer, const SUpdateRenderDataContext& context,
                         const SModelParticleRenderData& particle, int index) const;
  template < typename TWriter >
  void WritePlanarSquareCustom(TWriter& writer, const SUpdateRenderDataContext& context,
                               const SModelParticleRenderData& particle, int index) const;
  // Write one corner of a swoosh: one of the two the vertex has, or a point between them.
  template < typename TVertex >
  void WriteSwoosh(CDataStreamer& out, const SSwooshParticleRenderData& data, const TVertex& vertex, uint which,
                   float t) const;
  template < typename TVertex >
  void WriteSwooshCustom(CDataStreamer& out, const SSwooshParticleRenderData& data, const TVertex& vertex, uint which,
                         float t) const;
  bool SetupVertexBuffer_Swoosh();
  void SetupVertexComponents_Swoosh(CGraphicsVertexComponentCollector& components);
  void SetupVertexComponents_SwooshCustom(CGraphicsVertexComponentCollector& components);
  // The same for a piece of a bolt, at its first corner, between both, or at the second.
  template < int kPlace, typename TVertex >
  void WriteElectric2(CDataStreamer& out, const SElectric2RenderData& data, const TVertex& vertex, uint which,
                      float t) const;
  template < int kPlace, typename TVertex >
  void WriteElectric2Custom(CDataStreamer& out, const SElectric2RenderData& data, const TVertex& vertex, uint which,
                            float t) const;
  // Writes a bolt or a branch of one.
  template < typename TVertex >
  void WriteElectric2Bolt(const SUpdateRenderDataContext& context,
                          const rstl::single_ptr< SElectric2RenderData >& electric,
                          const rstl::vector< SElectric2NodeData >& nodes, int sides, int bolt, int firstNode,
                          CVector3f* const (&points)[2], float minU, float stepU, int textureSpan,
                          const float* sideV, TVertex& vertex, CDataStreamer& out) const;
  void SetupVertexBuffer_Electric2();
  void SetupVertexComponents_Electric2(CGraphicsVertexComponentCollector& components);
  void SetupVertexComponents_Electric2Custom(CGraphicsVertexComponentCollector& components);
  void SetupInstancingComponents_PlanarSquareModelCustom(CGraphicsVertexComponentCollector& components);

  const CParticleDescription* mDescription;
  TDrawFlags mParticleDrawFlags; // the scene looks at the base class's
  rstl::intrusive_ptr< CParticleDynamicRenderState > mState;
  CTransform4f mTransform;
  rstl::single_ptr< CMaterialInstanceData > mMaterialData;
  uint mInstanceStride; // of the vertex buffer
  uint mInstanceSize;   // of all together
  int mVertexInputMapping;
  NParticleGfxMem::CAlloc mVertices;
  rstl::ncrc_ptr< CGraphicsIndexBufferToken > mIndexBuffer;    // one that all effects use, or
  rstl::ncrc_ptr< CGraphicsIndexBufferToken > mOwnIndexBuffer; // for more particles than that has room for
  uint mDrawCount;
  rstl::single_ptr< NParticleSceneNode::CModelParticleDataManager > mModels;
  rstl::optional_object< NParticleSceneNode::CVisibilityQueryDesc > mVisibilityQuery;
  float mVisibility;
  bool mUsesGroupNode;
  TLockedToken< CParticleDescription > mDescriptionToken;
  TFlags mFlags;
  CMatrix4f* mTransformValue; // these five are in the material's data, or null
  CColor4f* mColorValue;
  CColor4f* mColorValue2;
  float* mAlphaSliceValue;
  float* mSoftnessValue;
  const NMaterialFormat::CMaterialResourceToken* mMaterial;
  const NMaterialInstance::CMaterialInstanceResource* mMaterialInstance;
  bool mReady;
};
CHECK_SIZEOF(CParticleSceneNode, 0x158);
