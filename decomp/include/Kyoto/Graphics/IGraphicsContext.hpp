#pragma once

#include "types.h"

class COsContext;

// The names of the values are guesses.
enum EGraphicsContextFlags {
  kGCF_1 = 1 << 0,
  kGCF_HalfRate = 1 << 1 // 30 frames a second
};

// The window that the graphics device shows its pictures in.
class IGraphicsContext {
public:
  // The caller owns it.
  static IGraphicsContext* BuildContext(const COsContext& osContext, uint flags);

  virtual ~IGraphicsContext() {}
  virtual uint GetCreateFlags() const = 0;
};
