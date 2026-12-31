#pragma once

#include "Kyoto/Math/CAABox2i.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

// What the game as a program can be told. The names of the fields are guesses.
class CGameArchitectureOptions {
public:
  enum EPrimaryDisplay : int;

  CGameArchitectureOptions(const CAABox2i& screen);
  ~CGameArchitectureOptions();

  static const CGameArchitectureOptions* GetInstance();
  static CGameArchitectureOptions* Instance();

  rstl::single_ptr< ISlot >
  ConnectProcessMovedToForegroundSignal(const TFunctorR< void, CGameArchitectureOptions& >& functor);
  void NotifyProcessMovedToForeground();
  void SetPrimaryDisplay(EPrimaryDisplay display);

  inline bool Getx40() const { return x40_; }
  inline void Setx40(bool value) { x40_ = value; }
  inline void Setx41(bool value) { x41_ = value; }

private:
  EPrimaryDisplay mPrimaryDisplay;
  TSignalR< void, CGameArchitectureOptions& > mMovedToForeground;
  CAABox2i mScreen;
  bool x40_; // no more once there is no loading screen to draw
  bool x41_;
};
CHECK_SIZEOF(CGameArchitectureOptions, 0x48);
