#include "Kyoto/Animation/CActionData.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CActionStream.hpp"
#include "Kyoto/Animation/CEventId.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/CFnvHash.hpp"
#include "Kyoto/Streams/CDataStream.hpp"
#include "rstl/new.hpp"

extern "C" ulong strlen(const char* text);

CActionInfo::CActionInfo(CDataStream& in) : mFirstEffect(in.ReadInt16()), mEffectCount(in.ReadInt16()) {}

bool CActionInfo::GatherEffectIds(const CActionData* data, rstl::vector< int >& ids) const {
  if (mEffectCount == 0) {
    return false;
  }
  const int* const effects = data->GetEffectIds() + mFirstEffect;
  for (int i = 0; i < mEffectCount; ++i) {
    ids.push_back(effects[i]);
  }
  return true;
}

template < typename T >
static inline T* alloc_array(int count, const char* type) {
  return static_cast< T* >(
      CMemory::Alloc(count * sizeof(T), IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", type));
}

CActionData::CActionData(int actionCount, int effectIdCount, int eventCount, int extCount, int extTextSize)
: mActions(nullptr)
, mActionCount(actionCount)
, mEventCount(eventCount)
, mHasParticles(false)
, mHasSounds(false)
, mHasUserEvents(false)
, mHasScriptEvents(false)
, mUnused(0)
, mEffectIdCount(effectIdCount)
, mInfos(nullptr)
, mEffectIds(nullptr)
, mEventIds(nullptr)
, mExtCount(extCount)
, mExtTextSize(extTextSize)
, mExtHashes(nullptr)
, mExtActions(nullptr)
, mExtNames(nullptr) {
  if (actionCount != 0) {
    mActions = alloc_array< CActionStream* >(actionCount, "CActionStream *");
    CBasics::FastZeroMemory(mActions, actionCount * sizeof(CActionStream*));
    mInfos = alloc_array< CActionInfo >(actionCount, "CActionInfo");
    CBasics::FastZeroMemory(mInfos, actionCount * sizeof(CActionInfo));
  }
  if (effectIdCount != 0) {
    mEffectIds = alloc_array< int >(effectIdCount, "int32");
  }
  if (mEventCount != 0) {
    mEventIds = alloc_array< CEventId >(eventCount * 2, "CEventId");
  }
  if (extCount != 0) {
    // The sizes of the three parts: 4, 4 and 8 bytes for each, and the names.
    mExtHashes = static_cast< uint* >(CMemory::Alloc(long(mExtCount) * 16 + mExtTextSize, IAllocator::kHI_None,
                                                     IAllocator::kSC_Default, 8, "NA", "uint8"));
    mExtActions = reinterpret_cast< ushort(*)[2] >(mExtHashes + mExtCount);
    mExtNames = reinterpret_cast< const char** >(mExtActions + mExtCount);
  }
}

CActionData::~CActionData() {
  if (CActionStream** const actions = mActions) {
    mActions = nullptr;
    for (int i = 0; i < mActionCount; ++i) {
      if (CActionStream* const action = actions[i]) {
        actions[i] = nullptr;
        operator delete(action);
      }
    }
    operator delete(actions);
  }
  if (CActionInfo* const infos = mInfos) {
    mInfos = nullptr;
    operator delete(infos);
  }
  if (int* const ids = mEffectIds) {
    mEffectIds = nullptr;
    operator delete(ids);
  }
  if (CEventId* const ids = mEventIds) {
    mEventIds = nullptr;
    operator delete(ids);
  }
  if (uint* const ext = mExtHashes) {
    mExtHashes = nullptr;
    mExtActions = nullptr;
    mExtNames = nullptr;
    operator delete(ext);
  }
}

CActionData* CActionData::New(int actionCount, int effectIdCount, int eventCount, int extCount, int extTextSize) {
  return NEW CActionData(actionCount, effectIdCount, eventCount, extCount, extTextSize);
}

CActionData* CActionData::Load(CDataStream& in) {
  const int actionCount = in.ReadInt32();
  const int eventCount = in.ReadInt16();
  const int effectIdCount = in.ReadInt32();
  const int extCount = in.ReadInt32();
  const int extTextSize = in.ReadInt32();
  CActionData* const data = NEW CActionData(actionCount, effectIdCount, eventCount, extCount, extTextSize);
  data->mHasParticles = in.ReadBool();
  data->mHasSounds = in.ReadBool();
  data->mHasUserEvents = in.ReadBool();
  data->mHasScriptEvents = in.ReadBool();
  for (int i = 0; i < actionCount; ++i) {
    data->mActions[i] = CActionStream::Load(in);
  }
  for (int i = 0; i < actionCount; ++i) {
    new (&data->mInfos[i]) CActionInfo(in);
  }
  for (int i = 0; i < effectIdCount; ++i) {
    data->mEffectIds[i] = in.ReadInt32();
  }
  if (eventCount > 0) {
    in.Read(data->mEventIds, eventCount * int(sizeof(CEventId) * 2));
  }
  if (extCount != 0) {
    in.Read(data->mExtActions, extCount * int(sizeof(ushort) * 2));
    char* text = reinterpret_cast< char* >(data->mExtNames + extCount);
    in.Read(text, extTextSize);
    for (int i = 0; i < extCount; ++i) {
      const ulong length = strlen(text);
      data->mExtNames[i] = text;
      data->mExtHashes[i] = CFnvHash::GetStringHash32(text, 0x811c9dc5);
      text += length + 1;
    }
  }
  return data;
}

const CActionStream* CActionData::GetExtActionByIdx(int idx, int which) const {
  return mActions[mExtActions[0][((which & 1) | (idx << 1)) ^ 1]];
}

int CActionData::GetExtIdxByHash(uint hash) const {
  for (int i = 0; i < mExtCount; ++i) {
    if (mExtHashes[i] == hash) {
      return i;
    }
  }
  return -1;
}
