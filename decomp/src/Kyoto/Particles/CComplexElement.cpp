#include "Kyoto/Particles/CComplexElement.hpp"

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "rstl/new.hpp"

using NEvaluator::CVarContext;
using NEvaluator::SAddVarAddress;

bool CComplexKeepInitial::GetValue(const CVarContext& ctx, int frame, void* out) const {
  return frame == 0 && mInput1->GetValue(ctx, frame, out);
}

bool CComplexKeepInitial::RebaseComplexOp(CBuildContext& ctx, IElement* parent) {
  return mInput1->RebaseComplexOp(ctx, parent);
}

bool CComplexWaterProxy::GetValue(const CVarContext& ctx, int frame, void* out) const {
  CVector3f& surface = ctx.Var< CVector3f >(mSurface);
  CColor4f16& color = ctx.Var< CColor4f16 >(mColor);
  const CActorInfoProxy* const actor = ctx.GetActorInfoProxy();
  if (actor == nullptr) {
    mInput2->GetValue(ctx, frame, surface);
    mInput3->GetValue(ctx, frame, color);
    return true;
  }
  CVector3f position = CVector3f::skZeroVector;
  if (mInput1->GetValue(ctx, frame, position) &&
      actor->GetWaterVolumeInfo(position, surface, color)) {
    return true;
  }
  mInput2->GetValue(ctx, frame, surface);
  mInput3->GetValue(ctx, frame, color);
  return false;
}

void CComplexWaterProxy::FinalizeRef(CBuildContext& ctx) {
  mInput1->FinalizeRef(ctx);
  mInput2->FinalizeRef(ctx);
  mInput3->FinalizeRef(ctx);
  mSurface = ctx.FinalizeRef(mSurface, 0xffff);
  mColor = ctx.FinalizeRef(mColor, 0xffff);
}

int CComplexWaterProxy::GatherRef(rstl::vector< SAddVarAddress >& refs,
                                  NEvaluator::EVarContext context, CBuildContext& ctx) const {
  mInput1->GatherRef(refs, context, ctx);
  mInput2->GatherRef(refs, context, ctx);
  mInput3->GatherRef(refs, context, ctx);
  return mSurface.mContext == context && mColor.mContext == context ? 0 : -1;
}

bool CComplexWaterProxy::RebaseComplexOp(CBuildContext& ctx, IElement* parent) {
  ctx.ReplaceDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Complex, 0, parent);
  return true;
}

CComplexRayCastProxy* CComplexRayCastProxy::LoadFromStream(CBuildContext& ctx, CInputStream& in) {
  CElementTypeVector position = CParticleDataFactory::GetVectorElement(ctx, in);
  CElementTypeVector noPoint = CParticleDataFactory::GetVectorElement(ctx, in);
  CElementTypeVector noNormal = CParticleDataFactory::GetVectorElement(ctx, in);
  const SAddVarAddress self(NEvaluator::kVC_System, NEvaluator::kVT_Complex, 1);
  const SAddVarAddress point =
      ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x2e, self);
  const SAddVarAddress normal =
      ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x2f, self);
  CComplexRayCastProxy* const element =
      new ("NA", nullptr) CComplexRayCastProxy(position, noPoint, noNormal, point, normal);
  ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Complex, 1, element);
  return element;
}

bool CComplexRayCastProxy::GetValue(const CVarContext& ctx, int frame, void* out) const {
  CVector3f& point = ctx.Var< CVector3f >(mPoint);
  CVector3f& normal = ctx.Var< CVector3f >(mNormal);
  const CActorInfoProxy* const actor = ctx.GetActorInfoProxy();
  if (actor == nullptr) {
    mInput2->GetValue(ctx, frame, point);
    mInput3->GetValue(ctx, frame, normal);
    return true;
  }
  CVector3f position = CVector3f::skZeroVector;
  if (mInput1->GetValue(ctx, frame, position) &&
      actor->GetSurfaceInfo(position, point, normal, frame == 0)) {
    return true;
  }
  mInput2->GetValue(ctx, frame, point);
  mInput3->GetValue(ctx, frame, normal);
  return false;
}

void CComplexRayCastProxy::FinalizeRef(CBuildContext& ctx) {
  mInput1->FinalizeRef(ctx);
  mInput2->FinalizeRef(ctx);
  mInput3->FinalizeRef(ctx);
  mPoint = ctx.FinalizeRef(mPoint, 0xffff);
  mNormal = ctx.FinalizeRef(mNormal, 0xffff);
}

int CComplexRayCastProxy::GatherRef(rstl::vector< SAddVarAddress >& refs,
                                    NEvaluator::EVarContext context, CBuildContext& ctx) const {
  mInput1->GatherRef(refs, context, ctx);
  mInput2->GatherRef(refs, context, ctx);
  mInput3->GatherRef(refs, context, ctx);
  return mPoint.mContext == context && mNormal.mContext == context ? 0 : -1;
}

bool CComplexRayCastProxy::RebaseComplexOp(CBuildContext& ctx, IElement* parent) {
  ctx.ReplaceDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Complex, 1, parent);
  return true;
}
