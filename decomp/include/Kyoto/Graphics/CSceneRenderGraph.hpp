#pragma once

#include "Kyoto/Graphics/NSceneRenderGraphs.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Threads/CJob.hpp"
#include "Kyoto/Threads/CJobSubgraph.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsDeviceContextCache;
class CScene;
class CSceneRenderContext;

namespace NScene {
// What somebody wants to have drawn along with the scene. The names of the types and fields are guesses.
struct SRenderUnsortedCustom {
  typedef void (*FRender)(const CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                          void* user);
  typedef void (*FRenderConcurrent)(const CScene& scene, CGraphicsDeviceContext& context,
                                    const CSceneRenderContext& renderContext, uint, uint, void* user);

  SRenderUnsortedCustom(FRender render, FRenderConcurrent renderConcurrent, void* user);

  FRender mRender;
  FRenderConcurrent mRenderConcurrent;
  void* mUser;
};
CHECK_SIZEOF(SRenderUnsortedCustom, 0x18);
} // namespace NScene

// What the jobs of a pass work with. The names of the fields are guesses.
struct CSceneRenderGraphData {
  CSceneRenderGraphData();
  CSceneRenderGraphData(const CScene* scene, CGraphicsDeviceContext* context, CSceneRenderContext* renderContext,
                        EMaterialPass pass, EMaterialTechnique technique, NScene::SRenderUnsortedCustom* custom);

  const CScene* mScene;
  CGraphicsDeviceContext* mContext;
  CSceneRenderContext* mRenderContext;
  EMaterialPass mPass;
  EMaterialTechnique mTechnique;
  NScene::SRenderUnsortedCustom* mCustom;
};
CHECK_SIZEOF(CSceneRenderGraphData, 0x28);

// The jobs that draw one pass of a scene, some of them at the same time. The names of the fields are guesses.
class CSceneRenderGraph {
public:
  typedef const NJobSystem::EJobResult (*FJob)(void*); // the name is a guess

  // That many jobs with the first function in any order, then one with the second.
  CSceneRenderGraph(const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts, FJob concurrentJob, uint count,
                    FJob sequentialJob, void* user, TFunctorR< void > begin, TFunctorR< void > end);
  virtual ~CSceneRenderGraph();

  void StartRenderGroup();
  void EndRenderGroup();
  void ResetData(const CSceneRenderGraphData& data);
  void ResetForJobbedRun();

protected:
  NJobSystem::CJobSubgraph mJobs;
  rstl::strong_ptr< NJobSystem::CJobGroup > mConcurrentJobs;
  rstl::ncrc_ptr< CGraphicsDeviceContextCache > mContexts;
  CSceneRenderGraphData mData;
  rstl::optional_object< NSceneRenderGraphs::SContext > mPass; // while its jobs run
  int mNextJob;
};
CHECK_SIZEOF(CSceneRenderGraph, 0x2f8);

class CSceneRenderUnsortedGraph : public CSceneRenderGraph {
public:
  explicit CSceneRenderUnsortedGraph(const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts);
  ~CSceneRenderUnsortedGraph() override {}
  void Render(const CSceneRenderGraphData& data);

private:
  static const NJobSystem::EJobResult RenderNonInstanced_Concurrent(void* user);
  static const NJobSystem::EJobResult RenderNonInstanced_Sequential(void* user);
};
CHECK_SIZEOF(CSceneRenderUnsortedGraph, 0x2f8);

class CSceneRenderZPassGraph : public CSceneRenderGraph {
public:
  explicit CSceneRenderZPassGraph(const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts);
  ~CSceneRenderZPassGraph() override {}
  void Render(const CSceneRenderGraphData& data);

private:
  static const NJobSystem::EJobResult RenderNonInstanced_Concurrent(void* user);
  static const NJobSystem::EJobResult RenderNonInstanced_Sequential(void* user);
};
CHECK_SIZEOF(CSceneRenderZPassGraph, 0x2f8);
