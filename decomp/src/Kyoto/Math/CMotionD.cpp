#include "Kyoto/Math/CMotionD.hpp"

#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CCoordsD.hpp"
#include "Kyoto/Math/CMatrix3d.hpp"
#include "Kyoto/Math/CMotion.hpp"
#include "Kyoto/Math/CTransform4d.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

const CMotionD CMotionD::sIdentity(CQuaternionD(1.0, 0.0, 0.0, 0.0), CVector3d(0.0, 0.0, 0.0));

CMotionD::CMotionD(const CCoords& coords)
: mRotation(coords.GetRotation()), mTranslation(coords.GetTranslation()) {}

CMotionD::CMotionD(const CCoordsD& coords)
: mRotation(coords.GetRotation()), mTranslation(coords.GetTranslation()) {}

CMotionD::CMotionD(CInputStream& in) : mRotation(in), mTranslation(in) {}

CMotionD CMotionD::Convert(const CTransform4d& xf) {
  const CMatrix3d rotation(xf.Get(0, 0), xf.Get(0, 1), xf.Get(0, 2), //
                           xf.Get(1, 0), xf.Get(1, 1), xf.Get(1, 2), //
                           xf.Get(2, 0), xf.Get(2, 1), xf.Get(2, 2));
  return CMotionD(CQuaternionD::FromMatrix(rotation),
                  CVector3d(xf.Get(0, 3), xf.Get(1, 3), xf.Get(2, 3)));
}

void CMotionD::PutTo(COutputStream& out) const {
  mRotation.PutTo(out);
  out.WriteUint64(__builtin_bit_cast(ulong, mTranslation.GetX()));
  out.WriteUint64(__builtin_bit_cast(ulong, mTranslation.GetY()));
  out.WriteUint64(__builtin_bit_cast(ulong, mTranslation.GetZ()));
}

CMotionD CMotionD::Translate(const CVector3d& offset, const CMotionD& motion) {
  const CVector3d translation = offset + motion.mTranslation;
  return CMotionD(motion.mRotation, translation);
}

CMotionD CMotionD::x_y(const CMotionD& x, const CMotionD& y) {
  const CVector3d translation = x.mTranslation + x.mRotation.Transform(y.mTranslation);
  return CMotionD(x.mRotation * y.mRotation, translation);
}

CMotionD CMotionD::x_y_ss(const CMotionD& x, const CMotionD& y) {
  return CMotionD(x.mRotation * y.mRotation, x.mTranslation + y.mTranslation);
}

CMotionD CMotionD::x_yinv(const CMotionD& x, const CMotionD& y) {
  const CQuaternionD rotation = x.mRotation * y.mRotation.Conjugate();
  return CMotionD(rotation, x.mTranslation + rotation.Transform(-y.mTranslation));
}

CMotionD CMotionD::xinv_y_ss(const CMotionD& x, const CMotionD& y) {
  return CMotionD(x.mRotation.Conjugate() * y.mRotation, y.mTranslation - x.mTranslation);
}

CMotionD CMotionD::xinv_y(const CMotionD& x, const CMotionD& y) {
  const CQuaternionD inverse = x.mRotation.Conjugate();
  const CVector3d translation = inverse.Transform(y.mTranslation - x.mTranslation);
  return CMotionD(inverse * y.mRotation, translation);
}

CMotionD CMotionD::x_yinv_ss(const CMotionD& x, const CMotionD& y) {
  return CMotionD(x.mRotation * y.mRotation.Conjugate(), x.mTranslation - y.mTranslation);
}

CMotionD CMotionD::Slerp(const CMotionD& a, const CMotionD& b, double t) {
  CMotionD result;
  result.mTranslation = a.mTranslation * (1.0 - t) + b.mTranslation * t;
  CQuaternionD::Slerp(result.mRotation, a.mRotation, b.mRotation, t);
  return result;
}

CMotion CMotionD::AsMotion() const {
  return CMotion(mRotation.AsQuaternion(), mTranslation.AsCVector3f());
}

CCoordsD CMotionD::AsCoordsD() const {
  return CCoordsD(mRotation, CVector3d::skOneVector, mTranslation);
}

CTransform4d CMotionD::BuildTransform() const {
  const double w = mRotation.GetScalar();
  const double x = mRotation.AxisX();
  const double y = mRotation.AxisY();
  const double z = mRotation.AxisZ();
  const double x2 = x + x;
  const double y2 = y + y;
  const double z2 = z + z;
  const double wx = w * x2;
  const double wy = w * y2;
  const double wz = w * z2;
  const double xx = x * x2;
  const double xy = x2 * y;
  const double xz = x2 * z;
  const double yy = y * y2;
  const double yz = y2 * z;
  const double zz = z * z2;
  return CTransform4d(1.0 - yy - zz, xy - wz, xz + wy, mTranslation.GetX(), //
                      xy + wz, 1.0 - xx - zz, yz - wx, mTranslation.GetY(), //
                      xz - wy, wx + yz, 1.0 - xx - yy, mTranslation.GetZ());
}

CTransform4d CMotionD::BuildTransformInv() const {
  const CMatrix3d m = mRotation.Conjugate().BuildTransform();
  const CVector3d v = -mTranslation;
  const CVector3d& zero = CVector3d::skZeroVector;
  return CTransform4d(
      m.Get(0, 0), m.Get(0, 1), m.Get(0, 2),
      v.GetX() * m.Get(0, 0) + v.GetY() * m.Get(0, 1) + v.GetZ() * m.Get(0, 2) + zero.GetX(), //
      m.Get(1, 0), m.Get(1, 1), m.Get(1, 2),
      v.GetX() * m.Get(1, 0) + v.GetY() * m.Get(1, 1) + v.GetZ() * m.Get(1, 2) + zero.GetY(), //
      m.Get(2, 0), m.Get(2, 1), m.Get(2, 2),
      v.GetX() * m.Get(2, 0) + v.GetY() * m.Get(2, 1) + v.GetZ() * m.Get(2, 2) + zero.GetZ());
}

void CMotionD::PrecisionFix() { mRotation = mRotation.PrecisionFix(); }

CVector3d CMotionD::Transform(const CVector3d& v) const {
  return mTranslation + mRotation.Transform(v);
}
