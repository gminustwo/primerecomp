#pragma once

#include "types.h"

class CColor4f16;
class CVector3f;

// Something that changes a particle system's particles after each update.
class CWarp {
public:
  virtual ~CWarp() {}
  virtual bool UpdateWarp() = 0;
  // stride is the bytes from one particle's data to the next one's, in each of the arrays.
  virtual void ModifyParticles(int count, int stride, int* lifetimes, CVector3f* previousPositions,
                               CVector3f* positions, CVector3f* velocities, CColor4f16* colors,
                               float* lineLengthsOrSizes, float* lineWidthsOrRotations) = 0;
  virtual void Activate(bool active) = 0;
  virtual bool IsActivated() = 0;
  virtual uint Get4CharID() = 0;
};
CHECK_SIZEOF(CWarp, 0x8);
