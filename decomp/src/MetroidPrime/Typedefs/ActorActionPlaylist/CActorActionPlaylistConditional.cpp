#include "MetroidPrime/Typedefs/ActorActionPlaylist/CActorActionPlaylistConditional.hpp"

#include "MetroidPrime/ScriptLoader/SLdrActorActionConditionalData.hpp"

CActorActionPlaylistConditional::CActorActionPlaylistConditional(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IActorActionPlaylist(properties), mIndex(-1) {}

CActorActionPlaylistConditional::~CActorActionPlaylistConditional() {}

TYPEDEF_CLASS_SOURCE(ActorActionPlaylistConditional, 0xf5b5ea5b)
TYPEDEF_CLASS_BUILDS(ActorActionPlaylistConditional, ActorActionPlaylist)

void CActorActionPlaylistConditional::Reset(CStateManager& mgr) { mIndex = -1; }

int CActorActionPlaylistConditional::SelectNextActionIndex(CStateManager& mgr) { return -1; }

int CActorActionPlaylistConditional::SelectNextActionIndex(CStateManager& mgr, EConditionFlags flags) {
  const int count = GetData().mEntries.size();
  const int first = mIndex + 1 >= count ? 0 : mIndex + 1;
  if (count == 0 || first >= count) {
    mIndex = -1;
    return -1;
  }
  const SLdrActorActionConditionalData* const items = GetData().mEntries.data();
  if ((flags & kCF_Search) != 0) {
    bool wrapped = false;
    int i = first;
    while (i < count) {
      if (items[i].mCondition == kC_Unknown0) {
        return UpdatePlayListIndex(i);
      }
      if (items[i].mCondition == kC_Unknown4) {
        return UpdatePlayListIndex(items[i].mActionIndex);
      }
      if (i >= count - 1) {
        if (wrapped) {
          break;
        }
        wrapped = true;
        i = 0;
      } else {
        ++i;
      }
    }
  } else if ((flags & kCF_NextOnly) != 0) {
    const uint condition = items[first].mCondition;
    if (condition == kC_Unknown1 || condition == kC_Unknown2 || condition == kC_Unknown4) {
      return UpdatePlayListIndex(items[first].mActionIndex);
    }
    return UpdatePlayListIndex(first);
  } else {
    for (int i = first; i < count; ++i) {
      const uint condition = items[i].mCondition;
      if (condition != kC_Unknown2) {
        return UpdatePlayListIndex(condition == kC_Unknown1 || condition == kC_Unknown4 ? items[i].mActionIndex : i);
      }
    }
  }
  mIndex = -1;
  return -1;
}

bool CActorActionPlaylistConditional::SetPlayListIndex(int index) {
  if (index < -1 || index >= GetData().mEntries.size()) {
    return false;
  }
  mIndex = index;
  return true;
}

int CActorActionPlaylistConditional::GetPlayListIndex() const { return mIndex; }

int CActorActionPlaylistConditional::GetActionIndex(uint index) const { return GetData().mEntries[index].mActionIndex; }

int CActorActionPlaylistConditional::GetSize() const { return GetData().mEntries.size(); }

int CActorActionPlaylistConditional::UpdatePlayListIndex(int index) {
  if (index < 0 || index >= GetData().mEntries.size()) {
    return -1;
  }
  mIndex = index;
  return GetActionIndex(index);
}
