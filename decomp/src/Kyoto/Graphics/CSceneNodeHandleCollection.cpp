#include "Kyoto/Graphics/CSceneNodeHandleCollection.hpp"

#include "Kyoto/Graphics/CSceneNodeHandle.hpp"
#include "rstl/algorithm.hpp"

CSceneNodeHandleCollection::CSceneNodeHandleCollection() : mRevision(0) {}

CSceneNodeHandleCollection::~CSceneNodeHandleCollection() {}

bool CSceneNodeHandleCollection::HasNodeHandle(const rstl::rc_ptr< ISceneNodeHandle >& node) const {
  return rstl::find(mHandles.begin(), mHandles.end(), node) != mHandles.end();
}

void CSceneNodeHandleCollection::AddNodeHandle(const rstl::rc_ptr< ISceneNodeHandle >& node) {
  if (HasNodeHandle(node)) {
    return;
  }
  const uint count = uint(mHandles.size());
  const uint capacity = uint(mHandles.capacity());
  if (capacity < count + 1) {
    const ulong more = ulong(long(int(count)) / 4) > 4 ? ulong(long(int(count)) / 4) : 4;
    mHandles.reserve(ulong(long(int(capacity))) + more);
  }
  mHandles.push_back(node);
  ++mRevision;
}

void CSceneNodeHandleCollection::RemoveNodeHandle(const rstl::rc_ptr< ISceneNodeHandle >& node) {
  THandles::iterator it = rstl::find(mHandles.begin(), mHandles.end(), node);
  if (it != mHandles.end()) {
    mHandles.erase(it);
    ++mRevision;
  }
}

void CSceneNodeHandleCollection::UpdateFrom(const CSceneNodeHandleCollection& other) {
  if (mRevision == other.mRevision) {
    return;
  }
  mRevision = other.mRevision;
  mHandles.clear();
  mHandles.reserve(ulong(other.mHandles.size()));
  mHandles.insert_into(mHandles.end(), ulong(other.mHandles.size()), other.mHandles.begin());
}

void CSceneNodeHandleCollection::Clear() {
  ++mRevision;
  mHandles.clear();
}
