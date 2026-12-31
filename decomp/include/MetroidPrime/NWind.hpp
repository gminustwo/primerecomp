#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWindImpulseData.hpp"

namespace NWind {
enum EWindImpulseChannel : int;

// A gust and how far it is. The names of the fields are guesses.
struct SWindImpulseTrackingData {
  SWindImpulseTrackingData();
  SWindImpulseTrackingData(const SLdrWindImpulseData& data, CVector3f position);

  CVector3f mPosition;
  float xc_;
  float x10_;
  float mTime;
  SLdrWindImpulseData mData;
};
CHECK_SIZEOF(SWindImpulseTrackingData, 0x60);
} // namespace NWind
