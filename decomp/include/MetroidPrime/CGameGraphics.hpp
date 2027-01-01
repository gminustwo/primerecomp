#pragma once

#include "Kyoto/Math/CAABox2i.hpp"
#include "types.h"

// What part of the screen the game draws in, in pixels.
class CGameGraphics {
public:
  CGameGraphics();
  ~CGameGraphics();

  void SetContextBounds(const CAABox2i& bounds);
  const CAABox2i& GetContextBounds() const;
  int GetContextWidth() const;
  int GetContextHeight() const;
  inline void SetX10(bool value) { x10_ = value; } // MP1's filters with lines clear it
  inline bool GetX10() const { return x10_; }      // FXAA only runs when it is set

private:
  CAABox2i mContextBounds;
  bool x10_; // true
};
CHECK_SIZEOF(CGameGraphics, 0x14);

extern CGameGraphics* gpGameGraphics;
