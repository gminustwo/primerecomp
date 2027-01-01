#include "Kyoto/Particles/CMoverModifierElement.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/SinCos.hpp"
#include "Kyoto/Particles/CMoverElement.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/NParticlePhysicsWorld.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/new.hpp"
#include "rstl/string.hpp"

using NEvaluator::CVarContext;

CMoverModifierElement::~CMoverModifierElement() {
  delete mNext;
  mNext = nullptr;
}

void CMoverModifierElement::GatherInputs() {}

bool CMoverModifierElement::ApplyModifierChain(const CMoverElement* mover, const CVarContext& ctx,
                                               CVector3f& position, CVector3f& velocity) const {
  const CMoverModifierElement* last = nullptr;
  for (const CMoverModifierElement* it = this; it != nullptr; it = it->mNext) {
    it->Apply(mover, ctx, position, velocity);
    last = it;
  }
  // A collision has moved it already.
  if (last != nullptr && last->GetType() != NEvaluator::kET_CollisionMoverModifierElement) {
    position = velocity + position;
  }
  return false;
}

CMoverModifierElement_Sub1::~CMoverModifierElement_Sub1() {
  delete mInput1;
  mInput1 = nullptr;
}

void CMoverModifierElement_Sub1::GatherInputs() {
  IElement* const inputs[] = {mNext, mInput1};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 2));
}

CMoverModifierElement_Sub2::~CMoverModifierElement_Sub2() {
  delete mInput2;
  mInput2 = nullptr;
}

void CMoverModifierElement_Sub2::GatherInputs() {
  IElement* const inputs[] = {mNext, mInput1, mInput2};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 3));
}

CMoverModifierElement_Sub3::~CMoverModifierElement_Sub3() {
  delete mInput3;
  mInput3 = nullptr;
}

void CMoverModifierElement_Sub3::GatherInputs() {
  IElement* const inputs[] = {mNext, mInput1, mInput2, mInput3};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 4));
}

CMoverModifierElement_Sub4::~CMoverModifierElement_Sub4() {
  delete mInput4;
  mInput4 = nullptr;
}

void CMoverModifierElement_Sub4::GatherInputs() {
  IElement* const inputs[] = {mNext, mInput1, mInput2, mInput3, mInput4};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 5));
}

// Turns a direction from the modifier's space into the mover's.
static void ToMoverSpace(uchar space, const CMoverElement* mover, const CVarContext& ctx,
                         CVector3f& v) {
  if (space == CMoverModifierElement::kS_World) {
    const CMoverElement* turned = mover->GetParent();
    while (turned != nullptr && !turned->HasValidRotationAddlVarAddr()) {
      turned = turned->GetParent();
    }
    if (turned == nullptr) {
      return;
    }
    CQuaternion rotation = CQuaternion::sNoRotation;
    for (const CMoverElement* it = mover->GetParent(); it != nullptr; it = it->GetParent()) {
      if (it->HasValidRotationAddlVarAddr()) {
        rotation =
            CQuaternion::Multiply(rotation, ctx.Var< CQuaternion >(it->GetRotationAddlVarAddr()));
      }
    }
    v = rotation.TransformInvLocal(v);
  } else if (space == CMoverModifierElement::kS_Local) {
    if (mover->HasValidRotationAddlVarAddr()) {
      v = ctx.Var< CQuaternion >(mover->GetRotationAddlVarAddr()).TransformLocal(v);
    }
  }
}

// What costs time to evaluate becomes a variable.
static inline void Store(CElementTypeReal& element, CBuildContext& ctx,
                         NEvaluator::EVarContext context, ushort component) {
  if (element->NeedsStorage(nullptr)) {
    CParticleDataFactory::ModifyRealElementForStorage(element, ctx, context, component);
  }
}
static inline void Store(CElementTypeVector& element, CBuildContext& ctx,
                         NEvaluator::EVarContext context, ushort component) {
  if (element->NeedsStorage(nullptr)) {
    CParticleDataFactory::ModifyVectorElementForStorage(element, ctx, context, component);
  }
}

CGravityMoverModifierElement*
CGravityMoverModifierElement::LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                             NEvaluator::EVarContext context, ushort component) {
  CElementTypeVector force = CParticleDataFactory::GetVectorElement(ctx, in);
  const uchar space = in.ReadUint8();
  Store(force, ctx, context, component);
  return new ("NA", nullptr) CGravityMoverModifierElement(force, space);
}

bool CGravityMoverModifierElement::Apply(const CMoverElement* mover, const CVarContext& ctx,
                                         CVector3f& position, CVector3f& velocity) const {
  CVector3f force;
  mInput1->GetValue(ctx, ctx.mTimes[0].mTime, force);
  if (mSpace != kS_Parent) {
    ToMoverSpace(mSpace, mover, ctx, force);
  }
  velocity = force + velocity;
  return true;
}

CWindMoverModifierElement*
CWindMoverModifierElement::LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                          NEvaluator::EVarContext context, ushort component) {
  CElementTypeVector wind = CParticleDataFactory::GetVectorElement(ctx, in);
  const uchar space = in.ReadUint8();
  CElementTypeReal strength = CParticleDataFactory::GetRealElement(ctx, in);
  Store(wind, ctx, context, component);
  Store(strength, ctx, context, component);
  return new ("NA", nullptr) CWindMoverModifierElement(wind, strength, space);
}

bool CWindMoverModifierElement::Apply(const CMoverElement* mover, const CVarContext& ctx,
                                      CVector3f& position, CVector3f& velocity) const {
  CVector3f wind;
  float strength;
  mInput1->GetValue(ctx, ctx.mTimes[0].mTime, wind);
  mInput2->GetValue(ctx, ctx.mTimes[0].mTime, strength);
  if (mSpace != kS_Parent) {
    ToMoverSpace(mSpace, mover, ctx, wind);
  }
  velocity += (wind - velocity) * strength;
  return true;
}

CCircleMoverModifierElement::CCircleMoverModifierElement(CElementTypeVector& center,
                                                         const CVector3f& axis,
                                                         CElementTypeReal& angle,
                                                         CElementTypeReal& speed,
                                                         CElementTypeReal& radius)
: CMoverModifierElement_Sub4(NEvaluator::kET_CircleMoverModifierElement, center, angle, speed,
                             radius) {
  const CVector3f normal = axis.AsNormalized();
  const CVector3f& other = normal.GetX() > 0.8f ? CVector3f::skUpVector : CVector3f::skLeftVector;
  mCosAxis = CVector3f::Cross(normal, other);
  mSinAxis = CVector3f::Cross(normal, mCosAxis);
}

CCircleMoverModifierElement*
CCircleMoverModifierElement::LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                            NEvaluator::EVarContext context, ushort component) {
  CElementTypeVector center = CParticleDataFactory::GetVectorElement(ctx, in);
  const CVector3f axis = CParticleDataFactory::GetVectorElementAsConst(
      rstl::string_l("CCircleMoverModifierElement_Axis"), ctx, in, CVector3f::skOneVector);
  CElementTypeReal angle = CParticleDataFactory::GetRealElement(ctx, in);
  CElementTypeReal speed = CParticleDataFactory::GetRealElement(ctx, in);
  CElementTypeReal radius = CParticleDataFactory::GetRealElement(ctx, in);
  Store(center, ctx, context, component);
  Store(angle, ctx, context, component);
  Store(speed, ctx, context, component);
  Store(radius, ctx, context, component);
  return new ("NA", nullptr) CCircleMoverModifierElement(center, axis, angle, speed, radius);
}

bool CCircleMoverModifierElement::Apply(const CMoverElement* mover, const CVarContext& ctx,
                                        CVector3f& position, CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  float angle = 0.f;
  float speed = 0.f;
  float radius = 0.f;
  mInput1->GetValue(ctx, ctx.mTimes[0].mTime, center);
  mInput2->GetValue(ctx, ctx.mTimes[0].mTime, angle);
  mInput3->GetValue(ctx, ctx.mTimes[0].mTime, speed);
  mInput4->GetValue(ctx, ctx.mTimes[0].mTime, radius);
  const float radians = WrapAngleF((speed * float(ctx.mTimes[0].mTime) + angle) * 0.017453292f);
  const float cosine = RoughCosF(radians);
  const float sine = RoughSinF(radians);
  position = center + mCosAxis * radius * cosine + mSinAxis * radius * sine;
  return true;
}

CCollisionMoverModifierElement::CCollisionMoverModifierElement(CElementTypeReal& radius,
                                                               CElementTypeReal& bounce)
: CMoverModifierElement_Sub2(NEvaluator::kET_CollisionMoverModifierElement, radius, bounce) {}

CCollisionMoverModifierElement*
CCollisionMoverModifierElement::LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                               NEvaluator::EVarContext context, ushort component) {
  CElementTypeReal radius = CParticleDataFactory::GetRealElement(ctx, in);
  CElementTypeReal bounce = CParticleDataFactory::GetRealElement(ctx, in);
  Store(radius, ctx, context, component);
  Store(bounce, ctx, context, component);
  return new ("NA", nullptr) CCollisionMoverModifierElement(radius, bounce);
}

bool CCollisionMoverModifierElement::Apply(const CMoverElement* mover, const CVarContext& ctx,
                                           CVector3f& position, CVector3f& velocity) const {
  float radius;
  float bounce;
  mInput1->GetValue(ctx, ctx.mTimes[0].mTime, radius);
  mInput2->GetValue(ctx, ctx.mTimes[0].mTime, bounce);
  const CActorInfoProxy* const actor = ctx.GetActorInfoProxy();
  const IParticlePhysicsWorld* const world = NParticlePhysicsWorld::GetParticlePhysicsWorld(
      actor != nullptr ? uint(actor->GetStateManagerId(ctx)) : 1);
  if (world == nullptr) {
    return true;
  }
  float left = 1.f;
  CSphere sphere(position, radius);
  CVector3f normal;
  CVector3f point;
  float leftThen;
  while (world->GetSweptCollision(sphere, velocity * left, normal, point, leftThen)) {
    const CVector3f back = normal * CVector3f::Dot(normal, -velocity);
    velocity = (back + (velocity + back)) * bounce;
    position = point;
    sphere = CSphere(point, radius);
    left = leftThen;
  }
  position = velocity * left + position;
  return true;
}

CSwirlMoverModifierElement::CSwirlMoverModifierElement(CElementTypeVector& center,
                                                       CElementTypeVector& axis,
                                                       CElementTypeReal& strength,
                                                       CElementTypeReal& speed)
: CMoverModifierElement_Sub4(NEvaluator::kET_SwirlMoverModifierElement, center, axis, strength,
                             speed) {}

CSwirlMoverModifierElement*
CSwirlMoverModifierElement::LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                           NEvaluator::EVarContext context, ushort component) {
  CElementTypeVector center = CParticleDataFactory::GetVectorElement(ctx, in);
  CElementTypeVector axis = CParticleDataFactory::GetVectorElement(ctx, in);
  CElementTypeReal strength = CParticleDataFactory::GetRealElement(ctx, in);
  CElementTypeReal speed = CParticleDataFactory::GetRealElement(ctx, in);
  Store(center, ctx, context, component);
  Store(axis, ctx, context, component);
  Store(strength, ctx, context, component);
  Store(speed, ctx, context, component);
  return new ("NA", nullptr) CSwirlMoverModifierElement(center, axis, strength, speed);
}

bool CSwirlMoverModifierElement::Apply(const CMoverElement* mover, const CVarContext& ctx,
                                       CVector3f& position, CVector3f& velocity) const {
  CVector3f center = CVector3f::skZeroVector;
  CVector3f axis = CVector3f::skZeroVector;
  float strength = 0.f;
  float speed = 0.f;
  mInput1->GetValue(ctx, ctx.mTimes[0].mTime, center);
  mInput2->GetValue(ctx, ctx.mTimes[0].mTime, axis);
  mInput3->GetValue(ctx, ctx.mTimes[0].mTime, strength);
  mInput4->GetValue(ctx, ctx.mTimes[0].mTime, speed);
  const CVector3f toCenter = center - position;
  const CVector3f arm = toCenter - axis * CVector3f::Dot(toCenter, axis);
  const CVector3f swirl =
      axis * CVector3f::Dot(axis, velocity) + CVector3f::Cross(axis, arm) * speed;
  velocity = velocity * (1.f - strength) + swirl * strength;
  return true;
}
