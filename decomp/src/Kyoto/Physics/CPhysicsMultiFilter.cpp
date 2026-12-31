#include "Kyoto/Physics/CPhysicsMultiFilter.hpp"

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static const CFourCC kType('M', 'U', 'L', 'T');

CPhysicsMultiFilter::CPhysicsMultiFilter(const filter_vector& filters)
: mFilters(filters) {}

bool CPhysicsMultiFilter::Filter(const CPhysicsWorld& world, int x, const CPhysicsMotionState& state,
                                 const TPhysicsObjectId& id, const CCollisionInfoList& in,
                                 CCollisionInfoList& out) const {
  const int count = mFilters.size();
  if (count == 1) {
    return mFilters[0]->Filter(world, x, state, id, in, out);
  }
  if (count == 0) {
    return true;
  }
  const CCollisionInfoList* from = &in;
  CCollisionInfoList* to = &mLists[0];
  int list = 0;
  for (filter_vector::const_iterator filter = mFilters.begin(); filter != mFilters.end(); ++filter) {
    to->Clear();
    if (!(*filter)->Filter(world, x, state, id, *from, *to)) {
      out.Clear();
      return false;
    }
    list ^= 1;
    from = to;
    to = filter - mFilters.begin() == count - 2 ? &out : &mLists[list];
  }
  return true;
}

void CPhysicsMultiFilter::PutTo(COutputStream& out) const {
  kType.PutTo(out);
  out.WriteUint32(uint(mFilters.size()));
  for (filter_vector::const_iterator filter = mFilters.begin(); filter != mFilters.end(); ++filter) {
    (*filter)->PutTo(out);
  }
}
