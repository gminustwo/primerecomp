#include "Kyoto/Physics/CPhysicsUserCallbackCollisionResultFilter.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Kyoto/CFourCC.hpp"

static const CFourCC kType('U', 'C', 'C', 'L');

CPhysicsUserCallbackCollisionResultFilter::CPhysicsUserCallbackCollisionResultFilter(const callback& function,
                                                                                     void* user)
: mCallback(function), mUser(user) {}

CPhysicsUserCallbackCollisionResultFilter::~CPhysicsUserCallbackCollisionResultFilter() {}

bool CPhysicsUserCallbackCollisionResultFilter::Filter(const CPhysicsWorld&, int, const CPhysicsMotionState& state,
                                                       const TPhysicsObjectId& id, const CCollisionInfoList& in,
                                                       CCollisionInfoList& out) const {
  out.SetPhysicsObjectId(in.GetPhysicsObjectId());
  if (mCallback) {
    mCallback(id, in, out, state, mUser);
  }
  return !out.GetInfos().empty();
}

void CPhysicsUserCallbackCollisionResultFilter::PutTo(COutputStream& out) const { kType.PutTo(out); }
