#pragma once

#include "Kyoto/Graphics/CModelDataSourceStorage.hpp"
#include "Kyoto/Graphics/CRenderWorldModel.hpp"
#include "Kyoto/Graphics/CRenderable.hpp"
#include "Kyoto/Graphics/TReadyModelToken.hpp"
#include "Kyoto/Materials/CBakedLightingAtlasMaterialLookupData.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFrustumPlanes;
class CGraphicsDeviceContext;
class CMaterialInstance;
class CModelRenderableDrawContext;
class CRenderSceneNode;
class CSceneRenderBins;
class CSceneRenderSort;
class IObjectStore;
struct SSceneRenderSortEntry;

// A room's own model, of which each mesh is drawn or left out on its own. The names of the fields are guesses.
class CWorldModelRenderable : public CRenderable {
public:
  CWorldModelRenderable(const CTransform4f& xf, IObjectStore& store, const CObjectId& model,
                        const CObjectId& requester, const NBakedLighting::SAtlasLookup& atlas);
  ~CWorldModelRenderable() override;
  const CAABox& GetLocalBounds() const override;

  void UpdateModelReadiness(CScene& scene);
  void Simulate(float dt);
  void PreRenderForScene();
  void PreRenderForFirstVisible(const CScene& scene);
  void PreRenderForContext(const CScene& scene, const CSceneRenderContext& renderContext,
                           const CFrustumPlanes& planes, CSceneRenderBins& bins);

  bool HasSortedMeshes(uint lod) const;
  void AddUnsortedMeshes(CSceneRenderSort& sort, EMeshGroup group, const CRenderSceneNode& node);
  void AddSortedMeshes(CSceneRenderSort& sort, const CRenderSceneNode& node);
  void AddAllMeshes(CSceneRenderSort& sort, const CRenderSceneNode& node, CAABox* bounds);
  const CAABox* GetSortEntryMeshLocalBounds(const SSceneRenderSortEntry& entry) const;

  void RenderUnsorted(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                      CModelRenderableDrawContext& drawContext, uchar group) const;
  void RenderZPassEntry(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                        const SSceneRenderSortEntry& entry) const;
  void RenderSortEntry(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                       CModelRenderableDrawContext& drawContext, const SSceneRenderSortEntry& entry,
                       uchar group) const;
  void RenderSortEntryNoState(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                              CModelRenderableDrawContext& drawContext, const SSceneRenderSortEntry& entry,
                              uchar group) const;

  // The names are guesses.
  inline const CRenderWorldModel* GetRenderModel() const { return mModel.Get(); }
  inline bool IsReady() const { return GetRenderModel() != nullptr; }
  inline void SetBoundPadding(const CVector3f& padding) { mBoundPadding = padding; }
  inline void ClearBoundPadding() { mBoundPadding.clear(); }
  inline CAABox GetPaddedLocalBounds() const {
    const CAABox& bounds = CWorldModelRenderable::GetLocalBounds();
    return mBoundPadding.valid() ? bounds.MakePaddedAABox(*mBoundPadding) : bounds;
  }
  template < typename T >
  inline void SetReadyCallback(T* listener, void (T::*onReady)(const CWorldModelRenderable&)) {
    mListener = reinterpret_cast< CReadyListener* >(listener);
    mOnReady = reinterpret_cast< void (CReadyListener::*)(CWorldModelRenderable&) >(onReady);
    x168_ = nullptr;
  }

private:
public:
  // Meshes that are drawn together, by the numbers of their groups. The name is a guess, as are those of what follows.
  class CSortedMeshGroups {
  public:
    typedef rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 > TAllocator;

    inline void clear() {
      mGroups.clear();
      mMeshes.clear();
    }
    inline void reserve_back(uint groups, uint meshes) {
      mGroups.reserve_back(groups);
      mMeshes.reserve_back(meshes);
    }
    inline void AddGroup(uint group) { mGroups.push_back(SGroup(group, uint(mMeshes.size()))); }
    inline void AddMesh(ushort mesh) { mMeshes.push_back(mesh); }
    inline ushort GetLastIndex() const { return ushort(mGroups.size() - 1); }
    inline ushort GetFirstMeshOfLast() const { return mMeshes[mGroups.back().mFirst]; }
    inline ushort GetFirst(ushort index) const { return ushort(mGroups[index].mFirst); }
    inline ushort GetEnd(ushort index) const {
      const uint next = uint(index) + 1;
      return ushort(next == uint(mGroups.size()) ? uint(mMeshes.size()) : mGroups[next].mFirst);
    }
    inline ushort GetMesh(ushort i) const { return mMeshes[i]; }

  private:
    struct SGroup {
      inline SGroup(uint group, uint first) : mGroup(group), mFirst(first) {}

      uint mGroup;
      uint mFirst; // of mMeshes
    };

    rstl::vector< SGroup, TAllocator > mGroups;
    rstl::vector< ushort, TAllocator > mMeshes;
  };

private:
  // What the last camera saw.
  struct SVisData {
    struct SListedMesh {
      ushort mMesh;
      SListedMesh* mNext;
    };

    inline SVisData() : mListed(0), mGroupsFound(0) {}

    rstl::vector< SListedMesh, CSortedMeshGroups::TAllocator > mListedMeshes;
    rstl::vector< SListedMesh*, CSortedMeshGroups::TAllocator > mLists; // one for each group
    uint mListed;
    uint mGroupsFound;
    CSortedMeshGroups mGroups;
  };
  CHECK_SIZEOF(SVisData, 0x48);

  void AddMeshRangeToSortBin(CSceneRenderSort& sort, const CRenderSceneNode& node, const CRenderWorldModel& model,
                             const rstl::memory_array< const ushort >& meshes, CAABox* bounds);
  void UpdateVis(const CRenderWorldModel& model, const CFrustumPlanes& planes,
                 const CSceneRenderContext& renderContext);
  void UpdateVisDataWithMeshDetails(const CRenderWorldModel& model, const CFrustumPlanes& planes,
                                    const CSceneRenderContext& renderContext);
  CAABox GetMeshBounds(const CRenderWorldModel& model, int mesh) const;
  const CAABox& GetMeshLocalBounds(const CRenderWorldModel& model, int mesh) const;
  float GetMeshSortBias(const CRenderWorldModel& model, int mesh) const;
  void BindBakedLightingMaterialData(CModelRenderableDrawContext& drawContext,
                                     const CSceneRenderContext& renderContext, uchar group) const;
  void LinkMaterialInstance(EPassType pass, const CModelRenderableDrawContext& drawContext, const CAABox* bounds,
                            const CMaterialInstanceData* meshData, CMaterialInstance& instance) const;
  void LinkPerMeshData(uint mesh, CMaterialInstance& instance) const;
  void RenderMesh(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                  const CRenderModel& model, const CRenderMesh& mesh, CMaterialInstance& instance) const;
  void RenderTwoSidedMesh(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                          const CRenderModel& model, const CRenderMesh& mesh, CMaterialInstance& instance) const;

  TReadyModelToken< CRenderWorldModel > mModel;
  rstl::vector< uint > mVisible; // a bit for each mesh
  rstl::vector< uint > mWhollyVisible;
  CModelDataSourceStorage mDataSources;
  rstl::optional_object< CVector3f > mBoundPadding;
  TMaterialInstanceData_TypedSingle< CBakedLightingAtlasMaterialLookupData > mAtlasData;
  rstl::single_ptr< SVisData > mVisData;
  bool mHasAtlas : 1;
  // Whom to tell when it is ready. The type and the names are guesses.
  class CReadyListener;
  CReadyListener* mListener;
  void (CReadyListener::*mOnReady)(CWorldModelRenderable& renderable);
  void* x168_;
};
CHECK_SIZEOF(CWorldModelRenderable, 0x170);
