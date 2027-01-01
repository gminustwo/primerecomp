#include "Kyoto/Particles/CBoolElement.hpp"

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/IParticleChar.hpp"

using NEvaluator::CVarContext;

bool CBEConstant::GetValue(const CVarContext& ctx, int frame, bool& out) const {
  out = mValue;
  return true;
}

bool CBERealLessThan::GetValue(const CVarContext& ctx, int frame, bool& out) const {
  float a = 0.f;
  mInput1->GetValue(ctx, frame, a);
  float b = 0.f;
  mInput2->GetValue(ctx, frame, b);
  out = a < b;
  return true;
}

bool CBERealLessThan::GetConstValue(bool& out) const {
  float a = 0.f;
  float b = 0.f;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = a < b;
  return true;
}

bool CBERealEqual::GetValue(const CVarContext& ctx, int frame, bool& out) const {
  float a = 0.f;
  mInput1->GetValue(ctx, frame, a);
  float b = 0.f;
  mInput2->GetValue(ctx, frame, b);
  out = a == b;
  return true;
}

bool CBERealEqual::GetConstValue(bool& out) const {
  float a = 0.f;
  float b = 0.f;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = a == b;
  return true;
}

bool CBENormalizeable::GetValue(const CVarContext& ctx, int frame, bool& out) const {
  CVector3f v(0.f, 0.f, 0.f);
  mInput1->GetValue(ctx, frame, v);
  out = v.IsNormalizable();
  return true;
}

bool CBENormalizeable::GetConstValue(bool& out) const {
  CVector3f v(0.f, 0.f, 0.f);
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = v.IsNormalizable();
  return true;
}

bool CBEMirrored::GetValue(const CVarContext& ctx, int frame, bool& out) const {
  out = ctx.mSystem->mMirrored;
  return true;
}

bool CBEExternalValue::GetValue(const CVarContext& ctx, int frame, bool& out) const {
  return mInput1->GetValue(ctx, frame, out);
}

bool CBEProxyValue::GetValue(const CVarContext& ctx, int frame, bool& out) const {
  return mInput1->GetValue(ctx, frame, out);
}

bool CBECharacterBool::GetValue(const CVarContext& ctx, int frame, bool& out) const {
  const IParticleChar* character = ctx.GetAnimContext();
  if (character == nullptr) {
    return false;
  }
  int id;
  if (!mInput1->GetValue(ctx, frame, id)) {
    return false;
  }
  return character->GetBool(&out, id);
}

bool CBENot::GetValue(const CVarContext& ctx, int frame, bool& out) const {
  bool v;
  if (!mInput1->GetValue(ctx, frame, v)) {
    return false;
  }
  out = !v;
  return true;
}

bool CBENot::GetConstValue(bool& out) const {
  bool v;
  if (!mInput1->GetConstValue(v)) {
    return false;
  }
  out = !v;
  return true;
}

bool CBEConstant::GetConstValue(bool& out) const {
  out = mValue;
  return true;
}
