#include "Kyoto/CTimelineData.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

#include <float.h>

CTimelineEvent::CTimelineEvent(float time, float x4, int x8, int xc) : mTime(time), x4_(x4), x8_(x8), xc_(xc) {}

CTimelineEvent::CTimelineEvent(CInputStream& in)
: mTime(in.ReadReal32()), x4_(in.ReadReal32()), x8_(in.ReadInt32()), xc_(in.ReadInt32()) {}

void CTimelineEvent::PutTo(COutputStream& out) const {
  out.WriteReal32(mTime);
  out.WriteReal32(x4_);
  out.WriteInt32(x8_);
  out.WriteInt32(xc_);
}

CTimelineItem::CTimelineItem(ushort id, const rstl::vector< CTimelineEvent >& events) : mId(id), mEvents(events) {}

CTimelineItem::CTimelineItem(CInputStream& in) : mId(in.ReadUint16()), mEvents(in) {}

void CTimelineItem::PutTo(COutputStream& out) const {
  out.WriteUint16(mId);
  mEvents.PutTo(out);
}

CTimelineData::CTimelineData() {}

CTimelineData::CTimelineData(const rstl::vector< CTimelineItem >& items) : mItems(items) {}

CTimelineData::CTimelineData(CInputStream& in) : mItems(in) {}

void CTimelineData::operator=(const CTimelineData& other) {
  if (&other != this) {
    this->~CTimelineData();
    ::new (this) CTimelineData(other);
  }
}

void CTimelineData::AssignFromStream(CInputStream& in) {
  this->~CTimelineData();
  ::new (this) CTimelineData(in);
}

void CTimelineData::PutTo(COutputStream& out) const { mItems.PutTo(out); }

rstl::pair< float, float > CTimelineData::GetTimeRange() const {
  float first = FLT_MAX;
  float last = FLT_MIN; // the smallest number above 0, as in the game: surely -FLT_MAX was meant
  for (const CTimelineItem& item : mItems) {
    for (const CTimelineEvent& event : item.GetEvents()) {
      const float time = event.GetTime();
      first = first < time ? first : time;
      last = time < last ? last : time;
    }
  }
  return rstl::pair< float, float >(first, last);
}
