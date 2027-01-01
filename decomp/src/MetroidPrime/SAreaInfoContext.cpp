#include "MetroidPrime/SAreaInfoContext.hpp"

SAreaInfoContext::SAreaInfoContext(const CObjectId& area, const CObjectId& parent, NGameArea::ERoomType type)
: mArea(area), mParent(parent), mRoomType(type) {}
