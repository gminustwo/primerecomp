#include "Kyoto/Math/CVector4i.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

const CVector4i CVector4i::skZeroVector(0, 0, 0, 0);

CVector4i::CVector4i(CInputStream& in)
: mX(in.ReadInt32()), mY(in.ReadInt32()), mZ(in.ReadInt32()), mW(in.ReadInt32()) {}

void CVector4i::PutTo(COutputStream& out) const {
  out.WriteInt32(mX);
  out.WriteInt32(mY);
  out.WriteInt32(mZ);
  out.WriteInt32(mW);
}

bool CVector4i::IsEqu(const CVector4i& other) const {
  return mX == other.mX && mY == other.mY && mZ == other.mZ && mW == other.mW;
}

bool CVector4i::IsLessThan(const CVector4i& other) const {
  return mX < other.mX && mY < other.mY && mZ < other.mZ && mW < other.mW;
}
