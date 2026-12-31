#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSceneNodeMsg.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/NModCon.hpp"
#include "Kyoto/Graphics/NModConFormat.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/array.hpp"
#include "rstl/deque.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CModConSceneNodeCreateData;
class CModConSceneNodeData;
class CSceneRenderInstanced;
class CSceneRenderInstancedParams;
struct SModConVisualEditBatch;

namespace NRenderDecal {
class CDecalForwardRenderCommand;
}

// Many models that never move, drawn together. For each picture a manager's jobs go through them step by step (see
// NModCon::EDuty): what can be seen, with how much detail, and whether as copies or one by one. The names of the
// fields are guesses.
class CModConSceneNode : public CRenderSceneNode {
public:
  enum EBinDataPass { kBDP_0 }; // the name is a guess

  // Memory that copies are written to, and kept as long as the graphics card reads it.
  struct SInstanceBufferData {
    SInstanceBufferData(const NRenderInstanced::SInstanceDataEntry& entry,
                        const NRenderInstanced::TComponents& components, uint count);

    uint mCount;
    uint mSize;
    NRenderInstanced::TComponents mComponents; // of all buffers together
    NRenderInstanced::TComponents mEntryComponents;
    rstl::ncrc_ptr< NRenderInstanced::CInstancingBufferData > mBuffer;
  };

  // The buffers for one kind of copies.
  class CInstancingMetaData {
  public:
    CInstancingMetaData(const NRenderInstanced::SInstanceDataDesc& desc);
    ~CInstancingMetaData();

    rstl::vector< rstl::ncrc_ptr< SInstanceBufferData > > mBuffers;
    NRenderInstanced::TComponents mComponents;
  };

  struct SInstancingCounts {
    SInstancingCounts();
    SInstancingCounts(const rstl::array< ushort, 8 >& x0, const rstl::array< ushort, 8 >& x10, uint x20);

    rstl::array< ushort, 8 > x0_;
    rstl::array< ushort, 8 > x10_;
    uint x20_;
  };

  // One of the models, and whether it has meshes that are sorted by distance, and others.
  struct SModelRef {
    uint mIndex : 30;
    uint mHasUnsorted : 1;
    uint mHasSorted : 1;
  };
  // Models of one kind and level of detail that are drawn one by one.
  struct SModelPacket {
    ushort mCount;
    ushort mFirst;
    uchar mLod;
  };
  // The same for those drawn as copies.
  struct SCopyPacket {
    uchar mConfig;
    uchar mLod;
    ushort mMirrored;
    ushort mMeshCount;
    ushort mCount;
    ushort mFirst;
  };
  // Where the data of a packet's copies was written.
  struct SCopyBatch {
    uint mModelRef; // one of them
    uint mFirstCopy;
    uint mFirstMesh;
    ushort mCount;
    ushort mMeshCount;
    ushort mModel;
    ushort mMirrored;
    uchar mConfig;
    uchar mLod;
  };

  struct SPassInstanceTypeData {
    SPassInstanceTypeData();
    ~SPassInstanceTypeData();

    typedef rstl::array< ushort, 2 > TStarts; // for each config

    rstl::vector< TStarts > mCopyStarts; // of each kind of model
    rstl::vector< TStarts > mMeshStarts;
    rstl::array< rstl::ncrc_ptr< CInstancingMetaData >, 2 > mMetaData; // for each config
    rstl::vector< SModelRef > mPending;
    rstl::vector< ushort > mFirstPackets; // of each kind of model
    rstl::vector< SModelPacket > mPackets;
    rstl::vector< SModelRef > mRefs;
    rstl::vector< SModelRef > mPendingCopies;
    rstl::vector< ushort > mFirstCopyPackets;
    rstl::vector< SCopyPacket > mCopyPackets;
    rstl::vector< SModelRef > mCopyRefs;
    rstl::vector< SCopyBatch > mCopyBatches; // for each of mCopyPackets
    uint mUsedConfigs;                       // bits
  };

  class CPassInstancingData {
  public:
    CPassInstancingData(EBinDataPass pass);
    void Alloc(uint modelCount, uint refCount);
    void ResetForContext();
    void GenerateBinningPackets(SPassInstanceTypeData& data, uint first, uint last,
                                const rstl::pair< uint, uint >* ranges, const uchar* visible, const uchar* instanced,
                                const uchar* mirrored, const uchar* lods, const uchar* configs,
                                const CRenderModel** models, uint configCount);

    EBinDataPass mPass;
    SPassInstanceTypeData mTypeData;
  };

  // What one job wants to have drawn.
  struct SSortBinData {
    typedef rstl::vector< SSceneRenderSortEntry,
                          rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::kHI_None, 8 > >
        TEntries;

    TEntries mUnsorted;
    TEntries mSorted;
  };

  struct SPreRenderForContextJobContext {
    SPreRenderForContextJobContext();

    const CScene* mScene;
    const CSceneRenderContext* mRenderContext;
    CPassInstancingData mPassData;
    rstl::vector< SSortBinData > mSortBins;
  };

  CModConSceneNode(CScene& scene, TNodeId id, const CModConSceneNodeCreateData& createData,
                   const rstl::ncrc_ptr< CModConSceneNodeData >& data);
  ~CModConSceneNode() override;
  void PullTransferData(CScene& scene) override;
  void HandleMsg(CScene& scene, const CSceneNodeMsg& msg) override;
  void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result) override;
  void Simulate(CScene& scene, float dt) override;
  void PreRenderForScene(CScene& scene) override;
  void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext, CSceneRenderBins& bins) override;
  // An entry's data is the model's number and its level of detail.
  void RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                     const CSceneRenderContext& renderContext,
                                     const SSceneRenderSortEntry& entry) const override;
  void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                              CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const override;
  void RenderZPass(const CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                   const SSceneRenderSortEntry& entry) const override;
  void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                      const CSceneRenderContext& renderContext,
                                      const IRenderSceneNodeCustomData* data) const override;
  const CAABox& GetBounds() const override;
  const CTransform4f& GetTransform() const override;

  static CSceneNodeMsg BuildEditVisualsMsg(const SModConVisualEditBatch& batch);
  void RenderDecalCustom(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                         const NRenderDecal::CDecalForwardRenderCommand& command) const;

  void BeforePreRenderForContextJobs(const CScene& scene, const CSceneRenderContext& renderContext);
  void AfterPreRenderForContextJobs(const CSceneRenderContext& renderContext, CSceneRenderBins& bins);
  bool PerformDutyOnRange(NModCon::EDuty duty, ushort job, uint first, uint count);

  inline const NModConFormat::CModConRenderData& GetRenderData() const { return *mRenderData; }

private:
  void UpdateTokenReadiness(CScene& scene);
  void ReleaseRenderDataShare();
  void ProcessSceneNodeMessages(CScene& scene);

  void CheckVisibility(const CSceneRenderContext& renderContext, uint first, uint last);
  void CheckBoundsVisibility(const CSceneRenderContext& renderContext, uint first, uint last);
  void CheckShadowCasting(uint first, uint last);
  void CheckOctreeVisibility(const CSceneRenderContext& renderContext, const CRenderOctree& octree);
  void PickLodLevels(const CSceneRenderContext& renderContext, uint first, uint last);
  void UpdateVisibilityForFrame();
  void UpdateDataForVisibleRefs(const CScene& scene, const CSceneRenderContext& renderContext, uint first, uint last);
  void SetupInstancingDataForPass(CPassInstancingData& pass, const uchar* instanced, const uchar* configs);
  rstl::ncrc_ptr< CInstancingMetaData >& AllocInstancingMetaData(const NRenderInstanced::SInstanceDataDesc& desc);
  rstl::ncrc_ptr< SInstanceBufferData >& AllocInstancingBufferData(const NRenderInstanced::SInstanceDataEntry& entry,
                                                                   const NRenderInstanced::TComponents& components,
                                                                   uint count);
  void BinDataForPass(uint first, uint last, CPassInstancingData& pass, SSortBinData& bins);
  void FinalizeInstanceDataToMainBins(const CSceneRenderContext& renderContext, CPassInstancingData& pass,
                                      CSceneRenderInstanced& instanced);
  void SetupAdditionalInstanceParams(const CSceneRenderContext& renderContext, CSceneRenderInstancedParams& params,
                                     uint modelRef);

  inline void AddSortEntry(SSortBinData::TEntries& entries, const SModelRef& ref, uchar lod) const;

  bool mReady : 1;
  bool x32_1_ : 1;
  bool mSharesRenderData : 1; // it goes back to mModCon
  rstl::optional_object< TCachedToken< NModConFormat::CModConData > > mModCon;
  CTransform4f mTransform;
  rstl::single_ptr< NModConFormat::CModConRenderData > mRenderData;
  rstl::vector< rstl::ncrc_ptr< SInstanceBufferData > > mInstanceBuffers;
  rstl::vector< rstl::ncrc_ptr< CInstancingMetaData > > mMetaData;
  SPreRenderForContextJobContext mJobContext;
  uint x1a8_;
  rstl::deque< CSceneNodeMsg > mMessages;
};
CHECK_SIZEOF(CModConSceneNode, 0x1d0);
