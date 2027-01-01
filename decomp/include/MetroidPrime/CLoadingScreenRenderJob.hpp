#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/SScissorTestState.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "MetroidPrime/CLoadingScreenIOWin.hpp"
#include "MetroidPrime/CLoadingScreenStatic.hpp"
#include "MetroidPrime/CLoadingScreenTicker.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLoadingScreenSetup.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

// Draws the loading screen. The names of the fields and of the enum are guesses.
class CLoadingScreenRenderJob : public IRenderJob {
public:
  enum EMsg { kM_ChangeScissor, kM_SetupData, kM_SafeToLoadAreaImage, kM_SafeToUseBlend, kM_Update };

  CLoadingScreenRenderJob();
  ~CLoadingScreenRenderJob() override;
  void Execute(CRenderManager& manager, CScene* scene) override;
  void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) override;

  static CRenderJobMsg MakeChangeScissorMsg(const SScissorTestState& scissor);
  static CRenderJobMsg MakeSetupDataMsg(const SLdrLoadingScreenSetup& setup);
  static CRenderJobMsg MakeSafeToLoadAreaImageMsg(const CObjectId& area);
  static CRenderJobMsg MakeSafeToUseBlendMsg();
  static CRenderJobMsg MakeUpdateMsg(const CLoadingScreenIOWin::SUpdateData& data);

  void TimerTick(float time);

private:
  rstl::auto_ptr< CMaterialInstanceData > mBackground;
  rstl::auto_ptr< CMaterialInstanceData > mNextBackground; // until it is there
  SScissorTestState mScissor;
  CLoadingScreenTicker mTicker;
  CLoadingScreenStatic mStatic;
  bool mInitialized;
  bool mReleaseBackground;
  bool mClearScreen;
  float mTickerAlpha;
  float mBackgroundAlpha;
  float mStaticAlpha;
  CLoadingScreenIOWin::EShowBackground mShowBackground;
  SLdrLoadingScreenSetup mSetup;
  CObjectTag mBackgroundTag;

  friend struct SLoadingScreenRenderJobLayout;
};
CHECK_SIZEOF(CLoadingScreenRenderJob, 0x1c0);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SLoadingScreenRenderJobLayout {
  CHECK_OFFSETOF(CLoadingScreenRenderJob, mScissor, 0x28);
  CHECK_OFFSETOF(CLoadingScreenRenderJob, mTicker, 0x70);
  CHECK_OFFSETOF(CLoadingScreenRenderJob, mStatic, 0xa8);
  CHECK_OFFSETOF(CLoadingScreenRenderJob, mTickerAlpha, 0xc4);
  CHECK_OFFSETOF(CLoadingScreenRenderJob, mSetup, 0xd8);
  CHECK_OFFSETOF(CLoadingScreenRenderJob, mBackgroundTag, 0x190);
};
#pragma clang diagnostic pop
