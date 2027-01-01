#include "Kyoto/Math/CCoords.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

constexpr CCoords CCoords::sIdentity(CQuaternion(1.f, 0.f, 0.f, 0.f), CVector3f(1.f, 1.f, 1.f),
                                     CVector3f(0.f, 0.f, 0.f));

static inline CVector3f Scaled(const CVector3f& v, const CVector3f& scale) {
  return CVector3f(v.GetX() * scale.GetX(), v.GetY() * scale.GetY(), v.GetZ() * scale.GetZ());
}

static inline CQuaternion Conjugate(const CQuaternion& q) {
  return CQuaternion(q.GetScalar(), -q.GetVector());
}

CCoords::CCoords(CInputStream& in) : mRotation(in), mScale(in), mTranslation(in) {}

void CCoords::PutTo(COutputStream& out) const {
  mRotation.PutTo(out);
  mScale.PutTo(out);
  mTranslation.PutTo(out);
}

// Only right for a y that isn't rotated or moved by x.
void CCoords::x_y_ss(CCoords* out, const CCoords& x, const CCoords& y) {
  out->mScale = Scaled(x.mScale, y.mScale);
  out->mTranslation = x.mTranslation + y.mTranslation;
  out->mRotation = CQuaternion::Multiply(x.mRotation, y.mRotation);
}

CCoords CCoords::x_y_noscale(const CCoords& x, const CCoords& y) {
  const CVector3f translation = x.mTranslation + x.mRotation.Transform(y.mTranslation);
  return CCoords(CQuaternion::Multiply(x.mRotation, y.mRotation), CVector3f::skOneVector,
                 translation);
}

CCoords CCoords::x_y(const CCoords& x, const CCoords& y) {
  if (x.IsScaledEvenly()) {
    const CVector3f translation =
        x.mTranslation + x.mRotation.Transform(Scaled(y.mTranslation, x.mScale));
    return CCoords(CQuaternion::Multiply(x.mRotation, y.mRotation), Scaled(x.mScale, y.mScale),
                   translation);
  }
  const CMatrix3f rotated = y.mRotation.BuildTransform();
  const CMatrix3f matrix = CMatrix3f::FromColumns(
      Scaled(rotated.GetColumn(0), x.mScale) * y.mScale.GetX(),
      Scaled(rotated.GetColumn(1), x.mScale) * y.mScale.GetY(),
      Scaled(rotated.GetColumn(2), x.mScale) * y.mScale.GetZ());
  const CVector3f translation =
      x.mTranslation + x.mRotation.Transform(Scaled(x.mScale, y.mTranslation));
  CVector3f scale;
  const CQuaternion rotation = CQuaternion::BuildFromNonOrthogonal(matrix, &scale);
  return CCoords(CQuaternion::Multiply(x.mRotation, rotation), scale, translation);
}

void CCoords::x_yinv_ss(CCoords* out, const CCoords& x, const CCoords& y) {
  out->mRotation = CQuaternion::Multiply(x.mRotation, Conjugate(y.mRotation));
  out->mTranslation = x.mTranslation - y.mTranslation;
  out->mScale = CVector3f(x.mScale.GetX() / y.mScale.GetX(), x.mScale.GetY() / y.mScale.GetY(),
                          x.mScale.GetZ() / y.mScale.GetZ());
}

void CCoords::xinv_y(CCoords* out, const CCoords& x, const CCoords& y) {
  const CMatrix3f inverse = Conjugate(x.mRotation).BuildTransform();
  const CVector3f invScale(1.f / x.mScale.GetX(), 1.f / x.mScale.GetY(), 1.f / x.mScale.GetZ());
  const CMatrix3f toX = CMatrix3f::FromColumns(Scaled(inverse.GetColumn(0), invScale),
                                               Scaled(inverse.GetColumn(1), invScale),
                                               Scaled(inverse.GetColumn(2), invScale));
  const CMatrix3f rotated = y.mRotation.BuildTransform();
  const CMatrix3f matrix = CMatrix3f::FromColumns(rotated.GetColumn(0) * y.mScale.GetX(),
                                                  rotated.GetColumn(1) * y.mScale.GetY(),
                                                  rotated.GetColumn(2) * y.mScale.GetZ());
  out->mTranslation = toX * (y.mTranslation - x.mTranslation);
  out->mRotation = CQuaternion::BuildFromNonOrthogonal(toX * matrix, &out->mScale);
}

CCoords CCoords::xinv_y_noscale_local(const CCoords& x, const CCoords& y) {
  const CQuaternion inverse = Conjugate(x.mRotation);
  const CQuaternion rotation = CQuaternion::MultiplyLocal(inverse, y.mRotation);
  return CCoords(rotation, y.mScale, inverse.Transform(y.mTranslation - x.mTranslation));
}

void CCoords::Slerp(CCoords* out, const CCoords& a, const CCoords& b, float t) {
  out->mScale = a.mScale * (1.f - t) + b.mScale * t;
  out->mTranslation = a.mTranslation * (1.f - t) + b.mTranslation * t;
  out->mRotation = CQuaternion::Slerp(a.mRotation, b.mRotation, t);
}

CTransform4f CCoords::BuildTransform() const {
  return mRotation.BuildTransform4f(mTranslation, mScale);
}

CTransform4f CCoords::operator*(const CTransform4f& xf) const { return BuildTransform() * xf; }

CTransform4f CCoords::x_y_as_transform(const CCoords& x, const CCoords& y) {
  if (x.IsScaledEvenly()) {
    const CVector3f translation =
        x.mTranslation + x.mRotation.Transform(Scaled(y.mTranslation, x.mScale));
    return CQuaternion::Multiply(x.mRotation, y.mRotation)
        .BuildTransform4f(translation, Scaled(x.mScale, y.mScale));
  }
  return x.mRotation.BuildTransform4f(x.mTranslation, x.mScale) *
         y.mRotation.BuildTransform4f(y.mTranslation, y.mScale);
}

CVector3f CCoords::Transform(const CVector3f& v) const {
  return mTranslation + mRotation.Transform(Scaled(mScale, v));
}

CVector3f CCoords::TransformVelocity(const CVector3f& v) const {
  return mRotation.Transform(Scaled(mScale, v));
}

CCoords CCoords::Convert(const CTransform4f& xf) {
  CVector3f scale;
  const CQuaternion rotation = CQuaternion::BuildFromNonOrthogonal(xf.BuildMatrix3f(), &scale);
  return CCoords(rotation, scale, xf.GetTranslation());
}

void CCoords::TranslationInv(CVector3f* out, const CCoords& coords) {
  const CVector3f scale(FastReciprocalF(coords.mScale.GetX()),
                        FastReciprocalF(coords.mScale.GetY()),
                        FastReciprocalF(coords.mScale.GetZ()));
  *out = Scaled(coords.mRotation.TransformInv(-coords.mTranslation), scale);
}
