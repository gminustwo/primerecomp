#pragma once

#include "MetroidPrime/CArchitectureMessage.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CGameDrawState;
class CIOWin;

namespace IOWinPriorities {

// Those with the lowest number come first.
enum EIOWinMsgPriority {};
enum EIOWinDrawPriority {};

} // namespace IOWinPriorities

// What a window may use of the others while it works.
class CIOWinUtils {
public:
  struct SFrameData {}; // the name is a guess; nothing is in it

  CIOWinUtils(TFunctorR< const rstl::ncrc_ptr< CIOWin >, const rstl::string& > findIOWin);

  const rstl::ncrc_ptr< CIOWin > FindIOWinByName(const rstl::string& name) const;
  void ClearFrameData();
  const SFrameData& GetFrameData() const;
  SFrameData& FrameData();

private:
  TFunctorR< const rstl::ncrc_ptr< CIOWin >, const rstl::string& > mFindIOWin;
  SFrameData mFrameData;
};

// A part of the game that gets the messages and draws.
class CIOWin {
public:
  enum EMessageResult { kMR_Normal, kMR_Exit, kMR_RemoveIOWinAndExit, kMR_RemoveIOWin };

  CIOWin(const rstl::string& name);
  virtual ~CIOWin() = 0;
  virtual EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue, CIOWinUtils& utils);
  // Whether nothing below it can be seen.
  virtual bool DoesDrawCoverScreen(const CGameDrawState& state) const;
  virtual bool RequiresDraw(const CGameDrawState& state) const;
  virtual bool GetIsContinueDraw() const; // false: those after it aren't drawn
  virtual bool GetIsForceDraw() const;    // even so
  virtual void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const;
  virtual void PreDraw() const;
  virtual void PostDraw(const CGameDrawState& state) const;

  const rstl::string& GetName() const;

private:
  rstl::string mName;
};
CHECK_SIZEOF(CIOWin, 0x20);
