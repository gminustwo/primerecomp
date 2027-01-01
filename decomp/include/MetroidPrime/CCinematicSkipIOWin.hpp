#pragma once

#include "MetroidPrime/CIOWin.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CRenderJobProxy;

// Fades to black when a cinematic is skipped, and back. The names of the fields and of the enum are guesses.
class CCinematicSkipIOWin : public CIOWin {
public:
  enum EState { kS_FadeIn, kS_Hold, kS_Covered, kS_FadeOut };

  explicit CCinematicSkipIOWin(bool blockInput);
  ~CCinematicSkipIOWin() override;

  static CCinematicSkipIOWin* Instance();

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue, CIOWinUtils& utils) override;
  bool DoesDrawCoverScreen(const CGameDrawState& state) const override;
  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;
  void UpdateState(float dt, EMessageResult& result);

  inline bool IsCovered() const { return mState == kS_Covered; } // the name is a guess
  inline void Leave() { mState = kS_FadeOut; } // the name is a guess

private:
  EState mState;
  float mFade;     // up to half a second
  float mHoldTime; // left when it is all black
  bool mBlockInput; // and time, for what is below, until it is all black
  rstl::single_ptr< CRenderJobProxy > mRenderJob;
};
CHECK_SIZEOF(CCinematicSkipIOWin, 0x38);
