#include "Kyoto/Animation/CCoordsNoScale.hpp"

#include "Kyoto/Streams/CInputStream.hpp"

const CCoordsNoScale CCoordsNoScale::sIdentity(CQuaternion(1.f, 0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f));

CCoordsNoScale::CCoordsNoScale(CInputStream& in) : mRotation(in), mTranslation(in) {}

void CCoordsNoScale::PutTo(COutputStream& out) const {
  mRotation.PutTo(out);
  mTranslation.PutTo(out);
}

CCoordsNoScale CCoordsNoScale::x_y(const CCoordsNoScale& x, const CCoordsNoScale& y) {
  const CVector3f translation = x.mRotation.Transform(y.mTranslation);
  return CCoordsNoScale(CQuaternion::Multiply(x.mRotation, y.mRotation), x.mTranslation + translation);
}

CCoordsNoScale CCoordsNoScale::xinv_y_local(const CCoordsNoScale& x, const CCoordsNoScale& y) {
  const CQuaternion inverse(x.mRotation.GetScalar(), -x.mRotation.AxisX(), -x.mRotation.AxisY(), -x.mRotation.AxisZ());
  const CQuaternion rotation = CQuaternion::MultiplyLocal(inverse, y.mRotation);
  return CCoordsNoScale(rotation, inverse.Transform(y.mTranslation - x.mTranslation));
}

CCoordsNoScale CCoordsNoScale::Slerp(const CCoordsNoScale& a, const CCoordsNoScale& b, float t) {
  const float s = 1.f - t;
  return CCoordsNoScale(CQuaternion::Slerp(a.mRotation, b.mRotation, t), s * a.mTranslation + t * b.mTranslation);
}

// Always the other byte order.
void CCoordsNoScale::LoadFromStream(CCoordsNoScale* to, int count, CInputStream& in) {
  const int size = count * int(sizeof(CCoordsNoScale));
  in.Get(to, size, CInputStream::kRA_Advance);
  uint* const words = reinterpret_cast< uint* >(to);
  for (int i = 0; i < size / int(sizeof(uint)); ++i) {
    words[i] = __builtin_bswap32(words[i]);
  }
}
