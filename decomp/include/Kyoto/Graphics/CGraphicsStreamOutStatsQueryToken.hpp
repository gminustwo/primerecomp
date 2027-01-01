#pragma once

#include "types.h"

class CGraphicsDeviceContext;

// The names of this and its fields are guesses.
struct SStreamOutStats {
  inline SStreamOutStats() : mPrimitivesWritten(0), mOverflowed(false) {}

  uint mPrimitivesWritten;
  bool mOverflowed; // there were more than fit
};
CHECK_SIZEOF(SStreamOutStats, 0x8);

// Counts what is written to the stream out buffer between Begin and End.
class CGraphicsStreamOutStatsQueryToken {
public:
  CGraphicsStreamOutStatsQueryToken();
  virtual ~CGraphicsStreamOutStatsQueryToken();
  virtual void Begin(CGraphicsDeviceContext& context) = 0;
  virtual void End(CGraphicsDeviceContext& context) = 0;
  virtual bool IsComplete(CGraphicsDeviceContext& context) = 0;
  virtual const SStreamOutStats& GetResults() const = 0;
};
CHECK_SIZEOF(CGraphicsStreamOutStatsQueryToken, 0x8);
