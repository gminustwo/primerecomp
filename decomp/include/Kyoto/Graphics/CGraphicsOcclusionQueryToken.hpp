#pragma once

#include "types.h"

class CGraphicsDeviceContext;

// Counts the pixels drawn between Begin and End.
class CGraphicsOcclusionQueryToken {
public:
  CGraphicsOcclusionQueryToken();
  virtual ~CGraphicsOcclusionQueryToken();
  virtual void Begin(CGraphicsDeviceContext& context) = 0;
  virtual void End(CGraphicsDeviceContext& context) = 0;
  virtual bool IsComplete(CGraphicsDeviceContext& context) = 0;
  virtual ulong GetPixelCount() = 0;
};
CHECK_SIZEOF(CGraphicsOcclusionQueryToken, 0x8);
