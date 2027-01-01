#include "MetroidPrime/CGameStartupIOWin.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CFileBasics.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/FileSystem/CGameFile.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/NMaterialArchive.hpp"
#include "Kyoto/NXUserExceptionHandler.hpp"
#include "MetroidPrime/CAreaPakManager.hpp"
#include "MetroidPrime/CAudioManagerIOWin.hpp"
#include "MetroidPrime/CControllerStateIOWin.hpp"
#include "MetroidPrime/CDependencyGroupManager.hpp"
#include "MetroidPrime/CErrorIOWin.hpp"
#include "MetroidPrime/CGameArchitectureOptions.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CGamePreloadIOWin.hpp"
#include "MetroidPrime/CGameStateManager.hpp"
#include "MetroidPrime/CLoadingScreenIOWin.hpp"
#include "MetroidPrime/CLoadingScreenRenderJob.hpp"
#include "MetroidPrime/CMainFlow.hpp"
#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "MetroidPrime/RProductionFlags.hpp"

static const char* const skShaderHints = "MaterialShaderHints";
static const long skMicrosecondsPerTick = 10000; // about how long the steps of one tick may take
static const int skMostToLoad = 20;              // resources at a time

// Set on the graphics thread.
static bool sMaterialsImported = false;

// Draws nothing: it reads the materials on the graphics thread. The names in it are guesses.
class CStartupRenderJob : public IRenderJob {
public:
  enum EMsg { kM_ImportMaterials };
  typedef TRenderJobMsg1< kM_ImportMaterials, bool, 'EMSK' > TImportMaterials;

  inline CStartupRenderJob() : mImport(false) {}
  ~CStartupRenderJob() override {}

  void Execute(CRenderManager&, CScene*) override {
    if (!mImport) {
      return;
    }
    if (mLoader.get() == nullptr) {
      mLoader = NMaterialArchive::BuildAsyncLoader(rstl::string_l("MaterialArchive.arc"));
    }
    mLoader->Update(0.01f);
    if (mLoader->IsDone()) {
      sMaterialsImported = true;
    } else if (!mLoader->HasFailed()) {
      return;
    }
    mLoader.reset();
    mImport = false;
  }

  void HandleMsg(CRenderManager&, const CRenderJobMsg& msg) override {
    if (msg.GetMsg() == kM_ImportMaterials) {
      mImport |= TImportMaterials::Get(msg);
    }
  }

private:
  rstl::single_ptr< NMaterialArchive::IMaterialArchiveAsyncLoader > mLoader;
  bool mImport : 1;
};

class CStartupRenderJobBuilder : public IRenderJobBuilder {
public:
  ~CStartupRenderJobBuilder() override {}
  rstl::ncrc_ptr< IRenderJob > Build() const override {
    const rstl::ncrc_ptr< CStartupRenderJob > job = rstl::make_ncrc_ptr< CStartupRenderJob >();
    NMaterialArchive::ImportStartupArchive();
    return job;
  }
};

class CGameStartupIOWin::CTextFile {
public:
  inline explicit CTextFile(const rstl::string& path) : mFile(path), mSize(0) {}
  inline ~CTextFile() { mRequest = rstl::ncrc_ptr< CFileSystemRequest >(); }

  // Starts to read the first time; whether it is all there.
  bool Update() {
    if (mText.get() == nullptr) {
      mSize = mFile.GetFileSize();
      mText = rstl::auto_ptr< uchar >(static_cast< uchar* >(
          CMemory::Alloc(mSize + 1, IAllocator::kHI_Aligned, IAllocator::kSC_Default, mFile.GetReadAlignment(), "NA", "uint8")));
      mRequest = NGameFile::async_read(mFile, mText.get(), mSize);
    }
    if (!mRequest->IsComplete()) {
      return false;
    }
    mText.get()[mSize] = 0;
    return true;
  }

  inline const char* GetText() const { return reinterpret_cast< const char* >(mText.get()); }
  inline ulong GetSize() const { return mSize; }

private:
  CGameFile mFile;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
  rstl::auto_ptr< uchar > mText;
  ulong mSize;
};

static inline void create_iowin(CArchitectureQueue& queue, int msgPriority, int drawPriority,
                                const rstl::ncrc_ptr< CIOWin >& win) {
  queue.Push(NArchMsg::CreateMsg_CreateIOWin(IOWinPriorities::EIOWinMsgPriority(msgPriority),
                                             IOWinPriorities::EIOWinDrawPriority(drawPriority), win));
}

CGameStartupIOWin::CGameStartupIOWin(COsContext& context, const rstl::ncrc_ptr< CGameGlobalObjects >& globals)
: CIOWin(rstl::string_l("GameStartupIOWin"))
, mState(kS_Start)
, mFrontEndStarted(false)
, mContext(context)
, mGlobals(globals) {}

CGameStartupIOWin::~CGameStartupIOWin() {}

CIOWin::EMessageResult CGameStartupIOWin::OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                                                    CIOWinUtils&) {
  EMessageResult result = mState == kS_WaitForFrontEnd || mState == kS_Done ? kMR_Normal : kMR_Exit;
  switch (message.GetType()) {
  case kAM_PrepareForShutdown:
    result = kMR_RemoveIOWin;
    break;
  case kAM_TimerTick:
    TimerTick(NArchMsg::GetParm_TimerTick(message).mDeltaTime, queue);
    break;
  case kAM_UserInput:
    if (mState != kS_Done) {
      if (RProductionFlags::gEnableProductionLoadTimeCheats) {
        NArchMsg::GetParm_UserInput(message);
      }
      result = kMR_Exit;
    }
    break;
  case kAM_GameFlowMessage: {
    const CArchMsgParmInt32 parm = NArchMsg::GetParm_GameFlowMessage(message);
    if (parm.mInt == NGameFlow::kGFM_Unknown12 || parm.mInt == NGameFlow::kGFM_Unknown14) {
      mFrontEndStarted = true;
    }
    break;
  }
  case kAM_FrameEnd:
    if (mState == kS_Done) {
      return kMR_RemoveIOWinAndExit;
    }
    break;
  case kAM_ExtraProcessingTick: {
    const long start = CStopwatch::Now();
    const float seconds = NArchMsg::GetParm_ExtraProcessingTick(message).GetSecondsLeft();
    bool busy = true;
    while (CStopwatch::ToSeconds(CStopwatch::Now() - start) < seconds && busy) {
      if (mState == kS_DiscoverAreaPaks) {
        busy = !HandleDiscoverAreaPaks();
      } else if (mState == kS_WaitForFileSystemCache) {
        busy = !HandleWaitBuildFileSystemCache();
      } else {
        busy = false;
      }
    }
    break;
  }
  default:
    break;
  }
  return result;
}

void CGameStartupIOWin::TimerTick(float, CArchitectureQueue& queue) {
  const long start = CStopwatch::Now();
  while (CStopwatch::ToMicroseconds(CStopwatch::Now() - start) < skMicrosecondsPerTick) {
    switch (mState) {
    case kS_Start:
      create_iowin(queue, 6, 0x13, rstl::make_ncrc_ptr< CErrorIOWin >(mContext));
      mRenderJob.reset(NEW CRenderJobProxy(rstl::make_ncrc_ptr< CStartupRenderJobBuilder >()));
      NextState();
    case kS_OpenVersionFile: {
      const rstl::string& name = CGameGlobalObjects::VersionFileName();
      if (CFileBasics::FileExists(name)) {
        mTextFile.reset(NEW CTextFile(name));
      }
      NextState();
    }
    case kS_ReadVersionFile:
      if (mTextFile.get() != nullptr && !mTextFile->Update()) {
        break;
      }
      if (mTextFile.get() != nullptr) {
        // The first line of it.
        const ulong size = mTextFile->GetSize();
        const char* const text = mTextFile->GetText();
        char line[size + 1];
        ulong length = 0;
        while (length < size && text[length] != '\n' && text[length] != '\r') {
          line[length] = text[length];
          ++length;
        }
        line[length] = '\0';
        CGameGlobalObjects::SetVersionInfo(rstl::string(line));
        mTextFile.reset();
      }
      NextState();
    case kS_OpenProductionFlags: {
      const rstl::string name(RProductionFlags::get_production_flags_file());
      if (CFileBasics::FileExists(name)) {
        mTextFile.reset(NEW CTextFile(name));
      }
      NextState();
    }
    case kS_ReadProductionFlags:
      if (mTextFile.get() != nullptr && !mTextFile->Update()) {
        break;
      }
      if (mTextFile.get() != nullptr) {
        RProductionFlags::load_production_flags(mTextFile->GetText(), uint(mTextFile->GetSize()));
        mTextFile.reset();
      }
      if (RProductionFlags::gLanguageOverride >= 0) {
        COsContext::SetLanguage(COsContext::ELanguage(RProductionFlags::gLanguageOverride));
      }
      if (RProductionFlags::gEnableProductionDumpExceptionHandler) {
        NXUserExceptionHandler::InstallDumpExceptionHandler();
      }
      NextState();
    case kS_LoadStartupUI:
      gpResourceFactoryImpl->LoadPakFile(CGameGlobalObjects::StartupUIPakFileName(),
                                         CResourceCollectionManager::EResourceCollectionPriority(3));
      NextState();
    case kS_WaitForStartupUI:
      if (!gpResourceFactoryImpl->CheckAllCollectionsLoaded()) {
        break;
      }
      NextState();
    case kS_FindLoadingScreenGroup:
      if (const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName("LoadingScreen_DGRP")) {
        const rstl::ncrc_ptr< CDependencyGroupManager > group =
            rstl::make_ncrc_ptr< CDependencyGroupManager >(gpResourceStore->GetObj(*tag));
        mGlobals->SetLoadingScreenDependencyGroup(group);
      }
      NextState();
    case kS_StartFileSystemCache:
      mFileSystemCache = rstl::auto_ptr< CFileSystemCache >(
          new ("NA", nullptr, IAllocator::kHI_TopOfHeap, IAllocator::kCA_FileSystem)
              CFileSystemCache(rstl::string_l("."), 20, 128));
      NextState();
    case kS_WaitForFileSystemCache:
      if (!HandleWaitBuildFileSystemCache()) {
        break;
      }
    case kS_LoadLoadingScreen: {
      CDependencyGroupManager* const group = mGlobals->LoadingScreenDependencyGroup();
      if (group != nullptr && !group->ResourceLimitedLockAndLoadAll(*gpResourceStore, skMostToLoad)) {
        break;
      }
      create_iowin(queue, 7, 0x10, rstl::make_ncrc_ptr< CLoadingScreenIOWin >());
      if (const CLoadingScreenIOWin* const screen = CLoadingScreenIOWin::Instance()) {
        screen->SendRenderJobMsg(CLoadingScreenRenderJob::MakeSetupDataMsg(screen->GetSetup()));
      }
      NextState();
    }
    case kS_CreateAudioManager:
      create_iowin(queue, 2, 0x16, rstl::make_ncrc_ptr< CAudioManagerIOWin >(mContext));
      NextState();
    case kS_AudioManagerCreated:
      NextState();
    case kS_LoadPaks: {
      if (const CFileSystemCache* const cache = NGameFile::get_file_system_cache()) {
        for (const rstl::string& file : cache->GetFiles()) {
          if (CStringExtras::EndsWith(file, rstl::string_l(".pak.patch"))) {
            gpResourceFactoryImpl->LoadPakFile(file, CResourceCollectionManager::EResourceCollectionPriority(1));
          }
        }
      }
      const rstl::string& misc = CGameGlobalObjects::MiscDataPakFileName();
      if (CGameFile::FileExistsInCache_NFS(misc)) {
        gpResourceFactoryImpl->LoadPakFile(misc, CResourceCollectionManager::EResourceCollectionPriority(4));
      }
      NextState();
    }
    case kS_WaitForPaks:
      if (!gpResourceFactoryImpl->CheckAllCollectionsLoaded()) {
        break;
      }
      NextState();
    case kS_DiscoverAreaPaks:
      if (!HandleDiscoverAreaPaks()) {
        break;
      }
    case kS_FindMiscGroup:
      if (const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName("MiscData_DGRP")) {
        const rstl::ncrc_ptr< CDependencyGroupManager > group =
            rstl::make_ncrc_ptr< CDependencyGroupManager >(gpResourceStore->GetObj(*tag));
        mGlobals->SetMiscDependencyGroup(group);
      }
      NextState();
    case kS_LoadMiscGroup: {
      CDependencyGroupManager* const group = mGlobals->MiscDependencyGroup();
      if (group != nullptr && !group->ResourceLimitedLockAndLoadAll(*gpResourceStore, skMostToLoad)) {
        break;
      }
      CGameGlobalObjects::InitializeGameBucketManager();
      CGameGlobalObjects::InitializeGameMemoryManager();
      CGameGlobalObjects::InitializeGameAreaMemoryManager();
      NextState();
    }
    case kS_MiscGroupLoaded:
      NextState();
    case kS_LoadShaderHints:
      if (!mShaderHints.valid()) {
        const CObjectTag* const tag = gpResourceFactory->GetResourceIdByName(skShaderHints);
        if (tag != nullptr && gpResourceStore->HasObject(*tag)) {
          mShaderHints = gpResourceStore->GetObj(skShaderHints);
        }
        if (!mShaderHints.valid()) {
          NextState();
          break;
        }
        mShaderHints->Lock();
      }
      if (!mShaderHints->IsLoaded()) {
        break;
      }
      mGlobals->SetShaderHintToken(mShaderHints);
      NextState();
      if (mRenderJob.get() != nullptr) {
        mRenderJob->SendMsg(CStartupRenderJob::TImportMaterials::Build(true));
      }
    case kS_WaitForMaterials:
      if (!sMaterialsImported) {
        break;
      }
      if (CGameArchitectureOptions* const options = CGameArchitectureOptions::Instance()) {
        options->Setx41(true);
      }
      if (const CLoadingScreenIOWin* const screen = CLoadingScreenIOWin::Instance()) {
        screen->SendRenderJobMsg(CLoadingScreenRenderJob::MakeSafeToUseBlendMsg());
      }
      queue.Push(NArchMsg::CreateMsg_GameSpecialEvent(NArchMsg::EGameSpecialEvent(0)));
      NextState();
      break;
    case kS_CreateGame: {
      mState = kS_WaitForFrontEnd;
      const rstl::ncrc_ptr< CUniverseInfo > universe = rstl::make_ncrc_ptr< CUniverseInfo >();
      const rstl::ncrc_ptr< CGameStateManager > gameState = rstl::make_ncrc_ptr< CGameStateManager >(universe);
      create_iowin(queue, 0x1c, 0x15, rstl::make_ncrc_ptr< CMainFlow >(gameState, mContext));
      create_iowin(queue, 4, 0x11, rstl::make_ncrc_ptr< CControllerStateIOWin >(gameState, mContext));
      create_iowin(queue, 1, 0, rstl::make_ncrc_ptr< CGamePreloadIOWin >());
      CPlayerControls::InitializePlayerControls();
      break;
    }
    case kS_WaitForFrontEnd:
      if (mFrontEndStarted) {
        mState = kS_Done;
      }
      break;
    case kS_Done:
      return;
    }
  }
}

bool CGameStartupIOWin::HandleWaitBuildFileSystemCache() {
  mFileSystemCache->Update();
  if (!mFileSystemCache->IsComplete()) {
    return false;
  }
  mGlobals->SetFileSystemCache(mFileSystemCache);
  mFileSystemCache = rstl::auto_ptr< CFileSystemCache >();
  NextState();
  return true;
}

bool CGameStartupIOWin::HandleDiscoverAreaPaks() {
  if (!gpAreaPakManager->DiscoverAreaPaks()) {
    return false;
  }
  NextState();
  return true;
}

bool CGameStartupIOWin::RequiresDraw(const CGameDrawState&) const { return true; }

bool CGameStartupIOWin::GetIsContinueDraw() const { return true; }

void CGameStartupIOWin::Draw(const CGameDrawState&, const CIOWinUtils&) const {
  if (mRenderJob.get() != nullptr && mState != kS_Done) {
    mRenderJob->Execute(rstl::ncrc_ptr< CSceneProxy >());
  }
}
