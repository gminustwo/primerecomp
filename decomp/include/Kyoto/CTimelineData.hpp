#pragma once

#include "rstl/pair.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// Something that happens on an editor's timeline. What the values besides the time are for isn't known.
class CTimelineEvent {
public:
  CTimelineEvent(float time, float x4, int x8, int xc);
  CTimelineEvent(CInputStream& in);
  void PutTo(COutputStream& out) const;

  inline float GetTime() const { return mTime; }
  inline int GetOrder() const { return x8_; } // guess: of those at the same time

private:
  float mTime;
  float x4_;
  int x8_;
  int xc_;
};
CHECK_SIZEOF(CTimelineEvent, 0x10);

// One row of a timeline.
class CTimelineItem {
public:
  CTimelineItem(ushort id, const rstl::vector< CTimelineEvent >& events);
  CTimelineItem(CInputStream& in);
  void PutTo(COutputStream& out) const;

  inline ushort GetId() const { return mId; }
  inline const rstl::vector< CTimelineEvent >& GetEvents() const { return mEvents; }

private:
  ushort mId;
  rstl::vector< CTimelineEvent > mEvents;
};
CHECK_SIZEOF(CTimelineItem, 0x18);

class CTimelineData {
public:
  CTimelineData();
  CTimelineData(const rstl::vector< CTimelineItem >& items);
  CTimelineData(CInputStream& in);
  CTimelineData(const CTimelineData& other) = default;
  void operator=(const CTimelineData& other);

  void AssignFromStream(CInputStream& in);
  void PutTo(COutputStream& out) const;
  // The first and the last event's time. Without events, the first is after the last.
  rstl::pair< float, float > GetTimeRange() const;

  inline const rstl::vector< CTimelineItem >& GetItems() const { return mItems; }

private:
  rstl::vector< CTimelineItem > mItems;
};
CHECK_SIZEOF(CTimelineData, 0x10);
