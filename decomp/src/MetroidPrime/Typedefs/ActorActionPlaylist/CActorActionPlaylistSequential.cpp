#include "MetroidPrime/Typedefs/ActorActionPlaylist/CActorActionPlaylistSequential.hpp"

CActorActionPlaylistSequential::CActorActionPlaylistSequential(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IActorActionPlaylist(properties), mIndex(-1) {}

CActorActionPlaylistSequential::~CActorActionPlaylistSequential() {}

TYPEDEF_CLASS_SOURCE(ActorActionPlaylistSequential, 0xf6715dba)
TYPEDEF_CLASS_BUILDS(ActorActionPlaylistSequential, ActorActionPlaylist)

void CActorActionPlaylistSequential::Reset(CStateManager& mgr) { mIndex = -1; }

int CActorActionPlaylistSequential::SelectNextActionIndex(CStateManager& mgr) {
  if (GetData().mActionIndices.empty()) {
    return -1;
  }
  ++mIndex;
  if (mIndex >= GetData().mActionIndices.size()) {
    mIndex = 0;
  }
  return GetData().mActionIndices[mIndex];
}

int CActorActionPlaylistSequential::SelectNextActionIndex(CStateManager& mgr, EConditionFlags flags) {
  return SelectNextActionIndex(mgr);
}

bool CActorActionPlaylistSequential::SetPlayListIndex(int index) {
  if (index < -1 || index >= GetData().mActionIndices.size()) {
    return false;
  }
  mIndex = index;
  return true;
}

int CActorActionPlaylistSequential::GetPlayListIndex() const { return mIndex; }

int CActorActionPlaylistSequential::GetActionIndex(uint index) const { return GetData().mActionIndices[index]; }

int CActorActionPlaylistSequential::GetSize() const { return GetData().mActionIndices.size(); }
