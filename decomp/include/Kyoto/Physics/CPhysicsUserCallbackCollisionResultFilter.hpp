#pragma once

#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"
#include "rstl/TSignal.hpp"

// Leaves the decision to a function.
class CPhysicsUserCallbackCollisionResultFilter : public IPhysicsCollisionResultFilter {
public:
  typedef TFunctorR< void, const TPhysicsObjectId&, const CCollisionInfoList&, CCollisionInfoList&,
                     const CPhysicsMotionState&, void* const >
      callback;

  CPhysicsUserCallbackCollisionResultFilter(const callback& function, void* user);
  ~CPhysicsUserCallbackCollisionResultFilter() override;
  bool Filter(const CPhysicsWorld& world, int x, const CPhysicsMotionState& state, const TPhysicsObjectId& id,
              const CCollisionInfoList& in, CCollisionInfoList& out) const override;
  void PutTo(COutputStream& out) const override;

private:
  callback mCallback;
  void* mUser;
};
CHECK_SIZEOF(CPhysicsUserCallbackCollisionResultFilter, 0x30);
