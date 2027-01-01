#include "Kyoto/Physics/CPhysicsPassAllFilter.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"

static const CFourCC kType('P', 'A', 'L', 'L');

bool CPhysicsPassAllFilter::Filter(const CPhysicsWorld&, int, const CPhysicsMotionState&, const TPhysicsObjectId&,
                                   const CCollisionInfoList& in, CCollisionInfoList& out) const {
  out.SetPhysicsObjectId(in.GetPhysicsObjectId());
  for (CCollisionInfoList::infos::const_iterator info = in.GetInfos().begin(); info != in.GetInfos().end(); ++info) {
    NPhysicsUtils::copy_collision_info(in, *info, out);
  }
  return !out.GetInfos().empty();
}

void CPhysicsPassAllFilter::PutTo(COutputStream& out) const { kType.PutTo(out); }
