#define MPR_GUID_TEXT

#include "MetroidPrime/CGameGlobalObjects.hpp"

#include "Collision/NCollision.hpp"
#include "Kyoto/Animation/CSysAnimResourcesRef.hpp"
#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSampleResourceLoader.hpp"
#include "Kyoto/Audio/CAudioSoundEffectResourceLoader.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CMovieLoader.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/CResourceLoaderManager.hpp"
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/CStoreManager.hpp"
#include "Kyoto/FileSystem/CFileSystemCache.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"
#include "Kyoto/Graphics/NRenderer.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/Particles/NParticle.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Terrain/CTerrainResourceLoader.hpp"
#include "Kyoto/Terrain/NTerrainFormat.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "MetroidPrime/CAreaPakManager.hpp"
#include "MetroidPrime/CDependencyGroupManager.hpp"
#include "MetroidPrime/CGameAreaMemoryManager.hpp"
#include "MetroidPrime/CGameBucketManager.hpp"
#include "MetroidPrime/CGameGraphics.hpp"
#include "MetroidPrime/CGameMemoryManager.hpp"
#include "MetroidPrime/COnlineManager.hpp"
#include "MetroidPrime/CPlayerControls.hpp"
#include "MetroidPrime/NMultiGameSetupManager.hpp"
#include "MetroidPrime/NScriptingDefaults.hpp"
#include "MetroidPrime/SGPUFrameTimingData.hpp"

extern const SFactoryDefinition FLooseDataFactoryDef;
extern const SFactoryDefinition FCharInfoFactoryDef;
extern const SFactoryDefinition FFiniteStateMachineFactoryDef;
extern const SFactoryDefinition FRuleFactoryDef;
extern const SFactoryDefinition FUniverseInfoFactoryDef;
extern const SFactoryDefinition FPathFindAreaFactoryDef;
extern const SFactoryDefinition FFontFactoryDef;
extern const SFactoryDefinition FVibrationFactoryDef;
extern const SFactoryDefinition DataEnumObjectFactoryDef;
extern const SFactoryDefinition FGameAreaFactoryDef;
extern const SFactoryDefinition FAudioBusHierarchyFactoryDef;
extern const SFactoryDefinition FAudioMIDIFactoryDef;
extern const SFactoryDefinition FAudioSampleBankFactoryDef;
extern const SFactoryDefinition FSamplerVoiceBankFactoryDef;
extern const SFactoryDefinition FMusicCueFactoryDef;
extern const SFactoryDefinition FMessageTableFactoryDef;
extern const SFactoryDefinition FDependencyGroupFactoryDef;
extern const SFactoryDefinition FGuiFrameFactoryDef;
extern const SFactoryDefinition FGuiMapFactoryDef;

IFactory* gpResourceFactory;
CResourceFactory* gpResourceFactoryImpl;
IObjectStore* gpResourceStore;
CAreaPakManager* gpAreaPakManager;
CGameGraphics* gpGameGraphics;
COsContext* gpOsContext;

// Whoever builds the game writes the text over the question marks; what follows makes room for it.
char gpBuildInfoMemory[] =
    "!#$RetroBuildInfoStamp!#$???\0"
    "PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD_PAD\0\0";
char* gpBuildInfoNc = gpBuildInfoMemory + 25;
const char* gpBuildInfo = gpBuildInfoNc;

CGameGlobalObjects* CGameGlobalObjects::spInstance;

// The names of the constants are guesses.
static const CObjectId skFrontEndId =
    CObjectId::FromString(rstl::string_l("8397a55d-605d-4200-a4ff-fa05c45efb44"));
static const rstl::string skStartupUIPakFileName = rstl::string_l("StartupUI.pak");
static const rstl::string skMiscDataPakFileName = rstl::string_l("MiscData.pak");
static const rstl::string skKernelPakNoExt = rstl::string_l("Kernel");
static const rstl::string skVersionFileName = rstl::string_l("version.txt");

CGameGlobalObjects::CGameGlobalObjects(COsContext& context)
: mResourceFactory(NEW CResourceFactory())
, mResourceStore(NEW CResourceStore(*mResourceFactory))
, mAreaPakManager(NEW CAreaPakManager())
, mAnimResources(NEW CSysAnimResourcesRef(false))
, mOnlineManager(NEW COnlineManager())
, mGameGraphics(NEW CGameGraphics())
, mScriptingDefaults(NEW NScriptingDefaults::CDataManager())
, mDrawCPUFrameTime(0.f)
, mGPUFrameTiming(rstl::make_ncrc_ptr< SGPUFrameTimingData >()) {
  spInstance = this;
  gpOsContext = &context;
  CStoreManager::AddStore(mResourceStore);
  mResourceFactory->SetStore(mResourceStore);
  gpResourceFactory = mResourceFactory.get();
  gpResourceFactoryImpl = mResourceFactory.get();
  gpResourceStore = mResourceStore.get();
  gpAreaPakManager = mAreaPakManager.get();
  gpGameGraphics = mGameGraphics.get();
}

CGameGlobalObjects::~CGameGlobalObjects() {
  gpGameGraphics = nullptr;
  gpResourceFactory = nullptr;
  gpResourceFactoryImpl = nullptr;
  gpResourceStore = nullptr;
  gpAreaPakManager = nullptr;
  spInstance = nullptr;
  NGameFile::set_file_system_cache(nullptr);
}

void CGameGlobalObjects::PrepareForShutdown() {
  mShaderHints.clear();
  if (mGameAreaMemoryManager.get() != nullptr) {
    while (!mGameAreaMemoryManager->ClearCachedDataAndReleaseAllocators()) {
      CGraphicsThreadProxy::TickMainThreadMaintenance();
      CAudioManager::UpdateForShutdown();
      CThread::YieldCurrentThread();
    }
    mGameAreaMemoryManager.reset();
  }
  CPlayerControls::ShutdownPlayerControls();
  NMultiGameSetupManager::UnregisterFactoriesAndLoaders();
  NMultiGameSetupManager::DestroyGlobals();
  mAreaPakManager.reset();
  mLoadingScreenGroup = rstl::ncrc_ptr< CDependencyGroupManager >();
}

// What an empty strong_ptr of the assignment below points to isn't known; the linker made its destructor one with
// IObjectStore's.
class CNoResourceStore : public CResourceStore {};

void CGameGlobalObjects::ShutdownResourceSystem() {
  mResourceFactory.reset();
  if (mGameMemoryManager.get() != nullptr) {
    while (!mGameMemoryManager->UpdateShutdown()) {
      CGraphicsThreadProxy::TickMainThreadMaintenance();
      CAudioManager::UpdateForShutdown();
      CThread::YieldCurrentThread();
    }
    mGameMemoryManager.reset();
  }
  mGameBucketManager.reset();
  rstl::strong_ptr< IObjectStore > none;
  mResourceStore = rstl::move(reinterpret_cast< rstl::strong_ptr< CNoResourceStore >& >(none));
  gpResourceFactory = nullptr;
  gpResourceFactoryImpl = nullptr;
  gpResourceStore = nullptr;
}

// The name is a guess.
template < typename T >
static rstl::ncrc_ptr< IResourceLoader > make_loader() {
  return rstl::make_ncrc_ptr< T >();
}

void CGameGlobalObjects::RegisterFactories() {
  typedef TFunctorR< rstl::ncrc_ptr< IResourceLoader > > FLoaderProvider;
  CResourceLoaderManager& loaders = gpResourceFactoryImpl->LoaderManager();
  loaders.AddFactory(FLooseDataFactoryDef);
  loaders.AddFactory(FCharInfoFactoryDef);
  loaders.AddFactory(FFiniteStateMachineFactoryDef);
  loaders.AddFactory(FRuleFactoryDef);
  loaders.AddFactory(FUniverseInfoFactoryDef);
  loaders.AddFactory(FPathFindAreaFactoryDef);
  loaders.AddFactory(FFontFactoryDef);
  loaders.AddFactory(FVibrationFactoryDef);
  loaders.AddFactory(DataEnumObjectFactoryDef);
  loaders.AddFactory(FGameAreaFactoryDef);
  loaders.AddFactory(FAudioBusHierarchyFactoryDef);
  loaders.AddFactory(FAudioMIDIFactoryDef);
  loaders.AddFactory(FAudioSampleBankFactoryDef);
  loaders.AddFactory(FSamplerVoiceBankFactoryDef);
  loaders.AddFactory(FMusicCueFactoryDef);
  loaders.AddFactory(FMessageTableFactoryDef);
  loaders.AddFactory(FDependencyGroupFactoryDef);
  loaders.AddFactory(FGuiFrameFactoryDef);
  loaders.AddFactory(FGuiMapFactoryDef);
  loaders.AddResourceLoaderProvider(__builtin_bswap32(NTerrainFormat::k4CC_TerrainAsset.GetValue()),
                                    FLoaderProvider(&make_loader< CTerrainResourceLoader >));
  loaders.AddResourceLoaderProvider('CSMP', FLoaderProvider(&make_loader< CAudioSampleResourceLoader >));
  loaders.AddResourceLoaderProvider('CAUD', FLoaderProvider(&make_loader< CAudioSoundEffectResourceLoader >));
  loaders.AddResourceLoaderProvider('FMV0', FLoaderProvider(&make_loader< CMovieLoader >));
  NParticle::register_loaders(&loaders);
  NRenderer::register_loaders(&loaders);
  NCollision::register_loaders(&loaders);
}

void CGameGlobalObjects::SetLoadingScreenDependencyGroup(const rstl::ncrc_ptr< CDependencyGroupManager >& group) {
  mLoadingScreenGroup = group;
}

CDependencyGroupManager* CGameGlobalObjects::LoadingScreenDependencyGroup() { return mLoadingScreenGroup.get(); }

void CGameGlobalObjects::SetUIDependencyGroup(const rstl::ncrc_ptr< CDependencyGroupManager >& group) {
  mUIGroup = group;
}

CDependencyGroupManager* CGameGlobalObjects::UIDependencyGroup() { return mUIGroup.get(); }

void CGameGlobalObjects::SetMiscDependencyGroup(const rstl::ncrc_ptr< CDependencyGroupManager >& group) {
  mMiscGroup = group;
}

CDependencyGroupManager* CGameGlobalObjects::MiscDependencyGroup() { return mMiscGroup.get(); }

void CGameGlobalObjects::SetFileSystemCache(rstl::auto_ptr< CFileSystemCache >& cache) {
  mFileSystemCache.reset(cache.owns() ? cache.release() : nullptr);
  NGameFile::set_file_system_cache(mFileSystemCache.get());
}

void CGameGlobalObjects::SetVersionInfo(const rstl::string& version) {
  static const ulong skRoom = gpBuildInfoMemory + sizeof(gpBuildInfoMemory) - gpBuildInfo;
  __builtin_memset(gpBuildInfoNc, 0, skRoom);
  if (skRoom != 0) {
    version.copy(gpBuildInfoNc, skRoom, 0);
  }
}

void CGameGlobalObjects::SetShaderHintToken(const rstl::optional_object< CToken >& token) { mShaderHints = token; }

COnlineManager& CGameGlobalObjects::OnlineManager() { return *spInstance->mOnlineManager; }

const COnlineManager& CGameGlobalObjects::GetOnlineManager() { return *spInstance->mOnlineManager; }

NScriptingDefaults::CDataManager& CGameGlobalObjects::ScriptingDefaultsDataManager() {
  return *spInstance->mScriptingDefaults;
}

const NScriptingDefaults::CDataManager& CGameGlobalObjects::GetScriptingDefaultsDataManager() {
  return *spInstance->mScriptingDefaults;
}

CGameBucketManager& CGameGlobalObjects::GameBucketManager() { return *spInstance->mGameBucketManager; }

const CGameBucketManager& CGameGlobalObjects::GetGameBucketManager() { return *spInstance->mGameBucketManager; }

void CGameGlobalObjects::InitializeGameBucketManager() {
  if (spInstance->mGameBucketManager.get() == nullptr) {
    spInstance->mGameBucketManager.reset(NEW CGameBucketManager());
  }
}

CGameMemoryManager& CGameGlobalObjects::GameMemoryManager() { return *spInstance->mGameMemoryManager; }

const CGameMemoryManager& CGameGlobalObjects::GetGameMemoryManager() { return *spInstance->mGameMemoryManager; }

void CGameGlobalObjects::InitializeGameMemoryManager() {
  if (spInstance->mGameMemoryManager.get() == nullptr) {
    spInstance->mGameMemoryManager.reset(NEW CGameMemoryManager());
  }
}

CGameAreaMemoryManager& CGameGlobalObjects::GameAreaMemoryManager() { return *spInstance->mGameAreaMemoryManager; }

const CGameAreaMemoryManager& CGameGlobalObjects::GetGameAreaMemoryManager() {
  return *spInstance->mGameAreaMemoryManager;
}

bool CGameGlobalObjects::HasGameAreaMemoryManager() {
  return spInstance != nullptr && spInstance->mGameAreaMemoryManager.get() != nullptr;
}

void CGameGlobalObjects::InitializeGameAreaMemoryManager() {
  if (spInstance->mGameAreaMemoryManager.get() == nullptr) {
    spInstance->mGameAreaMemoryManager.reset(NEW CGameAreaMemoryManager());
  }
}

const rstl::string& CGameGlobalObjects::StartupUIPakFileName() { return skStartupUIPakFileName; }

const rstl::string& CGameGlobalObjects::MiscDataPakFileName() { return skMiscDataPakFileName; }

const rstl::string& CGameGlobalObjects::KernelPakNoExt() { return skKernelPakNoExt; }

const rstl::string& CGameGlobalObjects::VersionFileName() { return skVersionFileName; }

const CObjectId& CGameGlobalObjects::FrontEndId() { return skFrontEndId; }

bool CGameGlobalObjects::IsBuildInfoValid(const char* info) {
  return CStringExtras::CompareCaseInsensitive(rstl::string_l("???"), rstl::string(info)) != 0;
}

const char* CGameGlobalObjects::GetBuildInfo() { return gpBuildInfo; }

float CGameGlobalObjects::GetDrawCPUFrameTime() { return spInstance->mDrawCPUFrameTime; }

void CGameGlobalObjects::SetDrawCPUFrameTime(float seconds) { spInstance->mDrawCPUFrameTime = seconds; }

const SGPUFrameTimingData& CGameGlobalObjects::GetGPUFrameTimingData() { return *spInstance->mGPUFrameTiming; }

void CGameGlobalObjects::SetGPUFrameTimingData(const SGPUFrameTimingData& data) {
  *spInstance->mGPUFrameTiming = data;
}
