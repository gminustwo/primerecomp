#include "Kyoto/Graphics/CWorldModelRenderable.hpp"

#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CModelRenderUtil.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawContext.hpp"
#include "Kyoto/Graphics/CModelRenderableDrawHelper.hpp"
#include "Kyoto/Graphics/CRenderOctree.hpp"
#include "Kyoto/Graphics/CRenderableModelDataSourceOwner.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/Graphics/CSceneRenderQuery.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Graphics/CScopedDrawState.hpp"
#include "Kyoto/Graphics/NDepthFx.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Threads/CThreadLocalStorageValues.hpp"

namespace {
// What the data of an entry in the sorted list says: which kind it is, and a mesh or a group of them.
enum ESortedKind { kSK_Mesh, kSK_Group };

inline uint MakeSortData(ESortedKind kind, ushort index) { return uint(index) << 1 | kind; }
inline ESortedKind GetSortKind(uint data) { return ESortedKind(data & 1); }
inline ushort GetSortIndex(uint data) { return ushort(data >> 1); }

struct SSortedDraws {
  inline SSortedDraws() : mFirstMesh(nullptr) {}

  const CRenderMesh* mFirstMesh; // the others look the same
  rstl::memory_array< const SDrawInstancedIndexedIndirectData > mDraws;
  SDrawInstancedIndexedIndirectData mSingle;
};

inline void SetDraw(SDrawInstancedIndexedIndirectData& draw, const CRenderMesh& mesh) {
  draw.mIndexCount = mesh.GetIndexCount();
  draw.mInstanceCount = 1;
  draw.mFirstIndex = mesh.GetFirstIndex();
  draw.mFirstVertex = 0;
  draw.mFirstInstance = 0;
}

// Whether any of the entry's meshes are drawn. The draws of a group are in the thread's scratch memory.
bool GatherDraws(const CSceneRenderQuery& query, const CRenderModel& model, ESortedKind kind, ushort index,
                 const CWorldModelRenderable::CSortedMeshGroups& groups, SSortedDraws& out) {
  const rstl::vector< CRenderMesh >& meshes = model.GetMeshes();
  switch (kind) {
  case kSK_Mesh: {
    const CRenderMesh& mesh = meshes[index];
    if (!query.MeshDrawFilterCheck(mesh.GetFlags())) {
      return false;
    }
    SetDraw(out.mSingle, mesh);
    out.mFirstMesh = &mesh;
    out.mDraws = rstl::memory_array< const SDrawInstancedIndexedIndirectData >(&out.mSingle, 1);
    return true;
  }
  case kSK_Group: {
    const ushort first = groups.GetFirst(index);
    const ushort end = groups.GetEnd(index);
    CScratchMemory* scratch = CThreadLocalStorageValues::ScratchMemory0();
    scratch->resize_uninitialized(ushort(end - first) * sizeof(SDrawInstancedIndexedIndirectData));
    SDrawInstancedIndexedIndirectData* const draws =
        reinterpret_cast< SDrawInstancedIndexedIndirectData* >(scratch->data());
    SDrawInstancedIndexedIndirectData* next = draws;
    for (ushort i = first; i < end; ++i) {
      const CRenderMesh& mesh = meshes[groups.GetMesh(i)];
      if (query.MeshDrawFilterCheck(mesh.GetFlags())) {
        SetDraw(*next++, mesh);
      }
    }
    if (next == draws) {
      return false;
    }
    out.mFirstMesh = &meshes[groups.GetMesh(first)];
    out.mDraws = rstl::memory_array< const SDrawInstancedIndexedIndirectData >(draws, uint(next - draws));
    return true;
  }
  }
  return false;
}

void RenderDraws(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext,
                 const CRenderModel& model, const SSortedDraws& draws, const CMaterialInstance& instance) {
  SMaterialDrawInfo info(drawContext.mTechnique, drawContext.mRenderContext->mPass, drawContext.mInstances,
                         drawContext.mInstanceCount, drawContext.mFirstInstance);
  const CRenderMesh& mesh = *draws.mFirstMesh;
  const CMaterial* material =
      model.SetupMaterialForRenderMesh(context, mesh, instance, &drawContext.mCustomInstance,
                                       drawContext.mRenderContext->mFallbackTechnique, info);
  if (material != nullptr) {
    const CGraphicsVertexBufferToken& vertexBuffer = model.GetVertexBuffer(mesh);
    const CGraphicsIndexBufferToken& indexBuffer = model.GetIndexBuffer(mesh);
    if (context.BindVertexBuffer(vertexBuffer) && context.BindIndexBuffer(indexBuffer)) {
      context.DrawInstancedIndexedPrimitivesMulti(EPrimitive(3), draws.mDraws);
      material->DetachMaterial(context, info);
    }
  }
}
} // namespace

CWorldModelRenderable::CWorldModelRenderable(const CTransform4f& xf, IObjectStore& store, const CObjectId& model,
                                             const CObjectId& requester, const NBakedLighting::SAtlasLookup& atlas)
: CRenderable(xf, TDrawFlags())
, mModel(TCachedToken< CRenderWorldModel >(store.GetObj(NModelFormat::build_world_model_tag(model, requester))))
, mAtlasData(skUnknownMaterialId, TMaterialFlags(), EMaterialDataId(0x2b), atlas)
, mVisData(NEW SVisData())
, mHasAtlas(false)
, mListener(nullptr)
, mOnReady(nullptr)
, x168_(nullptr) {}

CWorldModelRenderable::~CWorldModelRenderable() {}

void CWorldModelRenderable::Simulate(float dt) {
  if (GetRenderModel() != nullptr) {
    CRenderableModelDataSourceOwner owner(*this, mDataSources);
    mDataSources.Simulate(owner, dt);
    if (owner.GetBoundPadding().valid()) {
      mBoundPadding = owner.GetBoundPadding();
    }
  }
}

void CWorldModelRenderable::AddUnsortedMeshes(CSceneRenderSort& sort, EMeshGroup group,
                                              const CRenderSceneNode& node) {
  if (const CRenderWorldModel* model = GetRenderModel()) {
    AddMeshRangeToSortBin(sort, node, *model, model->GetMeshes(0, group), nullptr);
  }
}

void CWorldModelRenderable::AddMeshRangeToSortBin(CSceneRenderSort& sort, const CRenderSceneNode& node,
                                                  const CRenderWorldModel& model,
                                                  const rstl::memory_array< const ushort >& meshes, CAABox* bounds) {
  SVisData& vis = *mVisData;
  const ushort groupCount = model.GetSortGroupCount();
  vis.mListedMeshes.resize_uninitialized(uint(meshes.size()));
  vis.mListed = 0;
  vis.mLists.clear();
  vis.mLists.resize(groupCount);
  vis.mGroupsFound = 0;

  for (const ushort mesh : meshes) {
    if (!CRenderOctree::CheckVisBit(mVisible.data(), mesh)) {
      continue;
    }
    const CAABox box = GetMeshBounds(model, mesh);
    const ushort group = model.GetMeshSortGroups()[mesh];
    if (group == 0xffff) {
      sort.AddSortEntry(
          SSceneRenderSortEntry(&node, MakeSortData(kSK_Mesh, mesh), GetMeshSortBias(model, mesh), box));
    } else {
      SVisData::SListedMesh* listed = &vis.mListedMeshes[vis.mListed++];
      listed->mMesh = mesh;
      if (vis.mLists[group] == nullptr) {
        listed->mNext = nullptr;
        vis.mLists[group] = listed;
        ++vis.mGroupsFound;
      } else {
        listed->mNext = vis.mLists[group];
        vis.mLists[group] = listed;
      }
    }
    if (bounds != nullptr) {
      bounds->AccumulateBounds(box.GetMinPoint());
      bounds->AccumulateBounds(box.GetMaxPoint());
    }
  }

  if (vis.mGroupsFound == 0) {
    return;
  }
  vis.mGroups.reserve_back(vis.mGroupsFound, vis.mListed);
  for (uint i = 0; i < model.GetSortGroupCount(); ++i) {
    const SVisData::SListedMesh* listed = vis.mLists[i];
    if (listed == nullptr) {
      continue;
    }
    vis.mGroups.AddGroup(i);
    do {
      vis.mGroups.AddMesh(listed->mMesh);
      listed = listed->mNext;
    } while (listed != nullptr);
    const CAABox box = GetMeshBounds(model, vis.mGroups.GetFirstMeshOfLast());
    sort.AddSortEntry(SSceneRenderSortEntry(&node, MakeSortData(kSK_Group, vis.mGroups.GetLastIndex()), 0.f, box));
  }
}

void CWorldModelRenderable::AddSortedMeshes(CSceneRenderSort& sort, const CRenderSceneNode& node) {
  if (const CRenderWorldModel* model = GetRenderModel()) {
    AddMeshRangeToSortBin(sort, node, *model, model->GetMeshes(0, kMG_Sorted), nullptr);
  }
}

void CWorldModelRenderable::AddAllMeshes(CSceneRenderSort& sort, const CRenderSceneNode& node, CAABox* bounds) {
  if (const CRenderWorldModel* model = GetRenderModel()) {
    AddMeshRangeToSortBin(sort, node, *model, model->GetMeshes(0, kMG_All), bounds);
  }
}

bool CWorldModelRenderable::HasSortedMeshes(uint lod) const {
  const CRenderWorldModel* model = GetRenderModel();
  return model != nullptr && model->GetMeshes(lod, kMG_Sorted).size() != 0;
}

void CWorldModelRenderable::PreRenderForScene() {
  mVisData->mListedMeshes.clear();
  mVisData->mLists.clear();
  mVisData->mGroups.clear();
}

void CWorldModelRenderable::PreRenderForFirstVisible(const CScene& scene) {
  CRenderableModelDataSourceOwner owner(*this, mDataSources);
  mDataSources.PreRenderForFirstVisible(scene, owner);
}

void CWorldModelRenderable::PreRenderForContext(const CScene& scene, const CSceneRenderContext& renderContext,
                                                const CFrustumPlanes& planes, CSceneRenderBins& bins) {
  if (const CRenderWorldModel* model = GetRenderModel()) {
    UpdateVis(*model, planes, renderContext);
    CRenderableModelDataSourceOwner owner(*this, mDataSources);
    mDataSources.PreRenderForContext(scene, renderContext, owner);
    CModelRenderUtil::SetupPreRenderForContextFlags(bins, model->GetMaterialCache().GetTraits());
  }
}

void CWorldModelRenderable::UpdateVis(const CRenderWorldModel& model, const CFrustumPlanes& planes,
                                      const CSceneRenderContext& renderContext) {
  const CRenderOctree& octree = *model.GetOctree();
  if (mVisible.size() == 0) {
    mVisible.resize(octree.GetVisWordCount(), 0u);
    mWhollyVisible.resize(octree.GetVisWordCount(), 0u);
  } else {
    __builtin_memset(mVisible.data(), 0, mVisible.size() * sizeof(uint));
    if (mWhollyVisible.size() != 0) {
      __builtin_memset(mWhollyVisible.data(), 0, mWhollyVisible.size() * sizeof(uint));
    }
  }
  const CFrustumPlanes localPlanes =
      CFrustumPlanes::BuildTransformedUsing8Corners(mTransform.GetInverse(), planes);
  octree.CheckFrustumPlanes(mVisible, mWhollyVisible, localPlanes,
                            mBoundPadding.valid() ? &*mBoundPadding : nullptr);
  UpdateVisDataWithMeshDetails(model, localPlanes, renderContext);
}

void CWorldModelRenderable::RenderUnsorted(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                           CModelRenderableDrawContext& drawContext, uchar group) const {
  const CRenderWorldModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  BindBakedLightingMaterialData(drawContext, renderContext, group);
  CModelRenderableDrawHelper helper(context, drawContext);
  const EMeshGroup meshes =
      drawContext.mRenderContext->mRenderPass == CSceneRenderContext::kRP_2 ? kMG_Shadow : kMG_Unsorted;
  for (const ushort mesh : model->GetMeshes(0, meshes)) {
    if (CRenderOctree::CheckVisBit(mVisible.data(), mesh)) {
      helper.SetupStateForMesh_Unsorted(*model, mesh, true);
      CMaterialInstance& instance = helper.Instance();
      const CMaterialInstance::SMaterialInstanceLinkState links = instance.GetState();
      LinkPerMeshData(mesh, instance);
      RenderMesh(context, drawContext, *model, model->GetMeshes()[mesh], instance);
      instance.RestoreState(links);
    }
  }
}

void CWorldModelRenderable::BindBakedLightingMaterialData(CModelRenderableDrawContext& drawContext,
                                                          const CSceneRenderContext& renderContext,
                                                          uchar group) const {
  if (!mHasAtlas) {
    return;
  }
  const CBakedLightingManager* lighting = renderContext.mBakedLighting;
  if (lighting == nullptr) {
    return;
  }
  if (const CMaterialInstanceData* textures = lighting->GetTextureData(group)) {
    drawContext.mInstance.Append(textures);
    drawContext.mInstance.Append(&mAtlasData);
    drawContext.mInstance.Append(lighting->GetModulationColor());
  }
}

void CWorldModelRenderable::RenderMesh(CGraphicsDeviceContext& context,
                                       const CModelRenderableDrawContext& drawContext, const CRenderModel& model,
                                       const CRenderMesh& mesh, CMaterialInstance& instance) const {
  SMaterialDrawInfo info(drawContext.mTechnique, drawContext.mRenderContext->mPass, drawContext.mInstances,
                         drawContext.mInstanceCount, drawContext.mFirstInstance);
  model.SetupMaterialAndRenderMesh(context, mesh, instance, &drawContext.mCustomInstance,
                                   drawContext.mRenderContext->mFallbackTechnique, info);
}

CAABox CWorldModelRenderable::GetMeshBounds(const CRenderWorldModel& model, int mesh) const {
  return model.GetMeshBounds()[mesh].GetTransformedAABox(mTransform);
}

const CAABox& CWorldModelRenderable::GetMeshLocalBounds(const CRenderWorldModel& model, int mesh) const {
  return model.GetMeshBounds()[mesh];
}

float CWorldModelRenderable::GetMeshSortBias(const CRenderWorldModel& model, int mesh) const {
  return model.GetMeshSortBiases()[mesh];
}

// The octree only knows about its nodes: this looks at the meshes themselves.
void CWorldModelRenderable::UpdateVisDataWithMeshDetails(const CRenderWorldModel& model, const CFrustumPlanes& planes,
                                                         const CSceneRenderContext& renderContext) {
  const CSceneRenderQuery& query = *renderContext.mQuery;
  const CAABox* bounds = model.GetMeshBounds().data();
  const auto isInside = [&](uint mesh) {
    return mBoundPadding.valid() ? planes.BoxInFrustumPlanes(bounds[mesh].MakePaddedAABox(*mBoundPadding))
                                 : planes.BoxInFrustumPlanes(bounds[mesh]);
  };

  const uint words = uint(model.GetMeshes().size()) >> 5;
  uint first = 0;
  for (uint word = 0; word < words; ++word, first += 32) {
    uint visible = mVisible[word];
    if (visible == 0) {
      continue;
    }
    const uint wholly = mWhollyVisible[word];
    for (uint i = 0; i < 32; ++i) {
      const uint bit = 1u << i;
      if ((visible & bit) != 0) {
        if ((wholly & bit) == 0 && !isInside(first + i)) {
          visible &= ~bit;
        }
        if (!query.MeshDrawFilterCheck(model.GetMeshes()[first + i].GetFlags())) {
          visible &= ~bit;
        }
      }
    }
    mVisible[word] = visible;
  }

  uint visible = mVisible[words];
  if (visible != 0) {
    for (uint i = 0; first + i < uint(model.GetMeshes().size()); ++i) {
      const uint bit = 1u << i;
      if ((visible & bit) != 0) {
        if (!isInside(first + i)) {
          visible &= ~bit;
        }
        if (!query.MeshDrawFilterCheck(model.GetMeshes()[first + i].GetFlags())) {
          visible &= ~bit;
        }
      }
    }
    mVisible[words] = visible;
  }
}

void CWorldModelRenderable::RenderZPassEntry(CGraphicsDeviceContext& context,
                                             const CModelRenderableDrawContext& drawContext,
                                             const SSceneRenderSortEntry& entry) const {
  const CRenderWorldModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  SSortedDraws draws;
  if (!GatherDraws(*drawContext.mRenderContext->mQuery, *model, GetSortKind(entry.mData), GetSortIndex(entry.mData),
                   mVisData->mGroups, draws)) {
    return;
  }
  const ushort mesh = ushort(draws.mFirstMesh - model->GetMeshes().data());
  context.TransformCache().BindModelToWorld(mTransform);
  CModelRenderableDrawHelper helper(context, drawContext);
  helper.SetupStateForMesh_Unsorted(*model, mesh, true);
  CMaterialInstance& instance = helper.Instance();
  const CMaterialInstance::SMaterialInstanceLinkState links = instance.GetState();
  LinkPerMeshData(mesh, instance);
  RenderDraws(context, drawContext, *model, draws, instance);
  instance.RestoreState(links);
}

void CWorldModelRenderable::RenderSortEntry(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                                            CModelRenderableDrawContext& drawContext,
                                            const SSceneRenderSortEntry& entry, uchar group) const {
  const CRenderWorldModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  SSortedDraws draws;
  if (!GatherDraws(*drawContext.mRenderContext->mQuery, *model, GetSortKind(entry.mData), GetSortIndex(entry.mData),
                   mVisData->mGroups, draws)) {
    return;
  }
  context.TransformCache().BindModelToWorld(mTransform);
  BindBakedLightingMaterialData(drawContext, renderContext, group);
  CModelRenderableDrawHelper helper(context, drawContext);
  const ushort mesh = ushort(draws.mFirstMesh - model->GetMeshes().data());
  const NModelFormat::EMeshClass meshClass = model->GetMeshClass(mesh);
  if (NModelFormat::is_mesh_class_unsorted(meshClass)) {
    helper.SetupStateForMesh_Unsorted(meshClass, model->IsMeshTwoSided(mesh),
                                      model->GetMeshes()[mesh].GetFlags().Has(kMF_VertexBlend));
  } else if (NModelFormat::is_mesh_class_sorted(meshClass)) {
    const CAABox bounds = GetMeshBounds(*model, mesh);
    helper.SetupStateForMesh_Sorted(meshClass, model->IsMeshTwoSided(mesh), bounds);
  }
  LinkPerMeshData(mesh, helper.Instance());
  RenderDraws(context, drawContext, *model, draws, helper.Instance());
}

void CWorldModelRenderable::RenderSortEntryNoState(CGraphicsDeviceContext& context,
                                                   const CSceneRenderContext& renderContext,
                                                   CModelRenderableDrawContext& drawContext,
                                                   const SSceneRenderSortEntry& entry, uchar group) const {
  const CRenderWorldModel* model = GetRenderModel();
  if (model == nullptr) {
    return;
  }
  SSortedDraws draws;
  if (!GatherDraws(*drawContext.mRenderContext->mQuery, *model, GetSortKind(entry.mData), GetSortIndex(entry.mData),
                   mVisData->mGroups, draws)) {
    return;
  }
  const ushort mesh = ushort(draws.mFirstMesh - model->GetMeshes().data());
  context.TransformCache().BindModelToWorld(mTransform);
  BindBakedLightingMaterialData(drawContext, renderContext, group);
  CModelRenderableDrawHelper helper(context, drawContext);
  helper.SetupTwoSidedState(model->IsMeshTwoSided(mesh));
  LinkPerMeshData(mesh, helper.Instance());
  RenderDraws(context, drawContext, *model, draws, helper.Instance());
}

const CAABox* CWorldModelRenderable::GetSortEntryMeshLocalBounds(const SSceneRenderSortEntry& entry) const {
  const CRenderWorldModel* model = GetRenderModel();
  return model != nullptr ? &GetMeshLocalBounds(*model, GetSortIndex(entry.mData)) : nullptr;
}

const CAABox& CWorldModelRenderable::GetLocalBounds() const {
  const CRenderWorldModel* model = GetRenderModel();
  return model != nullptr ? model->GetBounds() : CAABox::skInvertedBox;
}

void CWorldModelRenderable::UpdateModelReadiness(CScene& scene) {
  if (mModel.Get() != nullptr || !mModel.mModel.TryToCache()) {
    return;
  }
  const CRenderWorldModel& model = *mModel.mModel.GetLast();
  if (!model.GetMaterialCache().IsReady()) {
    return;
  }
  CModelDataSourceInstance::TMaterials materials(ulong(model.GetMeshes().size()),
                                                 CMeshMaterialInstanceDataFramework());
  if (model.GetMaterialCache().AnyHasFlag(EMaterialFlag(0x14))) {
    mHasAtlas = mAtlasData.GetData().GetLookup().IsValid();
  }
  mDataSources.Rebuild(scene.ModelDataSourceManager(), model, materials);
  mModel.mReady = true;
  if (mListener != nullptr || mOnReady != nullptr) {
    (mListener->*mOnReady)(*this);
  }
}

void CWorldModelRenderable::LinkMaterialInstance(EPassType pass, const CModelRenderableDrawContext& drawContext,
                                                 const CAABox* bounds, const CMaterialInstanceData* meshData,
                                                 CMaterialInstance& instance) const {
  instance.Append(&drawContext.mInstance);
  if (pass == kPT_Color && !drawContext.mNoDepthFx) {
    NDepthFx::inject_volumetric_depth_fx_data(*drawContext.mRenderContext, bounds->GetTransformedAABox(mTransform),
                                              instance);
  }
  instance.Append(meshData);
}

void CWorldModelRenderable::LinkPerMeshData(uint mesh, CMaterialInstance& instance) const {
  instance.Append(&mDataSources.GetMeshMaterialData()[mesh]);
}

void CWorldModelRenderable::RenderTwoSidedMesh(CGraphicsDeviceContext& context,
                                               const CModelRenderableDrawContext& drawContext,
                                               const CRenderModel& model, const CRenderMesh& mesh,
                                               CMaterialInstance& instance) const {
  CScopedCullMode cullMode(context, kCM_None);
  RenderMesh(context, drawContext, model, mesh, instance);
}
