#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/TOneStatic.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAreaPakManager;
class CDependencyGroupManager;
class CFileSystemCache;
class CGameAreaMemoryManager;
class CGameBucketManager;
class CGameGraphics;
class CGameMemoryManager;
class CObjectId;
class COnlineManager;
class COsContext;
class CResourceFactory;
class CResourceStore;
class CSysAnimResourcesRef;
struct SGPUFrameTimingData;

namespace NScriptingDefaults {
class CDataManager;
} // namespace NScriptingDefaults

// What there is one of for as long as the program runs. The names of the fields are guesses.
class CGameGlobalObjects : public TOneStatic< CGameGlobalObjects > {
public:
  explicit CGameGlobalObjects(COsContext& context);
  ~CGameGlobalObjects();

  // First the resources go, then the memory they were in.
  void PrepareForShutdown();
  void ShutdownResourceSystem();
  void RegisterFactories();

  void SetLoadingScreenDependencyGroup(const rstl::ncrc_ptr< CDependencyGroupManager >& group);
  CDependencyGroupManager* LoadingScreenDependencyGroup();
  void SetUIDependencyGroup(const rstl::ncrc_ptr< CDependencyGroupManager >& group);
  CDependencyGroupManager* UIDependencyGroup();
  void SetMiscDependencyGroup(const rstl::ncrc_ptr< CDependencyGroupManager >& group);
  CDependencyGroupManager* MiscDependencyGroup();
  void SetFileSystemCache(rstl::auto_ptr< CFileSystemCache >& cache);
  void SetShaderHintToken(const rstl::optional_object< CToken >& token);

  static void SetVersionInfo(const rstl::string& version);
  static COnlineManager& OnlineManager();
  static const COnlineManager& GetOnlineManager();
  static const NScriptingDefaults::CDataManager& GetScriptingDefaultsDataManager();
  static NScriptingDefaults::CDataManager& ScriptingDefaultsDataManager();
  static CGameBucketManager& GameBucketManager();
  static const CGameBucketManager& GetGameBucketManager();
  static void InitializeGameBucketManager();
  static CGameMemoryManager& GameMemoryManager();
  static const CGameMemoryManager& GetGameMemoryManager();
  static void InitializeGameMemoryManager();
  static CGameAreaMemoryManager& GameAreaMemoryManager();
  static const CGameAreaMemoryManager& GetGameAreaMemoryManager();
  static bool HasGameAreaMemoryManager();
  static void InitializeGameAreaMemoryManager();
  static const rstl::string& StartupUIPakFileName();
  static const rstl::string& MiscDataPakFileName();
  static const rstl::string& KernelPakNoExt();
  static const rstl::string& VersionFileName();
  static const CObjectId& FrontEndId(); // what the title screen is called
  static bool IsBuildInfoValid(const char* info);
  static const char* GetBuildInfo();
  static float GetDrawCPUFrameTime();
  static void SetDrawCPUFrameTime(float seconds);
  static const SGPUFrameTimingData& GetGPUFrameTimingData();
  static void SetGPUFrameTimingData(const SGPUFrameTimingData& data);

private:
  static CGameGlobalObjects* spInstance; // the name is a guess

  rstl::single_ptr< CResourceFactory > mResourceFactory;
  rstl::strong_ptr< CResourceStore > mResourceStore;
  rstl::single_ptr< CAreaPakManager > mAreaPakManager;
  rstl::single_ptr< CSysAnimResourcesRef > mAnimResources;
  rstl::ncrc_ptr< CDependencyGroupManager > mLoadingScreenGroup;
  rstl::ncrc_ptr< CDependencyGroupManager > mUIGroup;
  rstl::ncrc_ptr< CDependencyGroupManager > mMiscGroup;
  rstl::single_ptr< COnlineManager > mOnlineManager;
  rstl::single_ptr< CFileSystemCache > mFileSystemCache;
  rstl::single_ptr< CGameBucketManager > mGameBucketManager;
  rstl::single_ptr< CGameMemoryManager > mGameMemoryManager;
  rstl::single_ptr< CGameAreaMemoryManager > mGameAreaMemoryManager;
  rstl::single_ptr< CGameGraphics > mGameGraphics;
  rstl::single_ptr< NScriptingDefaults::CDataManager > mScriptingDefaults;
  rstl::optional_object< CToken > mShaderHints;
  float mDrawCPUFrameTime;
  rstl::ncrc_ptr< SGPUFrameTimingData > mGPUFrameTiming;
};
CHECK_SIZEOF(CGameGlobalObjects, 0xb8);

extern const char* gpBuildInfo; // what build it is, as text
extern char* gpBuildInfoNc;     // the same text, before it is set
