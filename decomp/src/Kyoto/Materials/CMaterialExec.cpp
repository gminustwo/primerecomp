#include "Kyoto/Materials/CMaterialExec.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CFileBasics.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/FileSystem/CGameFile.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Materials/CFeatureDefinitionCache.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialSharedBufferCache.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserve_more.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"

extern const CGuid skUnknownMaterialId;

// The classes and functions in this namespace have no names in the game: they are guesses.
namespace NMaterialExec {

static const uint kMaxTypes = 1024;
static const uint kUnknownType = -1;
static const uint kAnyHashId = -1;

class CMaterialConstruction : public IMaterialConstruction {
public:
  inline explicit CMaterialConstruction(const NMaterialArchive::SMaterialImportDesc& desc)
  : mMaterialId(desc.mMaterialId), mHashId(desc.mHashId), mInstalled(false) {}

  bool IsInstalled() const override { return __atomic_load_n(&mInstalled, __ATOMIC_ACQUIRE); }
  rstl::ncrc_ptr< CMaterial >& Material() override { return mMaterial; }
  void Install() override;

  inline bool IsFor(const NMaterialArchive::SMaterialImportDesc& desc) const {
    return mMaterialId == desc.mMaterialId && mHashId == desc.mHashId;
  }

private:
  CGuid mMaterialId;
  uint mHashId;
  rstl::ncrc_ptr< CMaterial > mMaterial;
  bool mInstalled;
};
CHECK_SIZEOF(CMaterialConstruction, 0x38);

struct SMaterialEntry {
  inline SMaterialEntry(uint hashId, const rstl::ncrc_ptr< CMaterial >& material)
  : mHashId(hashId), mMaterial(material) {}

  uint mHashId;
  rstl::ncrc_ptr< CMaterial > mMaterial;
};
CHECK_SIZEOF(SMaterialEntry, 0x18);
// The materials of one type. Nearly all types have one.
typedef rstl::growable_reserved_vector< SMaterialEntry, 1 > TMaterialEntries;

static rstl::ncrc_ptr< CMaterial > sNoMaterial;

// Every material there is, by the handle of its type.
class CMaterialCache {
public:
  inline CMaterialCache()
  : mTypes(kMaxTypes, CGuid::skInvalidGuidBase)
  , mEntries(kMaxTypes)
  , mTypeCount(0)
  , mTypeLock(32)
  , mConstructionLock(CMutex::kR_Yes)
  , mSharedBufferCache(rstl::allocate_ncrc_ptr< CMaterialSharedBufferCache >(
        rstl::tracked_allocator< IAllocator::ECategory(6), IAllocator::EHint(0), 8 >(),
        CMaterialSharedBufferCache::kS_Global, rstl::ncrc_ptr< IShaderSharedBufferCache >())) {}

  uint FindOrAddType(const CGuid& type);

  inline uint GetTypeCount() const { return __atomic_load_n(&mTypeCount, __ATOMIC_ACQUIRE); }
  inline const CGuid& GetType(uint handle) const { return mTypes[handle]; }
  inline TMaterialEntries& Entries(uint handle) { return mEntries[handle]; }
  inline TMaterialEntries* begin() { return mEntries.begin(); }
  inline TMaterialEntries* end() { return mEntries.begin() + GetTypeCount(); }
  inline uint FindType(const CGuid& type) const {
    const CGuid* const last = mTypes.begin() + GetTypeCount();
    const CGuid* const found = rstl::find(mTypes.begin(), last, type);
    return found == last ? kUnknownType : uint(found - mTypes.begin());
  }

  // The first one with any hash id.
  inline const rstl::ncrc_ptr< CMaterial >& GetMaterial(uint handle, uint hashId = kAnyHashId) {
    if (handle == uint(kInvalidMaterialHandle)) {
      return sNoMaterial;
    }
    const TMaterialEntries& entries = mEntries[handle];
    if (hashId == kAnyHashId) {
      return entries.empty() ? sNoMaterial : entries[0].mMaterial;
    }
    for (const SMaterialEntry& entry : entries) {
      if (entry.mHashId == hashId) {
        return entry.mMaterial;
      }
    }
    return sNoMaterial;
  }

  inline const rstl::ncrc_ptr< CMaterialSharedBufferCache >& GetSharedBufferCache() const {
    return mSharedBufferCache;
  }
  inline CMutex& ConstructionLock() { return mConstructionLock; }
  inline rstl::vector< rstl::rc_ptr< CMaterialConstruction > >& Constructions() {
    return mConstructions;
  }

private:
  rstl::reserved_vector< CGuid, kMaxTypes > mTypes;
  rstl::reserved_vector< TMaterialEntries, kMaxTypes > mEntries;
  uint mTypeCount;
  CSpinLock mTypeLock;
  CMutex mConstructionLock;
  rstl::vector< rstl::rc_ptr< CMaterialConstruction > > mConstructions;
  rstl::ncrc_ptr< CMaterialSharedBufferCache > mSharedBufferCache;
  NMaterialUtil::CFeatureDefinitionCache mFeatureDefinitions;
};
CHECK_SIZEOF(CMaterialCache, 0x14070);

static CMaterialCache* spCache;

uint CMaterialCache::FindOrAddType(const CGuid& type) {
  uint handle = FindType(type);
  if (handle != kUnknownType) {
    return handle;
  }
  mTypeLock.Lock();
  handle = FindType(type);
  if (handle == kUnknownType) {
    handle = GetTypeCount();
    mTypes[handle] = type;
    mEntries[handle] = TMaterialEntries();
    __atomic_fetch_add(&mTypeCount, 1, __ATOMIC_ACQ_REL);
  }
  mTypeLock.Unlock();
  return handle;
}

static CMaterialCache& GetCache() {
  if (spCache == nullptr) {
    spCache = NEW CMaterialCache();
  }
  return *spCache;
}

// Makes an empty place for it when there is none.
static rstl::ncrc_ptr< CMaterial >& MaterialPlace(uint handle, uint hashId) {
  if (handle == uint(kInvalidMaterialHandle)) {
    return sNoMaterial;
  }
  TMaterialEntries& entries = GetCache().Entries(handle);
  if (hashId == kAnyHashId) {
    return entries.empty() ? sNoMaterial : entries[0].mMaterial;
  }
  for (SMaterialEntry& entry : entries) {
    if (entry.mHashId == hashId) {
      return entry.mMaterial;
    }
  }
  rstl::reserve_more(entries, 1);
  entries.emplace_back(hashId, rstl::ncrc_ptr< CMaterial >());
  return entries.back().mMaterial;
}

static inline rstl::ncrc_ptr< CMaterial >& MaterialPlace(const CGuid& type, uint hashId) {
  return MaterialPlace(GetCache().FindOrAddType(type), hashId);
}

void CMaterialConstruction::Install() {
  const rstl::ncrc_ptr< CMaterial >& material = Material();
  MaterialPlace(material->GetType(), mHashId) = material;
  __atomic_store_n(&mInstalled, true, __ATOMIC_RELEASE);
}

static bool UpdateFromArchive(CInputStream& in) {
  NMaterialArchive::SMaterialImportState state;
  return NMaterialArchive::UpdateMaterialLibraryFromArchive(in, state, nullptr);
}

} // namespace NMaterialExec

using namespace NMaterialExec;

CMaterialExec::CMaterialImporter::~CMaterialImporter() {}

bool CMaterialExec::CMaterialImporter::Exec(NMaterialArchive::SMaterialImportDesc& material,
                                            const NMaterialArchive::SShaderImportRange& shaders) {
  const rstl::ncrc_ptr< CMaterial >& place = InitializeMaterial(material);
  if (shaders.mFirst < shaders.mEnd) {
    place->BuildFromArchive(material, shaders);
  }
  return true;
}

bool CMaterialExec::Initialize() {
  GetCache();
  return true;
}

bool CMaterialExec::Shutdown() {
  if (spCache != nullptr) {
    delete spCache;
    spCache = nullptr;
  }
  return true;
}

void CMaterialExec::DrawInstancedMesh(CGraphicsDeviceContext& context,
                                      const CGraphicsVertexBufferToken& vertexBuffer,
                                      const CGraphicsVertexBufferToken& instances,
                                      const CMaterialInstanceData& material, EPrimitive primitive,
                                      uint firstVertex, uint vertexCount, uint firstInstance,
                                      uint instanceCount, EMaterialTechnique technique) {
  const CMaterialInstance instance({&material});
  DrawInstancedMesh(context, vertexBuffer, instances, instance, primitive, firstVertex, vertexCount,
                    firstInstance, instanceCount, technique);
}

void CMaterialExec::DrawInstancedMesh(CGraphicsDeviceContext& context,
                                      const CGraphicsVertexBufferToken& vertexBuffer,
                                      const CGraphicsVertexBufferToken& instances,
                                      const CMaterialInstance& material, EPrimitive primitive,
                                      uint firstVertex, uint vertexCount, uint firstInstance,
                                      uint instanceCount, EMaterialTechnique technique) {
  SMaterialDrawInfo info;
  info.mTechnique = technique;
  const CMaterial* const applied = ApplyMaterial(context, material, info);
  if (applied != nullptr && context.BindVertexBuffer(vertexBuffer, instances, firstInstance)) {
    context.DrawInstancedPrimitives(primitive, firstVertex, vertexCount, instanceCount);
    applied->DetachMaterial(context, info);
  }
}

void CMaterialExec::DrawInstancedMesh(CGraphicsDeviceContext& context,
                                      const CGraphicsVertexBufferToken& vertexBuffer,
                                      const CMaterialInstanceData& material, EPrimitive primitive,
                                      uint firstVertex, uint vertexCount, uint instanceCount,
                                      EMaterialTechnique technique) {
  const CMaterialInstance instance({&material});
  DrawInstancedMesh(context, vertexBuffer, instance, primitive, firstVertex, vertexCount,
                    instanceCount, technique);
}

void CMaterialExec::DrawInstancedMesh(CGraphicsDeviceContext& context,
                                      const CGraphicsVertexBufferToken& vertexBuffer,
                                      const CMaterialInstance& material, EPrimitive primitive,
                                      uint firstVertex, uint vertexCount, uint instanceCount,
                                      EMaterialTechnique technique) {
  SMaterialDrawInfo info;
  info.mTechnique = technique;
  const CMaterial* const applied = ApplyMaterial(context, material, info);
  if (applied != nullptr && context.BindVertexBuffer(vertexBuffer)) {
    context.DrawInstancedPrimitives(primitive, firstVertex, vertexCount, instanceCount);
    applied->DetachMaterial(context, info);
  }
}

const CMaterial* CMaterialExec::ApplyMaterial(CGraphicsDeviceContext& context,
                                              const CMaterialInstance& instance,
                                              SMaterialDrawInfo& info) {
  const CMaterial* const material = spCache->GetMaterial(instance.GetMaterialHandle()).get();
  return material->ApplyMaterial(context, CMaterialParams(instance), info) ? material : nullptr;
}

void CMaterialExec::DrawIndexedInstancedMesh(CGraphicsDeviceContext& context,
                                             const CGraphicsVertexBufferToken& vertexBuffer,
                                             const CGraphicsIndexBufferToken& indexBuffer,
                                             const CGraphicsVertexBufferToken& instances,
                                             const CMaterialInstanceData& material,
                                             EPrimitive primitive, uint firstIndex, uint indexCount,
                                             uint firstInstance, uint instanceCount,
                                             EMaterialTechnique technique) {
  const CMaterialInstance instance({&material});
  DrawIndexedInstancedMesh(context, vertexBuffer, indexBuffer, instances, instance, primitive,
                           firstIndex, indexCount, firstInstance, instanceCount, technique);
}

void CMaterialExec::DrawIndexedInstancedMesh(CGraphicsDeviceContext& context,
                                             const CGraphicsVertexBufferToken& vertexBuffer,
                                             const CGraphicsIndexBufferToken& indexBuffer,
                                             const CGraphicsVertexBufferToken& instances,
                                             const CMaterialInstance& material,
                                             EPrimitive primitive, uint firstIndex, uint indexCount,
                                             uint firstInstance, uint instanceCount,
                                             EMaterialTechnique technique) {
  SMaterialDrawInfo info;
  info.mTechnique = technique;
  const CMaterial* const applied = ApplyMaterial(context, material, info);
  if (applied != nullptr && context.BindVertexBuffer(vertexBuffer, instances, firstInstance) &&
      context.BindIndexBuffer(indexBuffer)) {
    context.DrawInstancedIndexedPrimitives(primitive, firstIndex, indexCount, instanceCount);
    applied->DetachMaterial(context, info);
  }
}

bool CMaterialExec::DrawIndexedInstancedMeshWithResource(
    CGraphicsDeviceContext& context, const CGraphicsVertexBufferToken& vertexBuffer,
    const CGraphicsIndexBufferToken& indexBuffer, const CGraphicsVertexBufferToken& instances,
    const CMaterialInstance& material, const NMaterialFormat::CMaterialResourceToken& resource,
    EPrimitive primitive, uint firstIndex, uint indexCount, uint firstInstance, uint instanceCount,
    EMaterialTechnique technique) {
  SMaterialDrawInfo info;
  info.mTechnique = technique;
  const CMaterial* const applied = ApplyMaterialWithResource(context, material, resource, info);
  if (applied == nullptr || !context.BindVertexBuffer(vertexBuffer, instances, firstInstance) ||
      !context.BindIndexBuffer(indexBuffer)) {
    return false;
  }
  context.DrawInstancedIndexedPrimitives(primitive, firstIndex, indexCount, instanceCount);
  applied->DetachMaterial(context, info);
  return true;
}

void CMaterialExec::DrawIndexedInstancedMeshWithResource(
    CGraphicsDeviceContext& context, const CGraphicsVertexBufferToken& vertexBuffer,
    const CGraphicsIndexBufferToken& indexBuffer, const CGraphicsVertexBufferToken& instances,
    const CMaterialInstance& material, const NMaterialFormat::CMaterialResourceToken& resource,
    EPrimitive primitive, uint firstIndex, uint indexCount, uint firstInstance, uint instanceCount,
    EMaterialTechnique technique, EMaterialTechnique otherTechnique) {
  if (!DrawIndexedInstancedMeshWithResource(context, vertexBuffer, indexBuffer, instances, material,
                                            resource, primitive, firstIndex, indexCount,
                                            firstInstance, instanceCount, technique) &&
      otherTechnique != kMT_Invalid) {
    DrawIndexedInstancedMeshWithResource(context, vertexBuffer, indexBuffer, instances, material,
                                         resource, primitive, firstIndex, indexCount, firstInstance,
                                         instanceCount, otherTechnique);
  }
}

const CMaterial* CMaterialExec::ApplyMaterialWithResource(
    CGraphicsDeviceContext& context, const CMaterialInstance& instance,
    const NMaterialFormat::CMaterialResourceToken& resource, SMaterialDrawInfo& info) {
  const NMaterialFormat::CMaterialIdentifierRuntime& identifier = resource.GetIdentifier();
  const uint handle = instance.GetMaterialHandle();
  const CMaterialParams params(instance);
  const CMaterial* material;
  bool applied;
  if (handle == resource.GetHandle()) {
    material = spCache->GetMaterial(handle, identifier.GetHashId()).get();
    applied = material->ApplyIdentifiedMaterial(context, params, identifier, info);
  } else {
    material = spCache->GetMaterial(handle).get();
    applied = material->ApplyRedirectedMaterial(context, params, identifier, info);
  }
  return applied ? material : nullptr;
}

bool CMaterialExec::DrawIndexedInstancedMeshWithResource(
    CGraphicsDeviceContext& context, const SVertexBufferBindLayout& vertexBuffers,
    const CGraphicsIndexBufferToken& indexBuffer, const CMaterialInstance& material,
    const NMaterialFormat::CMaterialResourceToken& resource, EPrimitive primitive, uint firstIndex,
    uint indexCount, uint firstInstance, uint instanceCount, EMaterialTechnique technique) {
  SMaterialDrawInfo info;
  info.mTechnique = technique;
  const CMaterial* const applied = ApplyMaterialWithResource(context, material, resource, info);
  if (applied == nullptr || !context.BindVertexBuffer(vertexBuffers) ||
      !context.BindIndexBuffer(indexBuffer)) {
    return false;
  }
  context.DrawInstancedIndexedPrimitives(primitive, firstIndex, indexCount, instanceCount);
  applied->DetachMaterial(context, info);
  return true;
}

void CMaterialExec::DrawIndexedInstancedMeshWithResource(
    CGraphicsDeviceContext& context, const SVertexBufferBindLayout& vertexBuffers,
    const CGraphicsIndexBufferToken& indexBuffer, const CMaterialInstance& material,
    const NMaterialFormat::CMaterialResourceToken& resource, EPrimitive primitive, uint firstIndex,
    uint indexCount, uint firstInstance, uint instanceCount, EMaterialTechnique technique,
    EMaterialTechnique otherTechnique) {
  if (!DrawIndexedInstancedMeshWithResource(context, vertexBuffers, indexBuffer, material, resource,
                                            primitive, firstIndex, indexCount, firstInstance,
                                            instanceCount, technique) &&
      otherTechnique != kMT_Invalid) {
    DrawIndexedInstancedMeshWithResource(context, vertexBuffers, indexBuffer, material, resource,
                                         primitive, firstIndex, indexCount, firstInstance,
                                         instanceCount, otherTechnique);
  }
}

void CMaterialExec::DrawIndexedMesh(CGraphicsDeviceContext& context,
                                    const CGraphicsVertexBufferToken& vertexBuffer,
                                    const CGraphicsIndexBufferToken& indexBuffer,
                                    const CMaterialInstanceData& material, EPrimitive primitive,
                                    uint firstIndex, uint indexCount,
                                    EMaterialTechnique technique) {
  const CMaterialInstance instance({&material});
  DrawIndexedMesh(context, vertexBuffer, indexBuffer, instance, primitive, firstIndex, indexCount,
                  technique);
}

void CMaterialExec::DrawIndexedMesh(CGraphicsDeviceContext& context,
                                    const CGraphicsVertexBufferToken& vertexBuffer,
                                    const CGraphicsIndexBufferToken& indexBuffer,
                                    const CMaterialInstance& material, EPrimitive primitive,
                                    uint firstIndex, uint indexCount,
                                    EMaterialTechnique technique) {
  SMaterialDrawInfo info;
  info.mTechnique = technique;
  const CMaterial* const applied = ApplyMaterial(context, material, info);
  if (applied != nullptr && context.BindVertexBuffer(vertexBuffer) &&
      context.BindIndexBuffer(indexBuffer)) {
    context.DrawIndexedPrimitives(primitive, firstIndex, indexCount);
    applied->DetachMaterial(context, info);
  }
}

void CMaterialExec::DrawIndexedMeshOffset(CGraphicsDeviceContext& context,
                                          const CGraphicsVertexBufferToken& vertexBuffer,
                                          const CGraphicsIndexBufferToken& indexBuffer,
                                          const CMaterialInstance& material, EPrimitive primitive,
                                          uint firstVertex, uint firstIndex, uint indexCount,
                                          EMaterialTechnique technique) {
  SMaterialDrawInfo info;
  info.mTechnique = technique;
  const CMaterial* const applied = ApplyMaterial(context, material, info);
  if (applied != nullptr && context.BindVertexBuffer(vertexBuffer) &&
      context.BindIndexBuffer(indexBuffer)) {
    context.DrawIndexedPrimitives(primitive, firstVertex, firstIndex, indexCount);
    applied->DetachMaterial(context, info);
  }
}

bool CMaterialExec::DrawIndexedMeshWithResource(
    CGraphicsDeviceContext& context, const SVertexBufferBindLayout& vertexBuffers,
    const CGraphicsIndexBufferToken& indexBuffer, const CMaterialInstance& material,
    const NMaterialFormat::CMaterialResourceToken& resource, EPrimitive primitive, uint firstIndex,
    uint indexCount, EMaterialTechnique technique) {
  SMaterialDrawInfo info;
  info.mTechnique = technique;
  const CMaterial* const applied = ApplyMaterialWithResource(context, material, resource, info);
  if (applied == nullptr || !context.BindVertexBuffer(vertexBuffers) ||
      !context.BindIndexBuffer(indexBuffer)) {
    return false;
  }
  context.DrawIndexedPrimitives(primitive, firstIndex, indexCount);
  applied->DetachMaterial(context, info);
  return true;
}

void CMaterialExec::DrawIndexedMeshWithResource(
    CGraphicsDeviceContext& context, const SVertexBufferBindLayout& vertexBuffers,
    const CGraphicsIndexBufferToken& indexBuffer, const CMaterialInstance& material,
    const NMaterialFormat::CMaterialResourceToken& resource, EPrimitive primitive, uint firstIndex,
    uint indexCount, EMaterialTechnique technique, EMaterialTechnique otherTechnique) {
  if (!DrawIndexedMeshWithResource(context, vertexBuffers, indexBuffer, material, resource,
                                   primitive, firstIndex, indexCount, technique) &&
      otherTechnique != kMT_Invalid) {
    DrawIndexedMeshWithResource(context, vertexBuffers, indexBuffer, material, resource, primitive,
                                firstIndex, indexCount, otherTechnique);
  }
}

bool CMaterialExec::DrawIndexedMeshWithResource(
    CGraphicsDeviceContext& context, const CGraphicsVertexBufferToken& vertexBuffer,
    const CGraphicsIndexBufferToken& indexBuffer, const CMaterialInstance& material,
    const NMaterialFormat::CMaterialResourceToken& resource, EPrimitive primitive, uint firstIndex,
    uint indexCount, EMaterialTechnique technique) {
  SMaterialDrawInfo info;
  info.mTechnique = technique;
  const CMaterial* const applied = ApplyMaterialWithResource(context, material, resource, info);
  if (applied == nullptr || !context.BindVertexBuffer(vertexBuffer) ||
      !context.BindIndexBuffer(indexBuffer)) {
    return false;
  }
  context.DrawIndexedPrimitives(primitive, firstIndex, indexCount);
  applied->DetachMaterial(context, info);
  return true;
}

void CMaterialExec::DrawIndexedMeshWithResource(
    CGraphicsDeviceContext& context, const CGraphicsVertexBufferToken& vertexBuffer,
    const CGraphicsIndexBufferToken& indexBuffer, const CMaterialInstance& material,
    const NMaterialFormat::CMaterialResourceToken& resource, EPrimitive primitive, uint firstIndex,
    uint indexCount, EMaterialTechnique technique, EMaterialTechnique otherTechnique) {
  if (!DrawIndexedMeshWithResource(context, vertexBuffer, indexBuffer, material, resource,
                                   primitive, firstIndex, indexCount, technique) &&
      otherTechnique != kMT_Invalid) {
    DrawIndexedMeshWithResource(context, vertexBuffer, indexBuffer, material, resource, primitive,
                                firstIndex, indexCount, otherTechnique);
  }
}

void CMaterialExec::DrawMesh(CGraphicsDeviceContext& context,
                             const CGraphicsVertexBufferToken& vertexBuffer,
                             const CMaterialInstanceData& material, EPrimitive primitive,
                             uint firstVertex, uint vertexCount, EMaterialTechnique technique) {
  const CMaterialInstance instance({&material});
  DrawMesh(context, vertexBuffer, instance, primitive, firstVertex, vertexCount, technique);
}

void CMaterialExec::DrawMesh(CGraphicsDeviceContext& context,
                             const CGraphicsVertexBufferToken& vertexBuffer,
                             const CMaterialInstance& material, EPrimitive primitive,
                             uint firstVertex, uint vertexCount, EMaterialTechnique technique) {
  SMaterialDrawInfo info;
  info.mTechnique = technique;
  const CMaterial* const applied = ApplyMaterial(context, material, info);
  if (applied != nullptr && context.BindVertexBuffer(vertexBuffer)) {
    context.DrawPrimitives(primitive, firstVertex, vertexCount);
    applied->DetachMaterial(context, info);
  }
}

void CMaterialExec::DispatchCompute(CGraphicsDeviceContext& context,
                                    const CMaterialInstanceData& material, uint x, uint y, uint z) {
  const CMaterialInstance instance({&material});
  DispatchCompute(context, instance, x, y, z);
}

void CMaterialExec::DispatchCompute(CGraphicsDeviceContext& context,
                                    const CMaterialInstance& material, uint x, uint y, uint z) {
  SMaterialDrawInfo info;
  const CMaterial* const applied = ApplyMaterial(context, material, info);
  if (applied != nullptr) {
    context.DispatchCompute(x, y, z);
    applied->DetachMaterial(context, info);
  }
}

bool CMaterialExec::UpdateMaterialCache(const rstl::string& path) {
  CStopwatch timer;
  if (!CFileBasics::FileExists(path)) {
    return false;
  }
  bool updated = false;
  rstl::single_ptr< IFileBase > file(CFileBasics::GetInputFile(path, IAllocator::EHint(0)));
  const ulong size = file->GetFileSize();
  if (size != 0) {
    rstl::single_ptr< uchar > data(static_cast< uchar* >(
        CMemory::Alloc(size, IAllocator::EHint(2), IAllocator::kSC_Default,
                       ulong(long(file->GetReadAlignment())), "NA", "uint8")));
    file->SeekRead(data.get(), size, IFileBase::kSO_Set, 0);
    CMemoryInStream in(data.get(), size, CMemoryInStream::kOS_NotOwned);
    updated = UpdateFromArchive(in);
  }
  return updated;
}

bool CMaterialExec::UpdateMaterialCache(const uchar* data, uint size) {
  if (data == nullptr || size == 0) {
    return false;
  }
  CStopwatch timer;
  CMemoryInStream in(data, size);
  return UpdateFromArchive(in);
}

const rstl::ncrc_ptr< CMaterial >&
CMaterialExec::InitializeMaterial(const NMaterialArchive::SMaterialImportDesc& desc) {
  rstl::ncrc_ptr< CMaterial >& place = MaterialPlace(desc.mMaterialId, desc.mHashId);
  if (!place) {
    place = NMaterialArchive::BuildMaterial(desc);
  }
  return place;
}

rstl::rc_ptr< IMaterialConstruction >
CMaterialExec::FindMaterialConstruction(const NMaterialArchive::SMaterialImportDesc& desc,
                                        EResponsibleForInstall& responsible) {
  CMaterialCache& cache = *spCache;
  rstl::vector< rstl::rc_ptr< CMaterialConstruction > >& constructions = cache.Constructions();
  cache.ConstructionLock().Lock();
  for (const rstl::rc_ptr< CMaterialConstruction >& construction : constructions) {
    if (construction->IsFor(desc)) {
      responsible = kRFI_No;
      const rstl::rc_ptr< CMaterialConstruction > found = construction;
      cache.ConstructionLock().Unlock();
      return found;
    }
  }
  const rstl::ncrc_ptr< CMaterialConstruction > construction =
      rstl::make_ncrc_ptr< CMaterialConstruction >(desc);
  rstl::reserve_more(constructions, 1);
  constructions.push_back(construction);
  cache.ConstructionLock().Unlock();
  construction->Material() = NMaterialArchive::BuildMaterial(desc);
  responsible = kRFI_Yes;
  return construction;
}

bool CMaterialExec::BuildIdentifiersForLoadedMaterials(
    rstl::vector< NMaterialFormat::SMaterialIdentifier >& identifiers) {
  CMaterialCache& cache = GetCache();
  const uint count = cache.GetTypeCount();
  identifiers.reserve(count);
  for (uint handle = 0; handle < count; ++handle) {
    for (const SMaterialEntry& entry : cache.Entries(handle)) {
      if (entry.mMaterial) {
        NMaterialFormat::SMaterialIdentifier identifier;
        if (!entry.mMaterial->BuildIdentifierFromLoadedMaterial(identifier)) {
          return false;
        }
        if (!identifier.mShaders.empty()) {
          identifiers.push_back(rstl::move(identifier));
        }
      }
    }
  }
  return true;
}

int CMaterialExec::AlterMaterialReferenceCounts(
    const NMaterialFormat::CMaterialIdentifierRuntime& identifier, int change, uint* counts,
    const rstl::optional_object< float, true >& lifetime) {
  if (spCache == nullptr) {
    return 0;
  }
  const uint handle = spCache->FindType(identifier.GetMaterialId());
  return spCache->GetMaterial(handle, identifier.GetHashId())
      ->AlterPermutationReferenceCounts(identifier, change, counts, lifetime);
}

bool CMaterialExec::FlushUnusedMaterialPermutations() {
  bool flushed = true;
  for (const TMaterialEntries& entries : GetCache()) {
    for (const SMaterialEntry& entry : entries) {
      if (entry.mMaterial) {
        flushed &= entry.mMaterial->FlushUnusedPermutations();
      }
    }
  }
  return flushed;
}

const CShader* CMaterialExec::FindMaterialShader(
    const CMaterialInstance& instance,
    const NMaterialFormat::CMaterialIdentifierRuntime* identifier, SMaterialDrawInfo& info) {
  const uint hashId = identifier != nullptr ? identifier->GetHashId() : kAnyHashId;
  const rstl::ncrc_ptr< CMaterial >& material =
      spCache->GetMaterial(instance.GetMaterialHandle(), hashId);
  return material->FindMatchingShader(CMaterialParams(instance), info, identifier);
}

const CMaterial* CMaterialExec::ApplyMaterial(CGraphicsDeviceContext& context,
                                              const CMaterialInstanceData& data,
                                              SMaterialDrawInfo& info) {
  return ApplyMaterial(context, CMaterialInstance({&data}), info);
}

int CMaterialExec::RetrieveCachedMaterialHandleByTypeId(const CGuid& type) {
  if (type == skUnknownMaterialId) {
    return kInvalidMaterialHandle;
  }
  return GetCache().FindOrAddType(type);
}

CGuid CMaterialExec::RetrieveCachedMaterialIdByHandle(uint handle) {
  if (handle == uint(kInvalidMaterialHandle)) {
    return skUnknownMaterialId;
  }
  return GetCache().GetType(handle);
}

void CMaterialExec::VisitCachedMaterialShaders(IMaterialShaderVisitor& visitor) {
  for (const TMaterialEntries& entries : GetCache()) {
    for (const SMaterialEntry& entry : entries) {
      if (entry.mMaterial) {
        entry.mMaterial->VisitShaders_GraphicsThread(visitor);
      }
    }
  }
}

bool CMaterialExec::MaterialHandleIsOfValue(uint handle, std::initializer_list< CGuid > types) {
  if (handle == uint(kInvalidMaterialHandle) || handle == kUnknownType) {
    return false;
  }
  const CGuid& type = GetCache().GetType(handle);
  for (const CGuid& other : types) {
    if (other == type) {
      return true;
    }
  }
  return false;
}

rstl::ncrc_ptr< IShaderSharedBufferCache > CMaterialExec::GlobalSharedBufferCache() {
  if (spCache == nullptr) {
    return rstl::ncrc_ptr< IShaderSharedBufferCache >();
  }
  return spCache->GetSharedBufferCache();
}

bool CMaterialExec::BindCachedMaterialData(CGraphicsDeviceContext& context,
                                           const CMaterialInstance& instance,
                                           TMaterialDataMask mask) {
  const uint handle = instance.GetMaterialHandle();
  if (handle != uint(kInvalidMaterialHandle)) {
    const TMaterialEntries& entries = GetCache().Entries(handle);
    if (!entries.empty()) {
      for (const SMaterialEntry& entry : entries) {
        if (const CMaterialSharedBufferCache* const cache =
                entry.mMaterial->GetSharedBufferCache()) {
          cache->BindCacheData(context, instance, mask);
        }
      }
      return true;
    }
  }
  const IShaderSharedBufferCache* const cache = GlobalSharedBufferCache().get();
  return cache != nullptr && cache->BindCacheData(context, instance, mask);
}

bool CMaterialExec::UnbindCachedMaterialData(CGraphicsDeviceContext& context,
                                             const CMaterialInstance& instance,
                                             TMaterialDataMask mask) {
  const uint handle = instance.GetMaterialHandle();
  if (handle != uint(kInvalidMaterialHandle)) {
    const TMaterialEntries& entries = GetCache().Entries(handle);
    if (!entries.empty()) {
      for (const SMaterialEntry& entry : entries) {
        if (const CMaterialSharedBufferCache* const cache =
                entry.mMaterial->GetSharedBufferCache()) {
          cache->UnbindCacheData(context, instance, mask);
        }
      }
      return true;
    }
  }
  const IShaderSharedBufferCache* const cache = GlobalSharedBufferCache().get();
  return cache != nullptr && cache->UnbindCacheData(context, instance, mask);
}

CScopedMaterialDataCache::CScopedMaterialDataCache(CGraphicsDeviceContext& context,
                                                   const CMaterialInstance& instance,
                                                   TMaterialDataMask mask)
: mContext(context), mInstance(instance), mMask(mask) {
  CMaterialExec::BindCachedMaterialData(context, instance, mask);
}

CScopedMaterialDataCache::~CScopedMaterialDataCache() {
  CMaterialExec::UnbindCachedMaterialData(mContext, mInstance, mMask);
}

CScopedMaterialBind::CScopedMaterialBind(CGraphicsDeviceContext& context,
                                         const CMaterialInstanceData& material,
                                         const SMaterialDrawInfo& info)
: mContext(context), mMaterial(nullptr), mInfo(info) {
  mMaterial = CMaterialExec::ApplyMaterial(context, material, mInfo);
}

CScopedMaterialBind::CScopedMaterialBind(CGraphicsDeviceContext& context,
                                         const CMaterialInstance& material,
                                         const SMaterialDrawInfo& info)
: mContext(context), mMaterial(nullptr), mInfo(info) {
  mMaterial = CMaterialExec::ApplyMaterial(context, material, mInfo);
}

CScopedMaterialBind::CScopedMaterialBind(CGraphicsDeviceContext& context,
                                         const CMaterialInstance& material,
                                         const NMaterialFormat::CMaterialResourceToken& resource,
                                         const SMaterialDrawInfo& info)
: mContext(context), mMaterial(nullptr), mInfo(info) {
  mMaterial = CMaterialExec::ApplyMaterialWithResource(context, material, resource, mInfo);
}

CScopedMaterialBind::~CScopedMaterialBind() {
  if (mMaterial != nullptr) {
    mMaterial->DetachMaterial(mContext, mInfo);
  }
}
