#pragma once

#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/new.hpp"
#include "types.h"

class CCollisionContact;
class CCollisionImpact;
class CCollisionInfoList;
class CInputStream;
class CPhysicsMotionState;
class CTransform4f;
class CVector3f;

// An rstl::optional_object, but on four byte boundaries: so the second one lies in the class.
template < typename F >
class TOptionalFunctor {
public:
  inline TOptionalFunctor() : mValid(false) {}
  inline ~TOptionalFunctor() {} // its owners have a destructor of their own
  inline bool valid() const { return mValid; }
  inline const F& operator*() const { return *reinterpret_cast< const F* >(mData); }
  inline void clear() { mValid = false; }
  inline TOptionalFunctor& operator=(const F& other) {
    F& functor = *reinterpret_cast< F* >(mData);
    if (mValid) {
      functor = other;
    } else {
      ::new (static_cast< void* >(mData)) F(other);
      mValid = true;
    }
    return *this;
  }

private:
  uint mData[8];
  bool mValid;
};

// Flies and falls, in small steps.
class CPhysicsSteppedMoverCollider : public IPhysicsMoverCollider {
public:
  enum EGroundReaction { kGR_Unknown0, kGR_Unknown1 };
  // Whether the object is on the ground.
  typedef TFunctorR< bool, const CPhysicsWorld&, const TPhysicsObjectId&, const CPhysicsMotionState&,
                     const CPhysicsMotionState&, const CCollisionInfoList& >
      ground_check;
  // Gives an impact a velocity and more of its own.
  typedef TFunctorR< void, const CPhysicsWorld&, const TPhysicsObjectId&, const CPhysicsState&,
                     const CCollisionInfoList&, const CCollisionImpact&, CVector3f&, CVector3f& >
      impact_response;

  CPhysicsSteppedMoverCollider(EGroundReaction reaction, float maxUpVelocity);
  CPhysicsSteppedMoverCollider(CInputStream& in);
  void MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const override;
  CAABox PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                             float dt) const override;
  void PutTo(COutputStream& out) const override;

  void SetGroundCheckCallback(const ground_check& callback);
  void ClearGroundCheckCallback();
  void SetGroundReaction(EGroundReaction reaction);
  void SetImpactResponseCallback(const impact_response& callback);
  void ClearImpactResponseCallback();
  void SetMaximumPositiveVerticalVelocity(float velocity);

private:
  // Gives the time it took.
  float DoMovementStep(const CPhysicsWorld& world, CPhysicsSimulationObject& object, float dt,
                       bool stuck, bool first, CCollisionInfoList& list, TPhysicsObjectId& ground) const;
  bool IsAboveFloor(const CPhysicsWorld& world, const CPhysicsSimulationObject& object,
                    const CVector3f& position, const CTransform4f& xf) const;
  bool IsGoodCollision(const CPhysicsSimulationObject& object, const CCollisionContact& contact,
                       int impact, const CCollisionInfoList& list, const CVector3f& position) const;
  bool IsGoodCollision(const CPhysicsSimulationObject& object, const CCollisionContact& contact,
                       const CCollisionInfoList& list) const;

  EGroundReaction mGroundReaction;
  float mMaxUpVelocity;
  TOptionalFunctor< ground_check > mGroundCheck;
  TOptionalFunctor< impact_response > mImpactResponse;
};
CHECK_SIZEOF(CPhysicsSteppedMoverCollider, 0x58);
