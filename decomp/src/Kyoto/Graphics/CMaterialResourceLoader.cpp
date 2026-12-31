#include "Kyoto/Graphics/CMaterialResourceLoader.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/IResourceReader.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/CZipInputStream.hpp"
#include "rstl/algorithm.hpp"

typedef NMaterialArchive::SMaterialImportState SImportState;
typedef TObjOwnerDerivedFromIObj< NMaterialFormat::CMaterialResourceToken > TTokenObj;

static uint sLoadersWithSlot; // the name is a guess

static inline uchar* AllocBytes(size_t size, IAllocator::EHint hint, size_t alignment) {
  return static_cast< uchar* >(CMemory::Alloc(size, hint, IAllocator::kSC_Default, alignment, "NA", "uint8"));
}

static inline IAllocator::EHint GetScopedHint() {
  return IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator);
}

CMaterialLoadImporter::CMaterialLoadImporter() : mStage(kS_Archive), mCommand(kC_None), mResponsible(NMaterialExec::kRFI_No) {}

CMaterialLoadImporter::~CMaterialLoadImporter() {}

bool CMaterialLoadImporter::Exec(NMaterialArchive::SMaterialImportDesc& material,
                                 const NMaterialArchive::SShaderImportRange&) {
  switch (GetStage()) {
  case kS_Material:
    mConstruction = CMaterialExec::FindMaterialConstruction(material, mResponsible);
    return true;
  case kS_Archive:
  case kS_Shaders:
    return true;
  default:
    return false;
  }
}

CGraphicsMaterialLoadContext::CGraphicsMaterialLoadContext()
: mTag(CObjectTag::Invalid()), mSize(0), mArchiveOffset(0), mReleased(0) {}

CGraphicsMaterialLoadContext::~CGraphicsMaterialLoadContext() {}

CGraphicsLoadContext::EResult
CGraphicsMaterialLoadContext::FinishResource_GraphicsThread(const rstl::optional_object< float >&) {
  return kR_Failed;
}

CGraphicsLoadContext::EResult
CGraphicsMaterialLoadContext::DestroyObject_GraphicsThread(IObj* object, const rstl::optional_object< float >& seconds) {
  const NMaterialFormat::CMaterialResourceToken* token =
      object != nullptr ? static_cast< TTokenObj* >(object)->GetOwned() : mToken.get();
  if (token == nullptr) {
    return kR_Failed;
  }
  return (CMaterialExec::AlterMaterialReferenceCounts(token->GetIdentifier(), -1, &mReleased, seconds) & 1) != 0
             ? kR_Done
             : kR_NotDone;
}

CGraphicsLoadContext::EResult CGraphicsMaterialLoadContext::DestroyObject_AnyThread(IObj* object) {
  delete object;
  return kR_Done;
}

bool process_material_archive_stage(CGraphicsMaterialLoadContext& context,
                                    NMaterialArchive::SMaterialImportState::EState state) {
  CMemoryInStream in(context.mData.get(), context.mSize);
  in.SkipAhead(context.mArchiveOffset);
  context.mImport.mMaxSeconds.clear();
  context.mImport.mStates = uchar(1 << state);
  if (!NMaterialArchive::UpdateMaterialLibraryFromArchive(in, context.mImport, &context.mImporter)) {
    return false;
  }
  context.mImport.mStates = 0xff;
  return true;
}

bool loading_thread_initialize_archive(CGraphicsMaterialLoadContext& context) {
  return process_material_archive_stage(context, SImportState::kS_Read);
}

bool loading_thread_initialize_material(CGraphicsMaterialLoadContext& context) {
  return process_material_archive_stage(context, SImportState::kS_Materials);
}

bool loading_thread_handle_load_command_processing(const rstl::ncrc_ptr< CGraphicsMaterialLoadContext >& context) {
  CMaterialLoadImporter& importer = context->mImporter;
  switch (importer.GetCommand()) {
  case CMaterialLoadImporter::kC_Done:
    return true;
  case CMaterialLoadImporter::kC_None:
    if (!CGraphicsLoadProxy::IsLoadQueueFull()) {
      importer.SetCommand(CMaterialLoadImporter::kC_Queued);
      CGraphicsLoadProxy::AddCommandToLoadQueue(rstl::single_ptr< IGraphicsLoadQueueCommand >(
          NEW CGraphicsLoadQueueCommand_ProcessMaterialResource(context)));
    }
    return false;
  default:
    return false;
  }
}

bool graphics_thread_initialize_material_from_archive(CGraphicsMaterialLoadContext& context) {
  return process_material_archive_stage(context, SImportState::kS_Materials);
}

bool loading_thread_initialize_shaders(CGraphicsMaterialLoadContext& context) {
  if (!process_material_archive_stage(context, SImportState::kS_Shaders)) {
    return false;
  }
  NMaterialArchive::SMaterialImportDesc& material = context.mImport.mMaterials[0];
  return context.mImporter.mMaterial->BuildFromArchive_AnyThread(
      material, NMaterialArchive::SShaderImportRange(0, material.mShaders.size()));
}

bool graphics_thread_finalize_material(CGraphicsMaterialLoadContext& context,
                                       NMaterialArchive::SShaderImportRange& shaders) {
  NMaterialArchive::SMaterialImportDesc& material = context.mImport.mMaterials[0];
  if (shaders.mFirst < shaders.mEnd) {
    context.mImporter.mMaterial->BuildFromArchive_GraphicsThread(material, shaders);
    shaders.mFirst = shaders.mEnd;
  }
  if (shaders.mFirst < material.mShaders.size()) {
    return false;
  }
  const uint handle = CMaterialExec::RetrieveCachedMaterialHandleByTypeId(context.mIdentifier->GetMaterialId());
  const CMemory::CScopedAllocatorPusher allocator(context.mTag.GetAllocator(), context.mTag.GetTypeRef(),
                                                  context.mTag.GetId(), context.mTag.GetRequester());
  const CMemory::COverrideAllocationHintPusher hint(GetScopedHint());
  new (context.mTokenMemory.get())
      NMaterialFormat::CMaterialResourceToken(rstl::move(*context.mIdentifier), handle);
  context.mToken.reset(reinterpret_cast< NMaterialFormat::CMaterialResourceToken* >(context.mTokenMemory.release()));
  return true;
}

CGraphicsLoadQueueCommand_ProcessMaterialResource::CGraphicsLoadQueueCommand_ProcessMaterialResource(
    const rstl::ncrc_ptr< CGraphicsMaterialLoadContext >& context)
: mContext(context), mShaders(0, 0) {}

CGraphicsLoadQueueCommand_ProcessMaterialResource::~CGraphicsLoadQueueCommand_ProcessMaterialResource() {}

bool CGraphicsLoadQueueCommand_ProcessMaterialResource::IsReleaseCommand() const { return false; }

bool CGraphicsLoadQueueCommand_ProcessMaterialResource::Execute(const rstl::optional_object< float >& seconds) {
  CMaterialLoadImporter& importer = mContext->mImporter;
  const long start = CStopwatch::Now();
  switch (importer.GetStage()) {
  case CMaterialLoadImporter::kS_Material:
    graphics_thread_initialize_material_from_archive(*mContext);
    importer.SetCommand(CMaterialLoadImporter::kC_Done);
    break;
  case CMaterialLoadImporter::kS_Install:
    importer.mConstruction->Install();
    importer.SetCommand(CMaterialLoadImporter::kC_Done);
    break;
  case CMaterialLoadImporter::kS_Finalize: {
    // Shader by shader when the time is limited. Without any time it says that it is done.
    bool done = true;
    while (!seconds.valid() || CStopwatch::ToSeconds(CStopwatch::Now() - start) < *seconds) {
      mShaders.mEnd = mContext->mImport.mMaterials[0].mShaders.size();
      if (seconds.valid()) {
        mShaders.mEnd = rstl::min_val(mShaders.mFirst + 1, mShaders.mEnd);
      }
      if (graphics_thread_finalize_material(*mContext, mShaders)) {
        importer.SetCommand(CMaterialLoadImporter::kC_Done);
        return true;
      }
      done = false;
    }
    return done;
  }
  }
  return true;
}

CMaterialResourceLoader::CMaterialResourceLoader()
: mContext(rstl::make_ncrc_ptr< CGraphicsMaterialLoadContext >()), mHasSlot(false) {}

CMaterialResourceLoader::~CMaterialResourceLoader() {
  mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
  if (mHasSlot) {
    __atomic_sub_fetch(&sLoadersWithSlot, 1, __ATOMIC_ACQ_REL);
  }
}

inline bool CMaterialResourceLoader::ReserveSlot() {
  if (!mHasSlot) {
    if (__atomic_add_fetch(&sLoadersWithSlot, 1, __ATOMIC_ACQ_REL) > 1) {
      __atomic_sub_fetch(&sLoadersWithSlot, 1, __ATOMIC_ACQ_REL);
      return false;
    }
    mHasSlot = true;
  }
  return true;
}

inline void CMaterialResourceLoader::FreeSlot() {
  if (mHasSlot) {
    __atomic_sub_fetch(&sLoadersWithSlot, 1, __ATOMIC_ACQ_REL);
    mHasSlot = false;
  }
}

// Goes on until something has to be waited for.
inline void CMaterialResourceLoader::Process() {
  CMaterialLoadImporter& importer = mContext->mImporter;
  while (true) {
    switch (importer.GetStage()) {
    case CMaterialLoadImporter::kS_Archive:
      if (!loading_thread_initialize_archive(*mContext)) {
        return;
      }
      importer.SetStage(CMaterialLoadImporter::kS_Material);
      break;
    case CMaterialLoadImporter::kS_Material:
      if (!loading_thread_initialize_material(*mContext)) {
        return;
      }
      importer.SetStage(CMaterialLoadImporter::kS_Install);
      break;
    case CMaterialLoadImporter::kS_Install: {
      NMaterialExec::IMaterialConstruction* const construction = importer.mConstruction.get();
      if (importer.mResponsible == NMaterialExec::kRFI_Yes && !loading_thread_handle_load_command_processing(mContext)) {
        return;
      }
      if (!construction->IsInstalled()) {
        return;
      }
      importer.mMaterial = construction->Material();
      importer.SetStage(CMaterialLoadImporter::kS_Shaders);
      break;
    }
    case CMaterialLoadImporter::kS_Shaders:
      loading_thread_initialize_shaders(*mContext);
      importer.SetStage(CMaterialLoadImporter::kS_Finalize);
      break;
    case CMaterialLoadImporter::kS_Finalize: {
      if (!loading_thread_handle_load_command_processing(mContext)) {
        return;
      }
      rstl::vector< NMaterialArchive::SMaterialImportDesc >& materials = mContext->mImport.mMaterials;
      for (rstl::vector< NMaterialArchive::SMaterialImportDesc >::iterator it = materials.begin(); it != materials.end();
           ++it) {
        (*it).mBuilt.clear();
      }
      importer.SetStage(CMaterialLoadImporter::kS_Done);
      mContext->SetStatus(CGraphicsLoadContext::kS_Finished);
      return;
    }
    default:
      break;
    }
  }
}

CFactoryFnReturn CMaterialResourceLoader::LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore*,
                                                     rstl::optional_object< float > seconds) {
  const CMemory::CScopedAllocatorPusher allocator(tag.GetAllocator(), tag.GetTypeRef(), tag.GetId(),
                                                  tag.GetRequester());
  const CStopwatch watch;
  while (has_time_remaining(watch, seconds)) {
    switch (mContext->GetStatus()) {
    case CGraphicsLoadContext::kS_Start:
      mContext->mTag = tag;
      mContext->SetStatus(CGraphicsLoadContext::kS_Read);
      break;
    case CGraphicsLoadContext::kS_Read:
      if (!mRequest) {
        const uchar* const metaData = reader.GetMetaData();
        CMemoryInStream in(metaData, reader.GetMetaDataSize());
        mContext->mMetaData = NMaterialFormat::SMetaData(in);
        const NMaterialFormat::SMetaData& sizes = mContext->mMetaData;
        mContext->mData.reset(AllocBytes(sizes.x8_, IAllocator::kHI_Aligned, reader.GetReadAlignment()));
        mContext->mSize = sizes.x8_;
        mRequest = reader.AsyncSeekRead(mContext->mData.get(), sizes.x8_, IFileBase::kSO_Set, sizes.x10_);
      }
      mContext->SetStatus(CGraphicsLoadContext::kS_Reading);
      break;
    case CGraphicsLoadContext::kS_Reading: {
      if (!AreReadsComplete()) {
        return CFactoryFnReturn();
      }
      mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
      const NMaterialFormat::SMetaData& sizes = mContext->mMetaData;
      uchar* const data = AllocBytes(sizes.xc_, IAllocator::kHI_None, 8);
      CMemoryInStream file(mContext->mData.get(), sizes.x8_);
      CZipInputStream zip(file, sizes.x8_, sizes.xc_);
      zip.Get(data, sizes.xc_, CInputStream::kRA_Advance);
      mContext->mData.reset(data);
      mContext->mSize = sizes.xc_;
      {
        CMemoryInStream in(mContext->mData.get(), mContext->mSize);
        const CMemory::COverrideAllocationHintPusher hint(GetScopedHint());
        const CChunkDescriptor chunk(in);
        mContext->mIdentifier.emplace(in);
        mContext->mArchiveOffset = in.GetReadPosition();
      }
      {
        const CMemory::COverrideAllocationHintPusher hint(GetScopedHint());
        mContext->mTokenMemory.reset(
            AllocBytes(sizeof(NMaterialFormat::CMaterialResourceToken), IAllocator::kHI_Aligned, 8));
      }
      mContext->SetStatus(CGraphicsLoadContext::kS_Processing);
      return CFactoryFnReturn();
    }
    case CGraphicsLoadContext::kS_Processing:
      if (ReserveSlot()) {
        Process();
      }
      return CFactoryFnReturn();
    case CGraphicsLoadContext::kS_Finished:
      FreeSlot();
      return CFactoryFnReturn(rstl::auto_ptr< IObj >(NEW TTokenObj(mContext->mToken.release())));
    default:
      break;
    }
  }
  return CFactoryFnReturn();
}

bool CMaterialResourceLoader::AreReadsComplete() const { return !mRequest || mRequest->IsComplete(); }

bool CMaterialResourceLoader::UnloadObject(IObj* object, rstl::optional_object< float >) {
  if (object == nullptr && (!mContext || mContext->mToken.get() == nullptr)) {
    return true;
  }
  switch (mContext->GetStatus()) {
  case CGraphicsLoadContext::kS_Unknown2:
  case CGraphicsLoadContext::kS_Processing:
  case CGraphicsLoadContext::kS_Finished:
    if (mContext->mImporter.GetCommand() == CMaterialLoadImporter::kC_Queued) {
      return false;
    }
    // fallthrough
  case CGraphicsLoadContext::kS_Start:
  case CGraphicsLoadContext::kS_Read:
  case CGraphicsLoadContext::kS_Unknown3:
  case CGraphicsLoadContext::kS_Reading:
  case CGraphicsLoadContext::kS_Failed:
    NGameFile::cancel_read_request(mRequest);
    if (!CGraphicsLoadProxy::IsLoadQueueFull()) {
      mContext->SetStatus(CGraphicsLoadContext::kS_Releasing);
      CGraphicsLoadProxy::AddCommandToLoadQueue(rstl::single_ptr< IGraphicsLoadQueueCommand >(
          NEW CGraphicsLoadQueueCommand_ReleaseResource(mContext, object)));
    }
    return false;
  case CGraphicsLoadContext::kS_Releasing:
    return false;
  case CGraphicsLoadContext::kS_Released:
    delete object;
    mContext = rstl::ncrc_ptr< CGraphicsMaterialLoadContext >();
    return true;
  default:
    return true;
  }
}
