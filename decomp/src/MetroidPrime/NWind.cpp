#include "MetroidPrime/NWind.hpp"

namespace NWind {

SWindImpulseTrackingData::SWindImpulseTrackingData()
: mPosition(CVector3f::skZeroVector), xc_(0.f), x10_(0.f), mTime(0.f) {}

SWindImpulseTrackingData::SWindImpulseTrackingData(const SLdrWindImpulseData& data, CVector3f position)
: mPosition(position), xc_(data.x30_), x10_(data.x3c_), mTime(0.f), mData(SLdrWindImpulseData::MakeCopy(data)) {}

} // namespace NWind
