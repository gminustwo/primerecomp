#include "Kyoto/Particles/CMoverElement.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CMoverModifierElement.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/new.hpp"

using NEvaluator::CVarContext;
using NEvaluator::SAddVarAddress;

CMoverElement::CMoverElement(NEvaluator::EType type)
: IElement(NEvaluator::kVT_Mover, type), mParent(nullptr) {}

CSimpleMoverElement::CSimpleMoverElement(CBuildContext& ctx, CElementTypeVector& position,
                                         CElementTypeVector& velocity,
                                         CElementTypeRotation& rotation, CElementTypeVector& scale,
                                         CElementTypeMoverModifier& modifier,
                                         NEvaluator::EVarContext context, ushort component)
: CMoverElement(NEvaluator::kET_SimpleMoverElement)
, mModifier(modifier.get())
, mComponent(component) {
  if (context == NEvaluator::kVC_Component) {
    CAddVarBuilder* const vars = ctx.IndexedVarBuilder(context, mComponent);
    mPosition = vars->AddDefinedVar(context, NEvaluator::kVT_Vector, 0, position.get());
    mVelocity = vars->AddDefinedVar(context, NEvaluator::kVT_Vector, 1, velocity.get());
    if (rotation.get() != nullptr) {
      mRotation = vars->AddDefinedVar(context, NEvaluator::kVT_Rotation, 0, rotation.get());
    }
    if (scale.get() != nullptr) {
      mScale = vars->AddDefinedVar(context, NEvaluator::kVT_Vector, 2, scale.get());
    }
  } else if (context == NEvaluator::kVC_System) {
    mPosition = ctx.AddDefinedVar(context, NEvaluator::kVT_Vector,
                                  ctx.NewUndefinedVectorAddress(context), position.get());
    mVelocity = ctx.AddDefinedVar(context, NEvaluator::kVT_Vector,
                                  ctx.NewUndefinedVectorAddress(context), velocity.get());
    if (rotation.get() != nullptr) {
      mRotation = ctx.AddDefinedVar(context, NEvaluator::kVT_Rotation,
                                    ctx.NewUndefinedRotationAddress(context), rotation.get());
    }
    if (scale.get() != nullptr) {
      mScale = ctx.AddDefinedVar(context, NEvaluator::kVT_Vector,
                                 ctx.NewUndefinedVectorAddress(context), scale.get());
    }
  }
}

CSimpleMoverElement::~CSimpleMoverElement() {
  delete mModifier;
  mModifier = nullptr;
}

CSimpleMoverElement* CSimpleMoverElement::LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                                         NEvaluator::EVarContext context,
                                                         ushort component) {
  CElementTypeVector position = CParticleDataFactory::GetVectorElement(ctx, in);
  CElementTypeVector velocity = CParticleDataFactory::GetVectorElement(ctx, in);
  CElementTypeRotation rotation = CParticleDataFactory::GetRotationElement(ctx, in);
  CElementTypeVector scale = CParticleDataFactory::GetVectorElement(ctx, in);
  CElementTypeMoverModifier modifier =
      CParticleDataFactory::GetMoverModifierElement(ctx, in, context, component);
  return new ("NA", nullptr) CSimpleMoverElement(ctx, position, velocity, rotation, scale,
                                                 modifier, context, component);
}

bool CSimpleMoverElement::UpdateWithContext(const CVarContext& ctx) const {
  CVector3f& position = ctx.Var< CVector3f >(GetPositionAddlVarAddr());
  CVector3f& velocity = ctx.Var< CVector3f >(mVelocity);
  if (mModifier != nullptr) {
    mModifier->ApplyModifierChain(this, ctx, position, velocity);
  } else {
    position += velocity;
  }
  return true;
}

[[gnu::always_inline]] static inline void AddRef(rstl::vector< SAddVarAddress >& refs, const SAddVarAddress& address) {
  if (uint(refs.size() + 1) > uint(refs.capacity())) {
    refs.reserve(ulong(long(refs.capacity()) + 4));
  }
  refs.push_back(address);
}

int CSimpleMoverElement::GatherRef(rstl::vector< SAddVarAddress >& refs,
                                   NEvaluator::EVarContext context, CBuildContext& ctx) const {
  if (mPosition.mContext == context) {
    AddRef(refs, mPosition);
  }
  if (mVelocity.mContext == context) {
    AddRef(refs, mVelocity);
  }
  if (mRotation.mHasId && mRotation.mContext == context) {
    AddRef(refs, mRotation);
  }
  if (mScale.mHasId && mScale.mContext == context) {
    AddRef(refs, mScale);
  }
  IElement::GatherRef(refs, context, ctx);
  return 0;
}

void CSimpleMoverElement::FinalizeRef(CBuildContext& ctx) {
  if (mPosition.mContext == NEvaluator::kVC_Component) {
    CAddVarBuilder* const vars = ctx.IndexedVarBuilder(NEvaluator::kVC_Component, mComponent);
    mPosition = vars->FinalizeRef(ctx, mPosition);
    mVelocity = vars->FinalizeRef(ctx, mVelocity);
    if (mRotation.mHasId) {
      mRotation = vars->FinalizeRef(ctx, mRotation);
    }
    if (mScale.mHasId) {
      mScale = vars->FinalizeRef(ctx, mScale);
    }
  } else if (mPosition.mContext == NEvaluator::kVC_System) {
    mPosition = ctx.FinalizeRef(mPosition, 0xffff);
    mVelocity = ctx.FinalizeRef(mVelocity, 0xffff);
    if (mRotation.mHasId) {
      mRotation = ctx.FinalizeRef(mRotation, 0xffff);
    }
    if (mScale.mHasId) {
      mScale = ctx.FinalizeRef(mScale, 0xffff);
    }
  }
  IElement::FinalizeRef(ctx);
}

void CSimpleMoverElement::GatherInputs() { AddInput(mModifier); }

CSplineMoverElement::CSplineMoverElement(CBuildContext& ctx, IElement** points, int count,
                                         CElementTypeVector& offset,
                                         CElementTypeRotation& rotation, CElementTypeVector& scale,
                                         CElementTypeInt& duration, int splineType, ELoops loops,
                                         float start, NEvaluator::EVarContext context,
                                         ushort component)
: CMoverElement(NEvaluator::kET_SplineMoverElement)
, mOffset(offset.get())
, mRotation(rotation.get())
, mScale(scale.get())
, mDuration(duration.get())
, mSplineType(splineType)
, mLoops(loops)
, mStart(start)
, mComponent(component) {
  rstl::vector< SAddVarAddress >* const addresses =
      new ("NA", nullptr) rstl::vector< SAddVarAddress >();
  addresses->resize_uninitialized(ulong(long(count)));
  mPoints = rstl::single_ptr< rstl::vector< SAddVarAddress > >(addresses);

  CAddVarBuilder* vars;
  if (context == NEvaluator::kVC_Component) {
    vars = ctx.IndexedVarBuilder(context, mComponent);
  } else if (context == NEvaluator::kVC_System) {
    vars = ctx.VarBuilder(context, 0xffff);
  } else {
    return;
  }
  int id = vars->NewVectorId();
  for (auto it = mPoints->begin(); it != mPoints->end(); ++it) {
    *it = vars->AddDefinedVar(context, NEvaluator::kVT_Vector, id, *points);
    ++points;
    id = vars->NewVectorId();
  }
  mPosition =
      vars->AddDefinedVar(context, NEvaluator::kVT_Vector, id, static_cast< IElement* >(nullptr));
}

CSplineMoverElement::~CSplineMoverElement() {
  delete mOffset;
  mOffset = nullptr;
  delete mRotation;
  mRotation = nullptr;
  delete mScale;
  mScale = nullptr;
  delete mDuration;
  mDuration = nullptr;
}

CSplineMoverElement* CSplineMoverElement::LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                                         NEvaluator::EVarContext context,
                                                         ushort component) {
  IElement* points[20];
  const int count = CParticleDataFactory::GetArraySize(in);
  for (int i = 0; i < count; ++i) {
    points[i] = CParticleDataFactory::GetVectorElement(ctx, in).get();
  }
  CElementTypeVector offset = CParticleDataFactory::GetVectorElement(ctx, in);
  CElementTypeRotation rotation = CParticleDataFactory::GetRotationElement(ctx, in);
  CElementTypeVector scale = CParticleDataFactory::GetVectorElement(ctx, in);
  CElementTypeInt duration = CParticleDataFactory::GetIntElement(ctx, in);
  const int splineType = in.ReadInt32();
  const ELoops loops = ELoops(in.ReadBool());
  const float start = CMath::NeonMax(in.ReadReal32(), 0.f);
  return new ("NA", nullptr)
      CSplineMoverElement(ctx, points, count, offset, rotation, scale, duration, splineType, loops,
                          start, context, component);
}

bool CSplineMoverElement::UpdateWithContext(const CVarContext& ctx) const {
  CVector3f& position = ctx.Var< CVector3f >(mPosition);
  const int time = ctx.mTimes[0].mTime;
  int duration;
  mDuration->GetValue(ctx, time, duration);

  CMotionSpline spline(mLoops, float(duration), CMotionSpline::ESplineType(mSplineType));
  rstl::vector< CVector3f > points;
  points.resize_uninitialized(ulong(long(mPoints->size())));
  auto out = points.begin();
  for (auto it = mPoints->begin(); it != mPoints->end(); ++it) {
    *out = ctx.Var< CVector3f >(*it);
    ++out;
  }
  spline.Initialise(points);

  float at;
  if (!mLoops) {
    at = float(time);
  } else if (mStart == 0.f) {
    at = float(time % duration);
  } else {
    const float start = mStart * float(duration);
    at = start > float(time) ? float(time) : start;
    while (at > float(duration)) {
      at -= float(duration);
    }
  }
  position = spline.GetInterpolatedSplinePointByTime(at);

  CVector3f offset;
  CQuaternion rotation;
  CVector3f scale;
  mOffset->GetValue(ctx, time, offset);
  mRotation->GetValue(ctx, time, rotation);
  mScale->GetValue(ctx, time, scale);
  position = offset + rotation.TransformLocal(CVector3f(scale.GetX() * position.GetX(),
                                                        scale.GetY() * position.GetY(),
                                                        scale.GetZ() * position.GetZ()));
  return true;
}

int CSplineMoverElement::GatherRef(rstl::vector< SAddVarAddress >& refs,
                                   NEvaluator::EVarContext context, CBuildContext& ctx) const {
  for (auto it = mPoints->begin(); it != mPoints->end(); ++it) {
    if (it->mContext == context) {
      AddRef(refs, *it);
    }
  }
  IElement::GatherRef(refs, context, ctx);
  return 0;
}

void CSplineMoverElement::FinalizeRef(CBuildContext& ctx) {
  CAddVarBuilder* vars = nullptr;
  if (mPosition.mContext == NEvaluator::kVC_Component) {
    vars = ctx.IndexedVarBuilder(NEvaluator::kVC_Component, mComponent);
  } else if (mPosition.mContext == NEvaluator::kVC_System) {
    vars = ctx.VarBuilder(NEvaluator::kVC_System, 0xffff);
  }
  for (auto it = mPoints->begin(); it != mPoints->end(); ++it) {
    *it = vars->FinalizeRef(ctx, *it);
  }
  mPosition = vars->FinalizeRef(ctx, mPosition);
  IElement::FinalizeRef(ctx);
}

void CSplineMoverElement::GatherInputs() {
  IElement* const inputs[] = {mOffset, mRotation, mScale, mDuration};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 4));
}
