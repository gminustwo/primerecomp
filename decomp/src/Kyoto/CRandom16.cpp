#include "Kyoto/CRandom16.hpp"

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

const float CRandom16::skRangeMult = 1.f / (1 << 28);

CRandom16::CRandom16(uint seed) : mSeed(seed) {}

int CRandom16::RangeI(int min, int max) {
  return static_cast< int >(Advance() >> 16) % (max - min + 1) + min;
}

int CRandom16::Next() { return Advance() >> 16; }

float CRandom16::RangeF(float min, float max) { return (max - min) * AdvanceFloat() + min; }

float CRandom16::RangeDelta(float base, float range) { return AdvanceFloat() * range + base; }

float CRandom16::Float() { return AdvanceFloat(); }

CVector2f CRandom16::GetVector2f() {
  const float x = AdvanceFloat();
  const float y = AdvanceFloat();
  return CVector2f(x, y);
}

CVector3f CRandom16::GetVector3f() {
  const float x = AdvanceFloat();
  const float y = AdvanceFloat();
  const float z = AdvanceFloat();
  return CVector3f(x, y, z);
}

void CRandom16::GetVector2f(CVector2f* out) { *out = GetVector2f(); }

void CRandom16::GetVector3f(CVector3f* out) { *out = GetVector3f(); }
