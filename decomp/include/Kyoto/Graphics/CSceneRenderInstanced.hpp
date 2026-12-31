#pragma once

#include "Kyoto/Graphics/CInstanceBuffer.hpp"
#include "Kyoto/Graphics/NRenderInstanced.hpp"
#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "Kyoto/Threads/CJobSubgraph.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsDeviceContextCache;
class CMaterialInstance;
class CModelDataSourceStorage;
class CRenderModel;
class CScene;
class CSceneRenderContext;
class ISceneRenderInstanceData;
struct SMaterialDrawInfo;

typedef ISceneRenderInstanceData* (*FMakeInstanceData)(NRenderMemory::TAllocator& alloc); // the name is a guess

// What has to be the same for copies of a model to be drawn together. The names of the fields are guesses.
class CSceneRenderInstancedParams {
public:
  // The names are guesses.
  enum EBinFlag {
    kBF_FrontFaceClockwise,
    kBF_VertexBlend,
    kBF_AskForEachMesh,
    kBF_BakedLightingTexture,
    kBF_BakedLightingProbes,
    kBF_BakedLightingProbeTexture,
    kBF_Count
  };
  typedef rstl::enum_bit_field< EBinFlag, uchar, kBF_Count > TBinFlags;

  CSceneRenderInstancedParams();
  CSceneRenderInstancedParams(const CRenderModel* model, const CModelDataSourceStorage* dataSources,
                              const NRenderInstanced::SInstanceDataDesc* desc, FMakeInstanceData makeData,
                              uchar bakedLightingGroup, uchar lod, TBinFlags flags, uint x24);

  const CRenderModel* mModel;
  const CModelDataSourceStorage* mDataSources;
  const NRenderInstanced::SInstanceDataDesc* mDesc;
  FMakeInstanceData mMakeData;
  uchar mBakedLightingGroup;
  uchar mLod;
  TBinFlags mFlags;
  uint x24_;
};
CHECK_SIZEOF(CSceneRenderInstancedParams, 0x28);

// What a kind of node remembers of its copies until they are drawn.
class ISceneRenderInstanceData {
public:
  virtual ~ISceneRenderInstanceData();
  virtual void MergeData(const ISceneRenderInstanceData& other) = 0;
  // Says how much room it needs, then writes to it.
  virtual void PrepareStreamSpace(const CSceneRenderInstancedParams& params, CInstanceBuffer& buffer) = 0;
  virtual void FinalizeStream(const CSceneRenderInstancedParams& params, CInstanceBuffer& buffer) = 0;
  virtual void BeginDraw(CGraphicsDeviceContext& context);
  virtual void EndDraw(CGraphicsDeviceContext& context);
  virtual void SetupInstanceMaterialData(CMaterialInstance& instance);
  virtual void SetupInstanceVertexData(SMaterialDrawInfo& info) = 0;
  virtual uint GetInstanceCount() const = 0; // the name is a guess
  virtual bool SetupNextDraw(CGraphicsDeviceContext& context); // whether there is another one
  virtual bool ShouldRenderMesh(uint mesh) const;
};
CHECK_SIZEOF(ISceneRenderInstanceData, 0x8);

// Makes a kind of data in the memory that a picture's bins use.
template < typename T >
ISceneRenderInstanceData* alloc_scene_render_instance_data(NRenderMemory::TAllocator& alloc) {
  void* memory;
  alloc.allocate(reinterpret_cast< T*& >(memory), 1);
  return ::new (memory) T(alloc);
}

class CSceneRenderInstancedEntry {
public:
  typedef rstl::single_ptr< ISceneRenderInstanceData, rstl::no_delete_single_threaded_sp_traits > TInstanceData;

  explicit CSceneRenderInstancedEntry(const CSceneRenderInstancedParams& params);
  CSceneRenderInstancedEntry(CSceneRenderInstancedEntry&& other);
  ~CSceneRenderInstancedEntry();

  void SetInstanceData(TInstanceData&& data);
  void SetInstanceBufferCacheHandle(int handle);
  void RenderUnsorted(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext);

  // The names are guesses.
  inline const CSceneRenderInstancedParams& GetParams() const { return mParams; }
  inline ISceneRenderInstanceData* GetInstanceData() const { return mData.get(); }
  inline int GetInstanceBufferCacheHandle() const { return mBuffer; }

private:
  void RenderMesh(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                  CMaterialInstance& instance, const CRenderModel& model, uint mesh,
                  rstl::reserved_vector< uint, 4 >& instanceOffsets);

  CSceneRenderInstancedParams mParams;
  TInstanceData mData;
  int mBuffer;
};
CHECK_SIZEOF(CSceneRenderInstancedEntry, 0x38);

class CSceneRenderInstancedJobGraph : public NJobSystem::CJobSubgraph {
public:
  explicit CSceneRenderInstancedJobGraph(uint count);
  ~CSceneRenderInstancedJobGraph() override;

  rstl::intrusive_list_hook< CSceneRenderInstancedJobGraph, 0, false > mFreeListHook;
};
CHECK_SIZEOF(CSceneRenderInstancedJobGraph, 0x40);

// Keeps what is needed again for the next picture.
class CSceneRenderInstancedManager {
public:
  CSceneRenderInstancedManager();
  ~CSceneRenderInstancedManager();

  // Makes one when there is none left for that kind of model.
  CInstanceBuffer* RemoveInstanceBufferFromFreeList(const NRenderInstanced::SInstanceDataDesc& desc);
  void AddInstanceBufferToFreeList(CInstanceBuffer* buffer);
  CSceneRenderInstancedJobGraph* RemoveJobGraphFromFreeList();
  void AddJobGraphToFreeList(CSceneRenderInstancedJobGraph* graph);

private:
  typedef rstl::intrusive_list_hook< CInstanceBuffer, 0, false > TBufferHook;
  typedef rstl::intrusive_list_hook< CSceneRenderInstancedJobGraph, 0, false > TGraphHook;

  rstl::intrusive_list< rstl::intrusive_member_hook_accessor< CInstanceBuffer, TBufferHook,
                                                              &CInstanceBuffer::mFreeListHook > >
      mBuffers;
  rstl::intrusive_list< rstl::intrusive_member_hook_accessor< CSceneRenderInstancedJobGraph, TGraphHook,
                                                              &CSceneRenderInstancedJobGraph::mFreeListHook > >
      mJobGraphs;
};
CHECK_SIZEOF(CSceneRenderInstancedManager, 0x30);

// Everything in a picture that is drawn as copies.
class CSceneRenderInstanced {
public:
  CSceneRenderInstanced(NRenderMemory::TAllocator& alloc, uint reserve);
  ~CSceneRenderInstanced(); // gives the buffers and the jobs back to the manager

  void SetRenderInstancedManager(CSceneRenderInstancedManager* manager);
  // Those that have the same parameters; made if there are none.
  CSceneRenderInstancedEntry& ResolveInstanceEntry(const CSceneRenderInstancedParams& params);
  ISceneRenderInstanceData& ResolveInstanceData(const CSceneRenderInstancedParams& params);
  void MergeEntries(const CSceneRenderInstanced& other);
  void FinalizeInstanceBuffers(CGraphicsDeviceContext& context);

  void RenderUnsorted_SingleThreaded(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext);
  // Null when there is nothing to draw.
  rstl::strong_ptr< NJobSystem::CJob > GetRenderUnsortedJob(CGraphicsDeviceContextCache& contexts,
                                                                 const CScene& scene,
                                                                 const CSceneRenderContext& renderContext);

private:
  // The names of the fields are guesses.
  class CSceneRenderInstancedKey {
  public:
    explicit CSceneRenderInstancedKey(const CSceneRenderInstancedParams& params);
    bool operator==(const CSceneRenderInstancedKey& other) const;

  private:
    const CRenderModel* mModel;
    uchar mBakedLightingGroup;
    uchar mLod;
    CSceneRenderInstancedParams::TBinFlags mFlags;
    uint xc_;
    NRenderInstanced::TComponents mComponents;
  };
  CHECK_SIZEOF(CSceneRenderInstancedKey, 0x18);

  // Draws entries for as long as there are any that nobody has drawn.
  class CRenderInstancedJob : public NJobSystem::CJob {
  public:
    CRenderInstancedJob();
    ~CRenderInstancedJob() override;
    void SetData(CGraphicsDeviceContextCache& contexts, const CScene& scene, const CSceneRenderContext& renderContext,
                 CSceneRenderInstanced& renderer);
    void ClearData();
    NJobSystem::EJobResult PerformJob() override;

  private:
    CSceneRenderInstanced* mRenderer;
    const CScene* mScene;
    const CSceneRenderContext* mRenderContext;
    CGraphicsDeviceContextCache* mContexts;
  };
  CHECK_SIZEOF(CRenderInstancedJob, 0x60);

  void SetupRender(CGraphicsDeviceContext& context);
  void RenderRange(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext, uint first, uint count);
  void RenderOne(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext, uint index);
  void SetupRenderDistributedGraph(CGraphicsDeviceContextCache& contexts, const CScene& scene,
                                   const CSceneRenderContext& renderContext);
  static inline CSceneRenderInstancedJobGraph* MakeJobGraph(); // the name is a guess
  int FindOrBuildInstanceBufferCache(const NRenderInstanced::SInstanceDataDesc& desc);

  NRenderMemory::TAllocator* mAllocator;
  rstl::key_value_vector< CSceneRenderInstancedKey, CSceneRenderInstancedEntry,
                          rstl::less< CSceneRenderInstancedKey >, NRenderMemory::TReferenceAllocator >
      mEntries;
  int mNextEntry; // of the jobs
  rstl::vector< CInstanceBuffer*, NRenderMemory::TReferenceAllocator > mBuffers;
  CSceneRenderInstancedManager* mManager;
  CSceneRenderInstancedJobGraph* mJobGraph;
  uint mReserve;
};
CHECK_SIZEOF(CSceneRenderInstanced, 0x78);
