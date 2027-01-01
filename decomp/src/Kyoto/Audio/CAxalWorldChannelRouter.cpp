#include "Kyoto/Audio/CAxalWorldChannelRouter.hpp"

#include "Kyoto/Audio/ISampleDataProvider.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

typedef NAxal::SChannelInfo SInfo;

static const float kFull = 1.f;
static const CVector3f kFrontLeft(0.70710677f, 0.f, 0.70710677f);
static const CVector3f kFrontRight(-0.70710677f, 0.f, 0.70710677f);
static const CVector3f kRearLeft(0.70710677f, 0.f, -0.70710677f);
static const CVector3f kRearRight(-0.70710677f, 0.f, -0.70710677f);
static const NAxal::SChannelInfo kMono = {SInfo::kC_Center, 1};
static const CVector2f kHeadRange(0.f, 1.f);

int CAxalWorldChannelRouter::RouteSpatial(const NAxal::SChannelInfo& info, const CTransform4f& listener,
                                          const CTransform4f& source, const CVector2f& range, float center,
                                          TChannelRoutings& routings) const {
  routings.clear();
  routings.reserve(6);
  if (info.mCount > 1) {
    return RouteOrientedAmbient(info, listener, routings);
  }
  if (info.mMask == SInfo::kC_LowFrequency) {
    routings.emplace_back(0, NAxal::kWM_LowFrequency, kFull);
    return 1;
  }

  const CVector3f forward = listener.GetColumn(2);
  CVector2f direction(source.Get(0, 3) - listener.Get(0, 3), source.Get(2, 3) - listener.Get(2, 3));
  const float distance = direction.NormalizeOrZeroWithMagnitude();
  if (center > 0.f) {
    const float facing = forward.GetX() * direction.GetX() + forward.GetZ() * direction.GetY();
    center = CMath::FastFSel(facing, facing, 0.f) * center;
  }

  // From 0 (only from there) to a half (from everywhere).
  float spread = 0.f;
  if (!(distance >= range.GetY())) {
    spread = 0.5f;
    if (!(distance <= range.GetX()) && !(__builtin_fabsf(range.GetY() - range.GetX()) < 0.00001f)) {
      spread = (range.GetY() - distance) * FastReciprocalF(range.GetY() - range.GetX()) * 0.5f;
    }
  }

  float right;
  float left;
  float back;
  float front;
  if (distance == 0.f) {
    right = 0.5f;
    left = 0.5f;
    back = 0.5f;
    front = 0.5f;
  } else {
    float opposite;
    float toward;
    NAxal::ComputeEqualPowerCrossfadeGains(spread, toward, opposite);
    front = CMath::FastMax(toward * direction.GetY(), opposite * -direction.GetY());
    back = CMath::FastMax(direction.GetY() * opposite, toward * -direction.GetY());
    left = CMath::FastMax(toward * direction.GetX(), opposite * -direction.GetX());
    right = CMath::FastMax(opposite * direction.GetX(), toward * -direction.GetX());
  }

  if (center > 0.f) {
    center = CMath::FastMin(1.f, center) * 0.8f;
    const float scale = CMath::InvSqrtF(center * center + 1.f);
    front *= scale;
    back *= scale;
    right *= scale;
    center *= scale;
    left *= scale;
  }

  const int channel = 0;
  routings.emplace_back(channel, NAxal::kWM_Front, front);
  routings.emplace_back(channel, NAxal::kWM_Back, back);
  routings.emplace_back(channel, NAxal::kWM_Right, right);
  routings.emplace_back(channel, NAxal::kWM_Left, left);
  routings.emplace_back(channel, NAxal::kWM_Center, center);
  return 1;
}

int CAxalWorldChannelRouter::RouteOrientedAmbient(const NAxal::SChannelInfo& info, const CTransform4f& xf,
                                                  TChannelRoutings& routings) const {
  const uint mask = info.mMask;
  routings.clear();
  routings.reserve(ulong(info.mCount) * 4);

  int source = 0;
  if (mask & SInfo::kC_FrontLeft) {
    AddDirectionalRouting(source++, xf.Rotate(kFrontLeft), routings);
  }
  if (mask & SInfo::kC_FrontRight) {
    AddDirectionalRouting(source++, xf.Rotate(kFrontRight), routings);
  }
  if (mask & SInfo::kC_Center) {
    AddDirectionalRouting(source++, xf.GetColumn(2), routings);
  }
  if (mask & SInfo::kC_LowFrequency) {
    const int capacity = routings.capacity();
    if (uint(routings.size() + 1) > uint(capacity)) {
      routings.reserve(ulong(long(capacity) + 1));
    }
    routings.emplace_back(source++, NAxal::kWM_LowFrequency, kFull);
  }
  if (mask & SInfo::kC_RearLeft) {
    AddDirectionalRouting(source++, xf.Rotate(kRearLeft), routings);
  }
  if (mask & SInfo::kC_RearRight) {
    AddDirectionalRouting(source++, xf.Rotate(kRearRight), routings);
  }
  return source;
}

int CAxalWorldChannelRouter::RouteHeadRelative(const NAxal::SChannelInfo& info, const CTransform4f& listener,
                                               float right, float forward, float center,
                                               TChannelRoutings& routings) const {
  routings.clear();
  if (info.mCount == 1) {
    const int source = 0;
    if (info.mMask == SInfo::kC_LowFrequency) {
      routings.reserve(1);
      routings.emplace_back(source, NAxal::kWM_LowFrequency, kFull);
      return 1;
    }
    if (info.mMask == SInfo::kC_Center) {
      routings.reserve(5);
      RouteAroundHead(0, listener, right, forward, center, routings);
      return 1;
    }
  }
  if (info.mMask == (SInfo::kC_FrontLeft | SInfo::kC_FrontRight)) {
    routings.reserve(10);
    RouteAroundHead(0, listener, -1.f, forward, center, routings);
    RouteAroundHead(1, listener, 1.f, forward, center, routings);
    return 2;
  }
  return RouteOrientedAmbient(info, listener, routings);
}

void CAxalWorldChannelRouter::RouteAroundHead(int source, const CTransform4f& listener, float right, float forward,
                                              float center, TChannelRoutings& routings) const {
  const CTransform4f xf = CTransform4f::Translate(listener * CVector3f(-right, 0.f, forward));
  TChannelRoutings around;
  RouteSpatial(kMono, listener, xf, kHeadRange, center, around);
  for (const SChannelRouting& routing : around) {
    routings.emplace_back(static_cast< const int& >(source), routing.mDestination, routing.mVolume);
  }
}

void CAxalWorldChannelRouter::AddDirectionalRouting(int source, const CVector3f& direction,
                                                    TChannelRoutings& routings) const {
  const int& channel = source;
  routings.reserve(ulong(long(routings.size()) + 4));
  routings.emplace_back(channel, NAxal::kWM_Front, CMath::FastMax(0.f, direction.GetZ()));
  routings.emplace_back(channel, NAxal::kWM_Back, CMath::FastMax(0.f, -direction.GetZ()));
  routings.emplace_back(channel, NAxal::kWM_Right, CMath::FastMax(0.f, -direction.GetX()));
  routings.emplace_back(channel, NAxal::kWM_Left, CMath::FastMax(0.f, direction.GetX()));
}
