#include "Kyoto/Math/CMotion.hpp"

#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static inline CQuaternion Conjugate(const CQuaternion& q) {
  return CQuaternion(q.GetScalar(), -q.GetVector());
}

CMotion::CMotion(const CCoords& coords)
: mRotation(coords.GetRotation()), mTranslation(coords.GetTranslation()) {}

CMotion::CMotion(CInputStream& in) : mRotation(in), mTranslation(in) {}

CMotion CMotion::Convert(const CTransform4f& xf) {
  return CMotion(CQuaternion::FromMatrix(xf.GetRotation()), xf.GetTranslation());
}

void CMotion::PutTo(COutputStream& out) const {
  mRotation.PutTo(out);
  mTranslation.PutTo(out);
}

CMotion CMotion::Translate(const CVector3f& offset, const CMotion& motion) {
  return CMotion(motion.mRotation, offset + motion.mTranslation);
}

CMotion CMotion::x_y(const CMotion& x, const CMotion& y) {
  const CVector3f translation = x.mTranslation + x.mRotation.Transform(y.mTranslation);
  return CMotion(CQuaternion::Multiply(x.mRotation, y.mRotation), translation);
}

CMotion CMotion::x_y_ss(const CMotion& x, const CMotion& y) {
  return CMotion(CQuaternion::Multiply(x.mRotation, y.mRotation), x.mTranslation + y.mTranslation);
}

CMotion CMotion::x_yinv(const CMotion& x, const CMotion& y) {
  const CQuaternion rotation = CQuaternion::Multiply(x.mRotation, Conjugate(y.mRotation));
  return CMotion(rotation, x.mTranslation + rotation.Transform(-y.mTranslation));
}

CMotion CMotion::xinv_y_ss(const CMotion& x, const CMotion& y) {
  return CMotion(CQuaternion::Multiply(Conjugate(x.mRotation), y.mRotation),
                 y.mTranslation - x.mTranslation);
}

CMotion CMotion::xinv_y(const CMotion& x, const CMotion& y) {
  const CQuaternion inverse = Conjugate(x.mRotation);
  const CVector3f translation = inverse.Transform(y.mTranslation - x.mTranslation);
  return CMotion(CQuaternion::Multiply(inverse, y.mRotation), translation);
}

CMotion CMotion::x_yinv_ss(const CMotion& x, const CMotion& y) {
  return CMotion(CQuaternion::Multiply(x.mRotation, Conjugate(y.mRotation)),
                 x.mTranslation - y.mTranslation);
}

CMotion CMotion::Slerp(const CMotion& a, const CMotion& b, float t) {
  const CVector3f translation = (1.f - t) * a.mTranslation + b.mTranslation * t;
  return CMotion(CQuaternion::Slerp(a.mRotation, b.mRotation, t), translation);
}

CCoords CMotion::AsCoords() const {
  return CCoords(mRotation, CVector3f::skOneVector, mTranslation);
}

CTransform4f CMotion::BuildTransform() const { return mRotation.BuildTransform4f(mTranslation); }

CTransform4f CMotion::BuildTransformInv() const {
  CTransform4f xf(Conjugate(mRotation).BuildTransform(), CVector3f::skZeroVector);
  xf.SetTranslation(xf * -mTranslation);
  return xf;
}

CVector3f CMotion::Transform(const CVector3f& v) const {
  return mTranslation + mRotation.Transform(v);
}
