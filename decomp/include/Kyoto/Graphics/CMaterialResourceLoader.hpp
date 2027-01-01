#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CGraphicsLoadContext.hpp"
#include "Kyoto/IResourceLoader.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/NMaterialArchive.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CFileSystemRequest;

// Finds the material that an archive's description is of, or begins to make it. The names of the values and fields are
// guesses.
class CMaterialLoadImporter : public NMaterialArchive::IMaterialImporter {
public:
  enum EStage { kS_Archive, kS_Material, kS_Install, kS_Shaders, kS_Finalize, kS_Done };
  // Of the command for the graphics thread that the stage needs.
  enum ECommand { kC_None, kC_Queued, kC_Done };

  CMaterialLoadImporter();
  ~CMaterialLoadImporter() override;
  bool Exec(NMaterialArchive::SMaterialImportDesc& material, const NMaterialArchive::SShaderImportRange& shaders) override;

  inline int GetStage() const { return __atomic_load_n(&mStage, __ATOMIC_ACQUIRE); }
  inline void SetStage(EStage stage) {
    __atomic_store_n(&mStage, stage, __ATOMIC_RELEASE);
    SetCommand(kC_None);
  }
  inline int GetCommand() const { return __atomic_load_n(&mCommand, __ATOMIC_ACQUIRE); }
  inline void SetCommand(ECommand command) { __atomic_store_n(&mCommand, command, __ATOMIC_RELEASE); }

  int mStage;
  int mCommand;
  rstl::ncrc_ptr< CMaterial > mMaterial;
  rstl::rc_ptr< NMaterialExec::IMaterialConstruction > mConstruction;
  NMaterialExec::EResponsibleForInstall mResponsible;
};
CHECK_SIZEOF(CMaterialLoadImporter, 0x38);

// The names of the fields are guesses.
class CGraphicsMaterialLoadContext final : public CGraphicsLoadContext {
public:
  CGraphicsMaterialLoadContext();
  ~CGraphicsMaterialLoadContext() override;
  EResult FinishResource_GraphicsThread(const rstl::optional_object< float >& seconds) override;
  EResult DestroyObject_GraphicsThread(IObj* object, const rstl::optional_object< float >& seconds) override;
  EResult DestroyObject_AnyThread(IObj* object) override;

  CObjectTag mTag;
  rstl::single_ptr< uchar > mTokenMemory; // where the token will be
  rstl::single_ptr< NMaterialFormat::CMaterialResourceToken > mToken;
  NMaterialFormat::SMetaData mMetaData;
  rstl::single_ptr< uchar > mData;
  uint mSize;
  NMaterialArchive::SMaterialImportState mImport;
  rstl::optional_object< NMaterialFormat::CMaterialIdentifierRuntime > mIdentifier;
  size_t mArchiveOffset;
  CMaterialLoadImporter mImporter;
  uint mReleased; // see AlterMaterialReferenceCounts
};
CHECK_SIZEOF(CGraphicsMaterialLoadContext, 0x278);

class CGraphicsLoadQueueCommand_ProcessMaterialResource : public IGraphicsLoadQueueCommand {
public:
  CGraphicsLoadQueueCommand_ProcessMaterialResource(const rstl::ncrc_ptr< CGraphicsMaterialLoadContext >& context);
  ~CGraphicsLoadQueueCommand_ProcessMaterialResource() override;
  bool IsReleaseCommand() const override;
  bool Execute(const rstl::optional_object< float >& seconds) override;

private:
  rstl::ncrc_ptr< CGraphicsMaterialLoadContext > mContext;
  NMaterialArchive::SShaderImportRange mShaders;
};
CHECK_SIZEOF(CGraphicsLoadQueueCommand_ProcessMaterialResource, 0x20);

// The names of the fields are guesses.
class CMaterialResourceLoader final : public IResourceLoader {
public:
  CMaterialResourceLoader();
  ~CMaterialResourceLoader() override;
  CFactoryFnReturn LoadObject(const CObjectTag& tag, IResourceReader& reader, IObjectStore* store,
                              rstl::optional_object< float > seconds) override;
  bool UnloadObject(IObj* object, rstl::optional_object< float > seconds) override;

  bool AreReadsComplete() const;

private:
  inline bool ReserveSlot();
  inline void FreeSlot();
  inline void Process();

  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  rstl::ncrc_ptr< CGraphicsMaterialLoadContext > mContext;
  bool mHasSlot; // only one is processed at a time
};
CHECK_SIZEOF(CMaterialResourceLoader, 0x30);

// Whether the stage of the archive is done.
bool process_material_archive_stage(CGraphicsMaterialLoadContext& context,
                                    NMaterialArchive::SMaterialImportState::EState state);
bool loading_thread_initialize_archive(CGraphicsMaterialLoadContext& context);
bool loading_thread_initialize_material(CGraphicsMaterialLoadContext& context);
// Has the graphics thread do its part of the stage; whether it has.
bool loading_thread_handle_load_command_processing(const rstl::ncrc_ptr< CGraphicsMaterialLoadContext >& context);
bool graphics_thread_initialize_material_from_archive(CGraphicsMaterialLoadContext& context);
bool loading_thread_initialize_shaders(CGraphicsMaterialLoadContext& context);
bool graphics_thread_finalize_material(CGraphicsMaterialLoadContext& context,
                                       NMaterialArchive::SShaderImportRange& shaders);
