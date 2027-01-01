#pragma once

#include "types.h"

class CGraphicsDeviceContext;

// Tells when the graphics card has come to some point.
class CGraphicsEventToken {
public:
  CGraphicsEventToken();
  virtual ~CGraphicsEventToken();
  virtual void Submit(CGraphicsDeviceContext& context) = 0;
  virtual bool IsComplete(CGraphicsDeviceContext& context) = 0;
};
CHECK_SIZEOF(CGraphicsEventToken, 0x8);
