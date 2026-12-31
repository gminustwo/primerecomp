#pragma once

#include "Kyoto/Graphics/CConcurrentSceneRenderBins.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Threads/CJobSubgraph.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsDeviceContextCache;
class CScene;
class CSceneRenderContext;

namespace NScene {
// What somebody wants to have made ready along with the scene. The names of the types and fields are guesses.
struct SPreRenderForContextCustom {
  typedef void (*FPreRender)(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                             void* user);
  typedef void (*FPreRenderConcurrent)(const CScene& scene, CGraphicsDeviceContext& context,
                                       const CSceneRenderContext& renderContext, CSceneRenderBins& bins, uint, uint,
                                       void* user);

  SPreRenderForContextCustom(FPreRender preRender, FPreRenderConcurrent preRenderConcurrent, void* user);

  FPreRender mPreRender;
  FPreRenderConcurrent mPreRenderConcurrent;
  void* mUser;
};
CHECK_SIZEOF(SPreRenderForContextCustom, 0x18);
} // namespace NScene

typedef rstl::intrusive_list< rstl::intrusive_member_hook_accessor<
    CRenderSceneNode, rstl::intrusive_list_hook< CRenderSceneNode, 0, true >, &CRenderSceneNode::mSceneListHook > >
    TRenderSceneNodeList; // the name is a guess

// What the jobs work with. The names of the fields are guesses.
struct CScenePreRenderForContextGraphData {
  inline CScenePreRenderForContextGraphData()
  : mScene(nullptr)
  , mContext(nullptr)
  , mCamera(CTransform4f::skIdentity)
  , mRenderContext(nullptr)
  , mNodes(nullptr)
  , mCustom(nullptr) {}
  CScenePreRenderForContextGraphData(const CScene* scene, const CGraphicsDeviceContext* context,
                                     CSceneRenderContext* renderContext, TRenderSceneNodeList* nodes,
                                     NScene::SPreRenderForContextCustom* custom, const CTransform4f& camera);

  const CScene* mScene;
  const CGraphicsDeviceContext* mContext;
  CTransform4f mCamera;
  CSceneRenderContext* mRenderContext;
  TRenderSceneNodeList* mNodes;
  NScene::SPreRenderForContextCustom* mCustom;
};
CHECK_SIZEOF(CScenePreRenderForContextGraphData, 0x58);

// The jobs that get a scene's nodes ready for a picture. The names of the fields are guesses.
class CScenePreRenderForContextGraph {
public:
  typedef TRenderSceneNodeList TNodeList;

  explicit CScenePreRenderForContextGraph(const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts);
  ~CScenePreRenderForContextGraph();

  void PreRender(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext, TNodeList& nodes,
                 NScene::SPreRenderForContextCustom* custom, const CTransform4f& camera);
  void PreRenderJustModCon(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);

private:
  static const NJobSystem::EJobResult PreRenderSceneNodes_Concurrent(void* user);

  void ResetData(const CScenePreRenderForContextGraphData& data);
  void ResetForJobbedRun();
  void RenderSynchronousNodes(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                              TNodeList& nodes, NScene::SPreRenderForContextCustom* custom);
  void MergeAndClearAuxRenderBins();
  void PreRenderModConInternal(CScene& scene, CSceneRenderContext& renderContext, bool concurrent);

  NJobSystem::CJobSubgraph_1Stage mJobs;
  rstl::ncrc_ptr< CGraphicsDeviceContextCache > mContexts;
  CScenePreRenderForContextGraphData mData;
  int mNextJob;
  CConcurrentSceneRenderBins mAuxBins;
};
CHECK_SIZEOF(CScenePreRenderForContextGraph, 0x1128);
