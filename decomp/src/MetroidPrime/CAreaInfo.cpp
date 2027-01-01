#include "MetroidPrime/CUniverseInfo.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "MetroidPrime/CAreaPakManager.hpp"
#include "MetroidPrime/SAreaInfoContext.hpp"
#include "MetroidPrime/SMetaData.hpp"

CAreaInfo::CAreaInfo()
: mId(gkInvalidAssetId)
, x28_(0)
, mType(kT_Invalid)
, x30_(gkInvalidAssetId)
, mLightProbeBounds(CAABox::skInvertedBox)
, mWorldId(gkInvalidAssetId) {}

CAreaInfo::CAreaInfo(CInputStream& in)
: mId(in)
, mName(in)
, x28_(in.ReadUint32())
, mType(EType(in.ReadInt32()))
, x30_(in)
, mLightProbeBounds(CAABox::skInvertedBox)
, mWorldId(gkInvalidAssetId) {
  mWorldId = CObjectId(CGuid(in));
  const int children = in.ReadInt32();
  for (int i = 0; i < children; ++i) {
    AddChild(CGuid(in));
  }
  SyncWithMetaData();
}

bool CAreaInfo::AddChild(const CGuid& child) {
  mChildren.reserve_by_double_for_push_back_if_overflowed();
  mChildren.push_back(child);
  return true;
}

void CAreaInfo::SyncWithMetaData() {
  NGameArea::SMetaData data;
  if (gpAreaPakManager->GetMetaDataByAreaId(mId, data)) {
    SyncWithMetaData(data);
  }
}

void CAreaInfo::SetFromContext(const SAreaInfoContext& context, NGameArea::SMetaData&& data) {
  mId = context.mArea;
  mWorldId = context.mParent;
  mType = EType(context.mRoomType);
  SyncWithMetaData(data);
}

void CAreaInfo::SyncWithMetaData(NGameArea::SMetaData& data) {
  mLightProbeBounds = data.mBounds;
  mMetaData = rstl::move(data.mData);
}
