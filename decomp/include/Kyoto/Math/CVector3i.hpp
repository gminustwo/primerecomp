#pragma once

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "types.h"

class CVector2i;
class CVector3f;

// Unlike CVector3f this still has the GameCube game's axes: Y is forward and Z is up.
class CVector3i {
public:
  CVector3i() = default;
  CVector3i(int x, int y, int z);
  explicit CVector3i(const CVector3f& v); // towards zero
  inline CVector3i(CInputStream& in)
  : mX(in.ReadInt32()), mY(in.ReadInt32()), mZ(in.ReadInt32()) {}

  static CVector3i FromXYZ(int x, int y, int z);
  static CVector3i FromRightForwardUp(int right, int forward, int up);
  static int Dot(const CVector3i& a, const CVector3i& b);
  static CVector3i Cross(const CVector3i& a, const CVector3i& b);

  int Magnitude() const;
  int MagSquared() const;
  inline void PutTo(COutputStream& out) const {
    out.WriteInt32(mX);
    out.WriteInt32(mY);
    out.WriteInt32(mZ);
  }
  CVector2i DropUp() const;
  CVector3i& operator+=(const CVector3i& other);
  CVector3i& operator-=(const CVector3i& other);
  CVector3i& operator*=(int s);
  CVector3i& operator/=(int s);

  inline int GetX() const { return mX; }
  inline int GetY() const { return mY; }
  inline int GetZ() const { return mZ; }
  inline void SetX(int v) { mX = v; }
  inline void SetY(int v) { mY = v; }
  inline void SetZ(int v) { mZ = v; }

  static const CVector3i skUpVector;
  static const CVector3i skDownVector;
  static const CVector3i skLeftVector;
  static const CVector3i skRightVector;
  static const CVector3i skForwardVector;
  static const CVector3i skBackVector;
  static const CVector3i skZeroVector;
  static const CVector3i skOneVector;

private:
  int mX;
  int mY;
  int mZ;
};
CHECK_SIZEOF(CVector3i, 0xc);

CVector3i operator+(const CVector3i& a, const CVector3i& b);
CVector3i operator-(const CVector3i& a, const CVector3i& b);
CVector3i operator*(const CVector3i& a, int s);
CVector3i operator*(int s, const CVector3i& a);
CVector3i operator/(const CVector3i& a, int s);
bool operator==(const CVector3i& a, const CVector3i& b);
bool operator!=(const CVector3i& a, const CVector3i& b);
