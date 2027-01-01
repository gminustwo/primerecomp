#include "Kyoto/Math/CVector4f.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

const CVector4f CVector4f::skZeroVector(0.f, 0.f, 0.f, 0.f);
const CVector4f CVector4f::skOneVector(1.f, 1.f, 1.f, 1.f);
const float CVector4f::skMinNormalizableMagnitude = 1e-14f;
const float CVector4f::skMaxMagnitudeErrorAfterNormalize = 1e-5f;

CVector4f::CVector4f(CInputStream& in)
: mX(in.ReadReal32()), mY(in.ReadReal32()), mZ(in.ReadReal32()), mW(in.ReadReal32()) {}

void CVector4f::PutTo(COutputStream& out) const {
  out.WriteReal32(mX);
  out.WriteReal32(mY);
  out.WriteReal32(mZ);
  out.WriteReal32(mW);
}

CVector4f& CVector4f::Normalize() {
  *this = AsNormalized();
  return *this;
}

float CVector4f::Magnitude() const { return CMath::SqrtF(MagSquared()); }

float CVector4f::GetMinComponent() const {
  return CMath::FastMin(CMath::FastMin(mX, mY), CMath::FastMin(mZ, mW));
}

float CVector4f::GetMaxComponent() const {
  return CMath::FastMax(CMath::FastMax(mX, mY), CMath::FastMax(mZ, mW));
}

CVector4f CVector4f::AsNormalized() const {
  float inv = 1.f / Magnitude();
  return CVector4f(mX * inv, mY * inv, mZ * inv, mW * inv);
}

bool CVector4f::IsValid() const {
  return CMath::IsFinite(mX) && CMath::IsFinite(mY) && CMath::IsFinite(mZ) && CMath::IsFinite(mW);
}

bool CVector4f::IsNormalizable() const {
  return IsValid() && MagSquared() >= skMinNormalizableMagnitude * skMinNormalizableMagnitude;
}

bool CVector4f::CanBeNormalized() const {
  if (!IsValid()) {
    return false;
  }
  return !(__builtin_fabsf(mX) < __FLT_EPSILON__ && __builtin_fabsf(mY) < __FLT_EPSILON__ &&
           __builtin_fabsf(mZ) < __FLT_EPSILON__ && __builtin_fabsf(mW) < __FLT_EPSILON__);
}

bool CVector4f::IsEqu(const CVector4f& other, float epsilon) const {
  return __builtin_fabsf(mX - other.mX) <= epsilon && __builtin_fabsf(mY - other.mY) <= epsilon &&
         __builtin_fabsf(mZ - other.mZ) <= epsilon && __builtin_fabsf(mW - other.mW) <= epsilon;
}

bool CVector4f::IsLessThan(const CVector4f& other, float epsilon) const {
  return mX < other.mX + epsilon && mY < other.mY + epsilon && mZ < other.mZ + epsilon &&
         mW < other.mW + epsilon;
}
