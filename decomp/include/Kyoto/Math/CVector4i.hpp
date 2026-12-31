#pragma once

#include "types.h"

class CInputStream;
class COutputStream;

class CVector4i {
public:
  CVector4i() = default;
  constexpr CVector4i(int x, int y, int z, int w) : mX(x), mY(y), mZ(z), mW(w) {}
  CVector4i(CInputStream& in);

  void PutTo(COutputStream& out) const;

  bool IsEqu(const CVector4i& other) const;
  bool IsLessThan(const CVector4i& other) const; // in all four

  static const CVector4i skZeroVector;

  inline int GetX() const { return mX; }
  inline int GetY() const { return mY; }
  inline int GetZ() const { return mZ; }
  inline int GetW() const { return mW; }
  inline void SetX(int v) { mX = v; }
  inline void SetY(int v) { mY = v; }
  inline void SetZ(int v) { mZ = v; }
  inline void SetW(int v) { mW = v; }

private:
  int mX;
  int mY;
  int mZ;
  int mW;
};
CHECK_SIZEOF(CVector4i, 0x10);
