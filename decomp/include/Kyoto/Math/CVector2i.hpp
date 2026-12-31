#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "types.h"

class CVector2i {
public:
  CVector2i() = default;
  constexpr CVector2i(int x, int y) : mX(x), mY(y) {}
  inline CVector2i(CInputStream& in) : mX(in.ReadInt32()), mY(in.ReadInt32()) {}

  static int Dot(const CVector2i& a, const CVector2i& b);
  static int Cross(const CVector2i& a, const CVector2i& b);

  int Magnitude() const;
  int MagSquared() const;
  CVector2i& operator+=(const CVector2i& other);
  CVector2i& operator-=(const CVector2i& other);
  CVector2i& operator*=(int s);
  CVector2i& operator/=(int s);

  inline int GetX() const { return mX; }
  inline int GetY() const { return mY; }
  inline void SetX(int v) { mX = v; }
  inline void SetY(int v) { mY = v; }

  static const CVector2i skZeroVector;
  static const CVector2i skOneVector;

private:
  int mX;
  int mY;
};
CHECK_SIZEOF(CVector2i, 0x8);

CVector2i operator+(const CVector2i& a, const CVector2i& b);
CVector2i operator-(const CVector2i& a, const CVector2i& b);
CVector2i operator-(const CVector2i& a);
CVector2i operator*(const CVector2i& a, int s);
CVector2i operator*(int s, const CVector2i& a);
CVector2i operator/(const CVector2i& a, int s);
bool operator==(const CVector2i& a, const CVector2i& b);
bool operator!=(const CVector2i& a, const CVector2i& b);
