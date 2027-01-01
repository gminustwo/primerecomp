#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CDrawFilter.hpp"
#include "Kyoto/Graphics/CSceneNode.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CAABox;
class CFrustumPlanes;
class CGraphicsDeviceContext;
class CRenderSceneNodeCreateData;
class CRenderable;
class CSceneRenderBins;
class CSceneRenderContext;
class CSceneRenderQuery;
class CSceneRenderQueryResult;
class IRenderSceneNodeCustomData;
struct SSceneRenderSortEntry;

// What the game's side leaves for a node that is drawn. The node looks at it once a picture. The fields' names are
// guesses.
class CRenderSceneNodeData {
public:
  CRenderSceneNodeData();
  virtual ~CRenderSceneNodeData();

  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  CTransform4f mTransform;
  TDrawFlags mDrawFlags;
  ushort mListId;
  bool mActive;
  uchar mGroupId;
};
CHECK_SIZEOF(CRenderSceneNodeData, 0x40);
CHECK_OFFSETOF(CRenderSceneNodeData, mDrawFlags, 0x38);
CHECK_OFFSETOF(CRenderSceneNodeData, mActive, 0x3c);

// A node that is drawn. A scene first asks its nodes which of them a picture needs, has them get ready (what is
// "concurrent" may run on several threads), and then draws what they have put in its bins. The names of the fields are
// guesses, except the hook's.
class CRenderSceneNode : public CSceneNode {
public:
  typedef CValueVersionId< uint, uint, ushort, 24, 8 > TNodeId;

  CRenderSceneNode(TNodeId id, const CRenderSceneNodeCreateData& createData,
                   const rstl::ncrc_ptr< CRenderSceneNodeData >& data);
  ~CRenderSceneNode() override;
  void PullTransferData(CScene& scene) override;

  virtual void ProcessRenderQuery(const CSceneRenderQuery& query, CSceneRenderQueryResult& result);
  virtual void Simulate(CScene& scene, float dt);
  virtual void PreRenderForScene(CScene& scene);
  virtual void PreRenderForContext(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext);
  virtual void PreRenderForContextConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                             const CSceneRenderContext& renderContext, CSceneRenderBins& bins);
  virtual void RenderUnsortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                   CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const;
  virtual void RenderUnsortedEntryConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                             const CSceneRenderContext& renderContext,
                                             const SSceneRenderSortEntry& entry) const;
  virtual void RenderDepthSortedEntry(const CScene& scene, CGraphicsDeviceContext& context,
                                      CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const;
  virtual void RenderZPass(const CScene& scene, CGraphicsDeviceContext& context,
                           const CSceneRenderContext& renderContext, const SSceneRenderSortEntry& entry) const;
  virtual void PreRenderForContextCustom(CScene& scene, CGraphicsDeviceContext& context,
                                         CSceneRenderContext& renderContext, IRenderSceneNodeCustomData* data,
                                         CSceneRenderBins& bins);
  virtual void PreRenderForContextCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                                   const CSceneRenderContext& renderContext,
                                                   IRenderSceneNodeCustomData* data, CSceneRenderBins& bins);
  virtual void RenderUnsortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                    CSceneRenderContext& renderContext, const IRenderSceneNodeCustomData* data) const;
  virtual void RenderUnsortedCustomConcurrent(const CScene& scene, CGraphicsDeviceContext& context,
                                              const CSceneRenderContext& renderContext,
                                              const IRenderSceneNodeCustomData* data) const;
  virtual void RenderDepthSortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                       CSceneRenderContext& renderContext,
                                       const IRenderSceneNodeCustomData* data) const;
  virtual void RenderPrioritySortedCustom(const CScene& scene, CGraphicsDeviceContext& context,
                                          const CSceneRenderContext& renderContext,
                                          const IRenderSceneNodeCustomData* data) const;
  virtual const CAABox& GetBounds() const = 0;
  virtual const CTransform4f& GetTransform() const = 0;
  virtual float GetDepthBias() const { return 0.f; }

  const CFrustumPlanes& GetFrustumForNode(const CSceneRenderQuery& query) const;
  bool CheckNodePassesQuery(const CSceneRenderQuery& query, const CAABox& bounds) const;
  bool CheckNodePassesQuery(const CSceneRenderQuery& query, TDrawFlags flags, const CAABox& bounds) const;
  bool CheckNodePassesQuery(const CSceneRenderQuery& query, const CRenderable& renderable) const;

  // The names are guesses.
  inline bool IsActive() const { return mActive; }
  inline bool IsPreRendered() const { return mPreRendered; }
  inline void SetPreRendered() { mPreRendered = true; }
  inline TNodeId GetId() const { return mId; }
  inline uchar GetGroupId() const { return mGroupId; }

  rstl::intrusive_list_hook< CRenderSceneNode, 0, true > mSceneListHook;

protected:
  friend class CScene;

  rstl::ncrc_ptr< CRenderSceneNodeData > mData;
  TNodeId mId;
  ushort mListId;
  ushort mListIndex; // the scene's
  uchar mGroupId;
  bool mActive : 1;
  bool mPreRendered : 1;
  bool x31_2_ : 1;
};
CHECK_SIZEOF(CRenderSceneNode, 0x38);
