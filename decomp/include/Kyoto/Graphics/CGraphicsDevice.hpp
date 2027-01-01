#pragma once

#include "types.h"

// The graphics card, whatever the console.
class CGraphicsDevice {
public:
  CGraphicsDevice();
  virtual ~CGraphicsDevice();
  bool Init();
  void Shutdown();
};
CHECK_SIZEOF(CGraphicsDevice, 0x8);
