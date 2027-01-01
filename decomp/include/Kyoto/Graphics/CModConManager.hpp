#pragma once

#include "Kyoto/Graphics/NModCon.hpp"
#include "Kyoto/Threads/CJobSubgraph.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CConcurrentSceneRenderBins;
class CGraphicsDeviceContextCache;
class CModConSceneNode;
class CScene;
class CSceneRenderContext;

// What the jobs work with. The names of the fields are guesses.
struct CModConManagerPreRenderForContextData {
  CModConManagerPreRenderForContextData();
  CModConManagerPreRenderForContextData(const CScene* scene, const CSceneRenderContext* renderContext,
                                        CConcurrentSceneRenderBins* bins, CGraphicsDeviceContextCache* contexts,
                                        rstl::memory_array< CModConSceneNode* > nodes);

  const CScene* mScene;
  const CSceneRenderContext* mRenderContext;
  CConcurrentSceneRenderBins* mBins;
  CGraphicsDeviceContextCache* mContexts;
  rstl::memory_array< CModConSceneNode* > mNodes;
};
CHECK_SIZEOF(CModConManagerPreRenderForContextData, 0x30);

// Shares the work for all ModCon nodes of a picture out to jobs. The names of the fields are guesses.
class CModConManager {
public:
  CModConManager();
  ~CModConManager();

  void PerformPreRenderForContext_SingleThreaded(const CModConManagerPreRenderForContextData& data);
  rstl::strong_ptr< NJobSystem::CJob > SetupPreRenderForContextJob(const CModConManagerPreRenderForContextData& data);

private:
  // A part of a node's things. The names of the fields are guesses.
  struct SWorkPacket {
    int mNode;
    uint mFirst;
    uint mCount;
  };
  CHECK_SIZEOF(SWorkPacket, 0xc);
  typedef rstl::vector< SWorkPacket > TWorkPackets; // the name is a guess

  class CModConSharedPreRenderForContext : public NJobSystem::CJob {
  public:
    CModConSharedPreRenderForContext(CModConManager& manager, NModCon::EDuty duty, ushort index, ushort count);
    ~CModConSharedPreRenderForContext() override;
    NJobSystem::EJobResult PerformJob() override;

    void AddWorkPacket(const SWorkPacket& packet);
    inline void ClearWorkPackets() { mPackets.clear(); } // the name is a guess

  private:
    CModConManager& mManager;
    NModCon::EDuty mDuty;
    ushort mIndex;
    ushort mCount;
    TWorkPackets mPackets;
  };
  CHECK_SIZEOF(CModConSharedPreRenderForContext, 0x60);
  typedef rstl::vector< rstl::strong_ptr< CModConSharedPreRenderForContext > > TSharedJobs; // the name is a guess

  bool PerformDuty(NModCon::EDuty duty, ushort index, ushort count, TWorkPackets& packets);
  void SetupPreRenderForContextJobGraph();
  void ResetForRun(const CModConManagerPreRenderForContextData& data);
  void BeginPreRenderForContextJob();
  void EndPreRenderForContextJob();
  void ClassifyPreRenderForContextWork();
  uint PickCountForDuty(NModCon::EDuty duty, const CModConSceneNode& node) const;
  uint PickAlignForDuty(NModCon::EDuty duty) const;

  TSharedJobs mSharedJobs[NModCon::kD_Count];
  NJobSystem::CJobSubgraph mJobs;
  CModConManagerPreRenderForContextData mData;
};
CHECK_SIZEOF(CModConManager, 0xc0);
