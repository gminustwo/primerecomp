#pragma once

#include "MetroidPrime/CIOWin.hpp"
#include "MetroidPrime/NArchMsg.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CRenderJobProxy;

// Fades to black in a second, then ends the game. The names of the fields are guesses.
class CFadeAndResetIOWin : public CIOWin {
public:
  enum EFadeAudio { kFA_Yes, kFA_No }; // the names are guesses

  CFadeAndResetIOWin(CArchMsgParmQuitGameplay::EQuitGameplayType type, EFadeAudio fadeAudio);
  ~CFadeAndResetIOWin() override;

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue, CIOWinUtils& utils) override;
  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;

private:
  float mFade;
  int mBlackTicks;
  CArchMsgParmQuitGameplay::EQuitGameplayType mQuitType;
  bool mFadeAudio;
  rstl::single_ptr< CRenderJobProxy > mRenderJob;
};
CHECK_SIZEOF(CFadeAndResetIOWin, 0x38);
