#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/FileSystem/CFileSystemCache.hpp"
#include "MetroidPrime/CIOWin.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CDependencyGroup;
class CGameGlobalObjects;
class COsContext;
class CRenderJobProxy;

// What happens between the start of the program and the title screen, one step after another. The names of the fields
// and of the steps are guesses.
class CGameStartupIOWin : public CIOWin {
public:
  CGameStartupIOWin(COsContext& context, const rstl::ncrc_ptr< CGameGlobalObjects >& globals);
  ~CGameStartupIOWin() override;

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue, CIOWinUtils& utils) override;
  bool RequiresDraw(const CGameDrawState& state) const override;
  bool GetIsContinueDraw() const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;

  void TimerTick(float dt, CArchitectureQueue& queue);
  // Whether that is done.
  bool HandleWaitBuildFileSystemCache();
  bool HandleDiscoverAreaPaks();

private:
  enum EState {
    kS_Start,
    kS_OpenVersionFile,
    kS_ReadVersionFile,
    kS_OpenProductionFlags,
    kS_ReadProductionFlags,
    kS_LoadStartupUI,
    kS_WaitForStartupUI,
    kS_FindLoadingScreenGroup,
    kS_StartFileSystemCache,
    kS_WaitForFileSystemCache,
    kS_LoadLoadingScreen,
    kS_CreateAudioManager,
    kS_AudioManagerCreated,
    kS_LoadPaks,
    kS_WaitForPaks,
    kS_DiscoverAreaPaks,
    kS_FindMiscGroup,
    kS_LoadMiscGroup,
    kS_MiscGroupLoaded,
    kS_LoadShaderHints,
    kS_WaitForMaterials,
    kS_CreateGame,
    kS_WaitForFrontEnd,
    kS_Done,
  };

  // A small file that is read whole, with a zero behind it.
  class CTextFile;

  inline void NextState() { mState = EState(mState + 1); }

  EState mState;
  bool mFrontEndStarted;
  COsContext& mContext;
  rstl::single_ptr< CRenderJobProxy > mRenderJob;
  rstl::ncrc_ptr< CGameGlobalObjects > mGlobals;
  rstl::optional_object< CToken > x48_; // never set
  rstl::auto_ptr< CFileSystemCache > mFileSystemCache;
  rstl::single_ptr< CTextFile > mTextFile;
  rstl::optional_object< TCachedToken< CDependencyGroup > > x78_; // never set
  CAudioHandle x94_;                                              // never set
  rstl::optional_object< CToken > mShaderHints;
};
CHECK_SIZEOF(CGameStartupIOWin, 0xb0);
