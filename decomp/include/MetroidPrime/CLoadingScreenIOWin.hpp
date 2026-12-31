#pragma once

#include "MetroidPrime/CIOWin.hpp"
#include "MetroidPrime/NGameFlow.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLoadingScreenSetup.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CRenderJobMsg;
class CRenderJobProxy;

// The loading screen: the picture of the area ahead, a turning ticker, and pictures that come and go when it takes
// long. The names of the fields and of the enum are guesses.
class CLoadingScreenIOWin : public CIOWin {
public:
  enum EShowBackground { kSB_Yes, kSB_No };

  // What the CLoadingScreenRenderJob needs to know in a frame.
  struct SUpdateData {
    SUpdateData();

    float mTime;
    float mTickerAlpha;
    float mBackgroundAlpha;
    float mStaticAlpha;
    EShowBackground mShowBackground;
    bool mClearScreen;
  };

  CLoadingScreenIOWin();
  ~CLoadingScreenIOWin() override;

  static CLoadingScreenIOWin* Instance();

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue, CIOWinUtils& utils) override;
  bool DoesDrawCoverScreen(const CGameDrawState& state) const override;
  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;

  bool IsActive() const;
  void UpdateRenderState(float dt);
  void FadeOut();
  void SendRenderJobMsg(const CRenderJobMsg& msg) const;
  void FadeIn(EShowBackground showBackground);
  void SetDeactivateMsg(NGameFlow::EGameFlowMessages message);
  inline const SLdrLoadingScreenSetup& GetSetup() const { return mSetup; } // the name is a guess

private:
  rstl::single_ptr< CRenderJobProxy > mRenderJob;
  SLdrLoadingScreenSetup mSetup;
  float mFadeRate; // the four rates are per second
  float mImageFadeInRate;
  float mImageFadeOutRate;
  float mStaticFadeRate;
  float mImageHoldEnd; // since the image appeared
  float mImageCycle;
  float mTargetAlpha;
  SUpdateData mUpdate;
  NGameFlow::EGameFlowMessages mDeactivateMessage; // it stays until this one comes

  friend struct SLoadingScreenIOWinLayout;
};
CHECK_SIZEOF(CLoadingScreenIOWin, 0x118);

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SLoadingScreenIOWinLayout {
  CHECK_OFFSETOF(CLoadingScreenIOWin, mSetup, 0x28);
  CHECK_OFFSETOF(CLoadingScreenIOWin, mFadeRate, 0xe0);
  CHECK_OFFSETOF(CLoadingScreenIOWin, mUpdate, 0xfc);
  CHECK_OFFSETOF(CLoadingScreenIOWin, mDeactivateMessage, 0x114);
};
#pragma clang diagnostic pop
