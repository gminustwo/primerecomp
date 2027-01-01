#pragma once

#include "types.h"

// What the shaders get.
struct SGlobalSystemValues_POD {
  SGlobalSystemValues_POD();

  float mAbsoluteModularTime;
  float x4_;
  float mInverseTonemapExposure;
  float xc_;
};
CHECK_SIZEOF(SGlobalSystemValues_POD, 0x10);

// Numbers that all shaders can use.
class CGraphicsSystemValues {
public:
  CGraphicsSystemValues();
  ~CGraphicsSystemValues();
  CGraphicsSystemValues& operator=(const CGraphicsSystemValues&) = default;

  void SetAbsoluteModularTime(float time);
  float GetAbsoluteModularTime() const;
  void SetInverseTonemapExposure(float exposure);
  float GetInverseTonemapExposure() const;

  // Has the shaders get them again.
  inline void MarkChanged() { mChanged = true; }

private:

  bool mChanged;
  SGlobalSystemValues_POD mValues;

  friend class CGraphicsDeviceContext_NVN;
};
CHECK_SIZEOF(CGraphicsSystemValues, 0x14);
