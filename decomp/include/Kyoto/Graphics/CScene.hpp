#pragma once

#include "Kyoto/Animation/CAnimTime.hpp"
#include "Kyoto/Graphics/CCameraSceneNode.hpp"
#include "Kyoto/Graphics/CContextSceneNode.hpp"
#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "Kyoto/Graphics/CRenderSceneNode.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/ISceneNode.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBakedLightingManager;
class CContextSceneNodeBuilder;
class CGraphicsDeviceContext;
class CGraphicsDeviceContextCache;
class CMaterialInstanceData;
class CModConManager;
class CModelDataSourceManager;
class CReflectionProbeManager;
class CRenderSceneNodeBuilder;
class CSceneDecalManager;
class CSceneLightCache;
class CSceneNodeHandle;
class CSceneNodeMsg;
class CSceneNodeTransitions;
class CSceneRenderContext;
class CSceneRenderInstancedManager;
class CSceneRenderQuery;
class CSceneRenderQueryResult;
class CSceneTransferLock;
class CSceneVertexBlendManager;
class ISceneGameData;
class ISceneNodeBuilder;
class ISceneNodeHandle;

namespace NJobSystem {
class CJob;
class CJobManager;
} // namespace NJobSystem
namespace NRenderDecal {
class CShadowDecalManager;
}
namespace NScene {
struct SPreRenderForContextCustom;
struct SRenderUnsortedCustom;
} // namespace NScene
namespace NTerrainClutter {
class CTerrainClutterManager;
}

// The nodes of one scene, on the graphics thread's side. Nodes that are on are in lists by a number that the game's side
// gives them: the scene draws list 0, the others are drawn when somebody asks for them. The names of the fields are
// guesses.
class CScene {
public:
  typedef CRenderSceneNode::TNodeId TRenderNodeId; // the names are guesses
  typedef CLightSceneNode::TNodeId TSmallNodeId;
  typedef rstl::tracked_allocator< (IAllocator::ECategory)7, (IAllocator::EHint)0, 8 > TAllocator;

  CScene(const rstl::ncrc_ptr< CSceneTransferLock >& lock,
         const rstl::ncrc_ptr< CGraphicsDeviceContextCache >& contexts, ISceneGameData* (*gameDataBuilder)(CScene&));
  ~CScene();

  void AddSceneNode(CSceneNodeHandle& handle, const ISceneNodeBuilder& builder);
  // The caller may still need it.
  rstl::rc_ptr< CSceneNode > RemoveNode(CSceneNodeHandle& handle);
  void DeliverSceneNodeMsg(const ISceneNodeHandle& handle, const CSceneNodeMsg& msg);
  CSceneNode* SceneNodeFromHandle(const ISceneNodeHandle& handle);

  void AddRenderNodeToList(CRenderSceneNode& node, ushort list);
  void RemoveRenderNodeFromAllLists(CRenderSceneNode& node);
  void AddLightNodeToList(CLightSceneNode& node, ushort list);
  void RemoveLightNodeFromAllLists(CLightSceneNode& node);
  void AddContextNodeToList(CContextSceneNode& node, ushort list);
  void RemoveContextNodeFromAllLists(CContextSceneNode& node);
  void MarkStaticLightChange();

  void PullNodeTransferData(CSceneNodeTransitions& transitions);
  void PostPullUpdate();
  void SimulateScene(float dt);

  CRenderSceneNode* RenderNodeById(TRenderNodeId id);
  const CRenderSceneNode* GetRenderNodeById(TRenderNodeId id) const;
  CRenderSceneNode* RenderNodeByHandle(const ISceneNodeHandle& handle);
  const CRenderSceneNode* GetRenderNodeByHandle(const ISceneNodeHandle& handle) const;
  bool RenderListHasEntries(ushort list) const;
  CRenderSceneNode* FirstActiveRenderNodeByListId(ushort list);
  const CRenderSceneNode* GetFirstActiveRenderNodeByListId(ushort list) const;

  void ProcessQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result);
  void ProcessRenderQueryFromList(ushort list, const CSceneRenderQuery& query, CSceneRenderQueryResult& result);
  void ProcessQueryFromHandles(const rstl::vector< rstl::rc_ptr< ISceneNodeHandle >, TAllocator >& handles,
                               CSceneRenderQueryResult& result);

  void PreRenderForContext(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           NScene::SPreRenderForContextCustom* custom);
  void PreRenderForContext(ushort list, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           NScene::SPreRenderForContextCustom* custom);
  void PreRenderForContext(const CSceneRenderQueryResult& nodes, CGraphicsDeviceContext& context,
                           CSceneRenderContext& renderContext);

  void RenderAll(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                 EMaterialTechnique technique) const;
  void RenderUnsorted(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext, EMaterialTechnique technique,
                      NScene::SRenderUnsortedCustom* custom) const;
  void RenderSorted(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                    EMaterialTechnique technique) const;
  void RenderZPass(CGraphicsDeviceContext& context, ushort list, CSceneRenderContext& renderContext) const;
  // Along with things of somebody else: groups of them, each with its distance, side of the plane and number of things.
  void RenderSortedWithCustom(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                              EMaterialTechnique technique, rstl::memory_array< const float > distances,
                              rstl::memory_array< const NSceneRenderSort::ESortType > types,
                              rstl::memory_array< const ushort > counts, uint total,
                              void (*render)(void* user, uint first, uint count), void* user) const;
  void RenderDelayedSorted(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           EMaterialTechnique technique) const;
  void RenderDepthFxSorted(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                           EMaterialTechnique technique) const;

  CCameraSceneNode* DrawCamera();
  const CCameraSceneNode* GetDrawCamera() const;
  CCameraSceneNode* CullCamera();
  const CCameraSceneNode* GetCullCamera() const;

  CLightSceneNode* LightNodeById(TSmallNodeId id);
  const CLightSceneNode* GetLightNodeById(TSmallNodeId id) const;
  CLightSceneNode* LightNodeByHandle(const ISceneNodeHandle& handle);
  const CLightSceneNode* GetLightNodeByHandle(const ISceneNodeHandle& handle) const;
  CSceneLightCache& LightCache();
  const CSceneLightCache& GetLightCache() const;
  const CColor4f& GetAmbientLight() const;
  CColor4f GetBakedAmbientLight() const;
  void SetFullBright(bool on);
  void SetPureBlack(bool on);
  void EnableBakedLighting(bool on);

  float GetModularSimulationTime() const;
  static float ComputeModularSimulationTimeFromRawTime(float time);

  inline CModConManager& ModConManager() { return *mModConManager; } // the name is a guess
  inline CModelDataSourceManager& ModelDataSourceManager() { return *mModelDataSourceManager; } // this one too
  ISceneGameData* SceneGameDataInterfacePtr();
  const ISceneGameData* GetSceneGameDataInterfacePtr() const;

  CContextSceneNode* ContextNodeByNodeId(TSmallNodeId id);
  const CContextSceneNode* GetContextNodeByNodeId(TSmallNodeId id);
  CContextSceneNode* ContextNodeByHandle(const ISceneNodeHandle& handle);
  const CContextSceneNode* GetContextNodeByHandle(const ISceneNodeHandle& handle) const;
  CContextSceneNode* FirstActiveContextNodeByListId(ushort list);
  const CContextSceneNode* GetFirstActiveContextNodeByListId(ushort list) const;

  NJobSystem::CJobManager& JobManager() const;
  void AddSceneJob(NJobSystem::CJob& job) const;
  void AddSceneJobAndWait(NJobSystem::CJob& job) const;
  void AddSceneJobAndWait_SingleThreaded(NJobSystem::CJob& job) const;

  rstl::rc_ptr< CMaterialInstanceData > GetVertexPaintMaterial() const;

  // The names are guesses.
  inline CBakedLightingManager* GetBakedLightingManager() const { return mBakedLightingManager.get(); }
  inline NRenderDecal::CShadowDecalManager* GetShadowDecalManager() const { return mShadowDecalManager.get(); }
  inline CSceneRenderInstancedManager* GetRenderInstancedManager() const { return mRenderInstancedManager.get(); }
  inline CSceneDecalManager& DecalManager() const { return *mDecalManager; }
  inline CSceneDecalManager& ShotDecalManager() const { return *mDecalManager2; } // the name is a guess
  inline CSceneVertexBlendManager& VertexBlendManager() const { return *mVertexBlendManager; }
  inline CReflectionProbeManager& ReflectionProbeManager() const { return *mReflectionProbeManager; }
  inline NTerrainClutter::CTerrainClutterManager& TerrainClutterManager() const { return *mTerrainClutterManager; }
  inline void SetAmbientList(ushort list) { mAmbientList = list; }

private:
  template < typename T >
  using TNodeList = rstl::intrusive_list<
      rstl::intrusive_member_hook_accessor< T, rstl::intrusive_list_hook< T, 0, true >, &T::mSceneListHook > >;

  template < typename TId, typename T >
  struct SNodeList {
    inline SNodeList(TId id, TNodeList< T >* list) : mId(id), mList(list) {}
    inline SNodeList(SNodeList&& other) : mId(other.mId), mList(rstl::move(other.mList)) {}

    TId mId;
    rstl::single_ptr< TNodeList< T > > mList;
  };

  template < typename TId, typename T >
  class CNodeLists {
  public:
    typedef rstl::vector< SNodeList< TId, T >, TAllocator > TLists;

    SNodeList< TId, T >& FindOrCreateListForIdentifier(TId id);

    // The game inlines these; the names are guesses.
    inline SNodeList< TId, T >* Find(TId id) {
      for (typename TLists::iterator it = mLists.begin(); it != mLists.end(); ++it) {
        if (it->mId == id) {
          return &*it;
        }
      }
      return nullptr;
    }
    inline const SNodeList< TId, T >* Find(TId id) const { return const_cast< CNodeLists* >(this)->Find(id); }

    TLists mLists;
  };

  struct CSceneRenderGraphCollection;

  void AddRenderNodeFromBuilder(CSceneNodeHandle& handle, const CRenderSceneNodeBuilder& builder);
  void AddCameraNodeFromBuilder(CSceneNodeHandle& handle, const CCameraSceneNodeBuilder& builder);
  void AddLightNodeFromBuilder(CSceneNodeHandle& handle, const CLightSceneNodeBuilder& builder);
  void AddContextNodeFromBuilder(CSceneNodeHandle& handle, const CContextSceneNodeBuilder& builder);
  CSceneNode* SceneNodeFromHandleByType(const ISceneNodeHandle& handle, ISceneNode::EType type);
  void RebuildLightCache();
  void RebuildCameraCache();
  void FinishPreRenderForContext(CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);

  CScene(const CScene&) = delete;
  CScene& operator=(const CScene&) = delete;

public:
  // Those of a list, also the ones not in use. The name is a guess.
  inline const TNodeList< CContextSceneNode >* GetContextNodes(ushort list) const {
    const SNodeList< ushort, CContextSceneNode >* nodes = mContextLists.Find(list);
    return nodes != nullptr ? &*nodes->mList : nullptr;
  }

private:
  // An id's version says how often its place was given to a node.
  rstl::ncrc_ptr< CSceneTransferLock > mTransferLock;
  rstl::vector< rstl::rc_ptr< CRenderSceneNode >, TAllocator > mRenderNodes;
  rstl::vector< ushort, TAllocator > mRenderNodeVersions;
  CNodeLists< ushort, CRenderSceneNode > mRenderLists;
  TNodeList< CRenderSceneNode > mWaitingRenderNodes; // for a list, while the lists are being gone through
  rstl::vector< rstl::rc_ptr< CCameraSceneNode >, TAllocator > mCameras;
  rstl::vector< rstl::rc_ptr< CLightSceneNode >, TAllocator > mLights;
  rstl::vector< ushort, TAllocator > mLightVersions;
  CNodeLists< ushort, CLightSceneNode > mLightLists;
  TNodeList< CLightSceneNode > mWaitingLights;
  rstl::single_ptr< CSceneLightCache > mLightCache;
  rstl::vector< rstl::rc_ptr< CContextSceneNode >, TAllocator > mContextNodes;
  rstl::vector< ushort, TAllocator > mContextNodeVersions;
  CNodeLists< ushort, CContextSceneNode > mContextLists;
  TNodeList< CContextSceneNode > mWaitingContextNodes;
  ushort mAmbientList; // of the context nodes with the light from everywhere
  rstl::rc_ptr< CCameraSceneNode > mDrawCamera;
  rstl::rc_ptr< CCameraSceneNode > mCullCamera;
  int mStaticLightChanges;
  bool mStaticLightsChanged;
  bool mListsMayChange;
  rstl::single_ptr< CSceneRenderInstancedManager > mRenderInstancedManager;
  rstl::single_ptr< CModelDataSourceManager > mModelDataSourceManager;
  rstl::ncrc_ptr< CSceneVertexBlendManager > mVertexBlendManager;
  rstl::single_ptr< CSceneDecalManager > mDecalManager;
  rstl::single_ptr< CSceneDecalManager > mDecalManager2; // for CDecalContextSceneNodeMPT
  rstl::single_ptr< CModConManager > mModConManager;
  rstl::single_ptr< CReflectionProbeManager > mReflectionProbeManager;
  rstl::single_ptr< CBakedLightingManager > mBakedLightingManager;
  rstl::single_ptr< NRenderDecal::CShadowDecalManager > mShadowDecalManager;
  rstl::single_ptr< NTerrainClutter::CTerrainClutterManager > mTerrainClutterManager;
  rstl::single_ptr< CSceneRenderGraphCollection > mRenderGraphs;
  rstl::single_ptr< ISceneGameData > mGameData;
  CAnimTime mSimulationTime;
};
CHECK_SIZEOF(CScene, 0x1a0);
