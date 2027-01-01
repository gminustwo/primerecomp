#include "Kyoto/Particles/CUVTransformElement.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"

using NEvaluator::CVarContext;

inline void CUVTransformAddtlVarAddr::AddVar(CBuildContext& ctx, NEvaluator::EVarContext context,
                                             int which, CElementTypeReal& value) {
  if (value.get() == nullptr) {
    return;
  }
  const bool isConstant = value->IsConstant(nullptr);
  float constant;
  if (isConstant && value->GetConstValue(constant) &&
      constant == SUVTransform::skUvTransformDefaults[which]) {
    delete value.get();
    return;
  }
  mVars[which] = ctx.AddDefinedVar(isConstant ? NEvaluator::EVarContext(0) : context,
                                   NEvaluator::kVT_Real, 0xb + which, value.get());
  ++mCount;
}

CUVTransformAddtlVarAddr::CUVTransformAddtlVarAddr(
    CBuildContext& ctx, NEvaluator::EVarContext context, CElementTypeReal& offsetX,
    CElementTypeReal& offsetY, CElementTypeReal& scaleX, CElementTypeReal& scaleY,
    CElementTypeReal& rotation)
: CElementAddtlVars< 5 >(NEvaluator::kVT_TextureTransform, NEvaluator::kET_UVTransformAddtlVarAddr) {
  AddVar(ctx, context, 0, offsetX);
  AddVar(ctx, context, 1, offsetY);
  AddVar(ctx, context, 2, scaleX);
  AddVar(ctx, context, 3, scaleY);
  AddVar(ctx, context, 4, rotation);
}

// The effect's variable or a particle's, or else the usual value.
static inline float GetVar(const CVarContext& ctx, const NEvaluator::SAddVarAddress& address,
                           const float& usual) {
  const float* var = &usual;
  if (address.mHasId) {
    var = (address.mContext == 0 ? ctx.mVars[0] : ctx.mVars[2]) + address.mPlace;
  }
  return *var;
}

bool CUVTransformAddtlVarAddr::GetValue(const CVarContext& ctx, int frame,
                                        SUVTransform& out) const {
  const float* const usual = SUVTransform::skUvTransformDefaults;
  out.mOffsetX = GetVar(ctx, mVars[0], usual[0]);
  out.mOffsetY = GetVar(ctx, mVars[1], usual[1]);
  out.mScaleX = GetVar(ctx, mVars[2], usual[2]);
  out.mScaleY = GetVar(ctx, mVars[3], usual[3]);
  out.mRotation = GetVar(ctx, mVars[4], usual[4]);
  out.mValid = mVars[0].mHasId || mVars[1].mHasId || mVars[2].mHasId || mVars[3].mHasId ||
               mVars[4].mHasId;
  return true;
}

template < uint N >
void CElementAddtlVars< N >::FinalizeRef(CBuildContext& ctx) {
  for (auto it = mVars.begin(); it != mVars.end(); ++it) {
    if (it->mHasId) {
      *it = ctx.FinalizeRef(*it, 0xffff);
    }
  }
}

template < uint N >
int CElementAddtlVars< N >::GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs,
                                      NEvaluator::EVarContext context, CBuildContext& ctx) const {
  refs.reserve(ulong(refs.size()) + mCount);
  for (auto it = mVars.begin(); it != mVars.end(); ++it) {
    if (it->mHasId && it->mContext == context) {
      refs.push_back(*it);
    }
  }
  return mVars[0].mId;
}

template class CElementAddtlVars< 5 >;
