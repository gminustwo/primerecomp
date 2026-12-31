#pragma once

#include "Kyoto/Alloc/vector_reserved_pooled_pod.hpp"
#include "Kyoto/Graphics/CModelRenderable.hpp"
#include "Kyoto/Graphics/CSceneTonemapParams.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Particles/NParticleSceneNode.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CAnimatedUVMaterialData;
class CColor4f;
class CDataStreamer;
class CGraphicsDeviceContext;
class CGraphicsStorageBufferToken;
class CGraphicsVertexBufferToken;
class CMaterialInstance;
class CModelRenderState;
class CParticleDynamicRenderState;
class CParticleSceneNode;
class CParticleStaticRenderState;
class CRenderMesh;
class CScene;
class CSceneRenderBins;
class CSceneRenderContext;
class CToken;
class CVector3f;
struct CParticleDrawParams;
struct SModelParticleRenderData;
struct SParticleStaticCustomMaterialData;
template < typename T >
class TParticlePooledPtr;

namespace NParticleSceneNode {

enum ERenderMethod { kRM_Single, kRM_Instanced, kRM_Indirect }; // the names are guesses

typedef rstl::tracked_allocator< IAllocator::ECategory(15), IAllocator::EHint(0), 8 > TAllocator;

// One of the models that an effect's particles can have. The names of the fields are guesses.
struct CModelParticleData {
  explicit CModelParticleData(const CToken& model);

  rstl::single_ptr< CModelRenderable > mRenderable;
  int mBuffer; // which of the instance buffers is for it
  NRenderInstanced::SInstancingSlot mBaseSlot;
  NRenderInstanced::SInstancingSlot mParticleSlot;  // erosion, thresholds and gradients
  NRenderInstanced::SInstancingSlot mCustomSlot;    // what a custom material has for each particle
  NRenderInstanced::SInstancingSlot mTransformSlot; // its transforms of textures
  NRenderInstanced::TSerializationContexts mContexts;
  NRenderInstanced::TSerializationFunctions mModelFunctions; // those of the model's data sources
  NRenderInstanced::TSerializationContexts mModelContexts;
};
CHECK_SIZEOF(CModelParticleData, 0xf8);

// Which of a buffer's instances are drawn. The names of the fields of these are guesses.
struct SModelInstancingInfo {
  SModelInstancingInfo();

  uint mFirst;
  uint mCount;
};
CHECK_SIZEOF(SModelInstancingInfo, 0x8);

// Of one model, or of one mesh when the graphics card reads what to draw.
struct SModelInstancingGroup {
  SModelInstancingGroup();

  SModelInstancingInfo mOpaque;
  SModelInstancingInfo mTranslucent;
};
CHECK_SIZEOF(SModelInstancingGroup, 0x10);

struct SModelInstancingBuffer {
  explicit SModelInstancingBuffer(const NRenderInstanced::SInstanceDataDesc& desc);

  NRenderInstanced::SInstanceDataDesc mDesc;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mVertexBuffer;
  uint mSize; // of all instances
  uint mStride;
};
CHECK_SIZEOF(SModelInstancingBuffer, 0xd0);

struct SModelInstancingData {
  SModelInstancingData();

  rstl::vector< SModelInstancingGroup, TAllocator > mGroups;
  CMaterialInstanceData_NoData mMaterialData; // tells the materials that there are instances
  rstl::growable_reserved_vector< SModelInstancingBuffer, 4, TAllocator > mBuffers;
  CModelRenderableIndirectDrawContext mDraws[2]; // of each pass
  rstl::ncrc_ptr< CGraphicsStorageBufferToken > mIndirectBuffer; // of both
};
CHECK_SIZEOF(SModelInstancingData, 0x3d8);

// Answers how many there are.
int sort_model_particles(SSortedParticleListItem* items,
                         const vector_reserved_pooled_pod< SModelParticleRenderData, true, IAllocator::ECategory(15) >& models,
                         const CVector3f& direction, NParticle::ESortMode mode);

// Draws the particles that are models. The parts without a name aren't known well enough; the names of the others are
// guesses.
class CModelParticleDataManager {
public:
  CModelParticleDataManager(CScene& scene, CParticleSceneNode& node, const CParticleStaticRenderState& state);
  ~CModelParticleDataManager();

  void UpdateModelReadiness(const CParticleSceneNode& node, CScene& scene);
  void Simulate(float dt);
  void PreRenderDataForFirstVisible(const CScene& scene);
  void PreRenderDataForContext(const CScene& scene, const CSceneRenderContext& renderContext, CSceneRenderBins& bins);
  void Render(ERenderPass pass, const CParticleDynamicRenderState& state, CGraphicsDeviceContext& context,
              const CSceneRenderContext& renderContext, const CMaterialInstance& instance,
              const CParticleDrawParams& params, const CAABox& bounds) const;

  void SortParticles(const vector_reserved_pooled_pod< SModelParticleRenderData, true, IAllocator::ECategory(15) >& models,
                     const CVector3f& direction, NParticle::ESortMode mode);
  void BuildInstanceData(CGraphicsDeviceContext& context);
  void UpdateOpacityThresholdingUniformData(const CParticleDynamicRenderState& state);

  void UpdateUvOverrideData(const SModelParticleRenderData& particle);
  void UpdateOpacityErosionData(const SModelParticleRenderData& particle);
  void UpdateOpacityThresholdingData(const SModelParticleRenderData& particle);
  void UpdateColorIndexingData(const SModelParticleRenderData& particle);
  void UpdateOpacityIndexingData(const SModelParticleRenderData& particle);

  // These write one particle's part of an instance buffer.
  void WriteBaseInstancingComponents(NRenderInstanced::CSerializationInfo& info) const;
  void WriteBaseInstancingComponents_Custom(NRenderInstanced::CSerializationInfo& info) const;
  void WriteCustomMaterialInstancingComponents(NRenderInstanced::CSerializationInfo& info) const;
  void WriteParticleModelInstancingComponents(NRenderInstanced::CSerializationInfo& info) const;
  void WriteModelDataInstancingComponents(NRenderInstanced::CSerializationInfo& info) const;

  inline bool IsReady() const { return mReady; }
  inline ERenderMethod GetRenderMethod() const { return mRenderMethod; }
  inline bool AllowsBakedLightProbes() const { return mAllowsBakedLightProbes; }

private:
  ERenderMethod PickRenderMethod() const;
  bool GetCanRenderInstancedByMeshIndirect() const;
  void SetupForInstancing();
  void SetupInstancingRegistrations();
  void SetupInstancingRegistrations_Custom(const SParticleStaticCustomMaterialData& slots);
  void SetupDefaultInstanceBuffers();
  int RegisterForInstanceBuffer(const NRenderInstanced::SInstanceDataDesc& desc); // which one it is
  CMaterialInstance& SetupBaseInstancedMaterialLinks(CMaterialInstance& instance) const;
  bool GetInstancedDataAlwaysSorted() const;
  void AddIndirectDrawEntry(CDataStreamer& out, const SModelInstancingInfo& info, const CRenderMesh& mesh) const;
  void RenderNonInstanced(ERenderPass pass, const CParticleDynamicRenderState& state, CGraphicsDeviceContext& context,
                          const CSceneRenderContext& renderContext, const CParticleDrawParams& params,
                          CMaterialInstance& instance) const;
  void RenderInstancedByModel(ERenderPass pass, CGraphicsDeviceContext& context,
                              const CSceneRenderContext& renderContext, const CParticleDrawParams& params,
                              CMaterialInstance& instance, const CAABox& bounds) const;
  void RenderInstancedByMeshDrawIndirect(ERenderPass pass, CGraphicsDeviceContext& context,
                                         const CSceneRenderContext& renderContext, const CParticleDrawParams& params,
                                         CMaterialInstance& instance, const CAABox& bounds) const;
  static void RenderModelParticle_UnsortedPass(const CParticleSceneNode& node,
                                               const SModelParticleRenderData& particle,
                                               CGraphicsDeviceContext& context,
                                               const CSceneRenderContext& renderContext,
                                               const CParticleDrawParams& params, const CMaterialInstance& instance,
                                               CModelRenderable& renderable, CModelRenderState& state,
                                               const CColor4f& color);
  static void RenderModelParticle_SortedPass(const CParticleSceneNode& node, const SModelParticleRenderData& particle,
                                             CGraphicsDeviceContext& context,
                                             const CSceneRenderContext& renderContext,
                                             const CParticleDrawParams& params, const CMaterialInstance& instance,
                                             CModelRenderable& renderable, CModelRenderState& state,
                                             const CColor4f& color);
  void SetupMaterialData();
  static void RenderModelParticle_CommonPass(const SModelParticleRenderData& particle, CModelRenderable& renderable,
                                             CModelRenderState& state, const CColor4f& color);
  ECullMode PickCullMode() const;
  // An effect with one model has it for all its particles.
  inline const CModelParticleData& ModelData(int model) const { return mModels.size() == 1 ? mModels[0] : mModels[model]; }
  // Null when the material hasn't got it.
  CAnimatedUVMaterialData* AnimatedUVMaterialData();
  float* OpacityErosionMaterialData();
  CColor4f* OpacityThresholdingMaterialData();
  CColor4f* ColorIndexingMaterialData();
  CColor4f* OpacityIndexingMaterialData();

  CParticleSceneNode& mNode;
  rstl::growable_reserved_vector< CModelParticleData, 1, TAllocator > mModels;
  SModelInstancingData mInstancing;
  rstl::vector< SSortedParticleListItem, TAllocator > mSortedParticles;
  int mSortedCount;
  ERenderMethod mRenderMethod;
  CSceneTonemapParams mTonemapParams;
  bool mReady : 1;
  bool mIsIndexed : 1; // erosion, thresholds or gradients
  bool mAllowsBakedLightProbes : 1;
  rstl::single_ptr< CMaterialInstanceData > mMaterialData;
};
CHECK_SIZEOF(CModelParticleDataManager, 0x538);

} // namespace NParticleSceneNode
