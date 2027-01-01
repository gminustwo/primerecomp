#pragma once

#include "Kyoto/Audio/CAxalVoice.hpp"
#include "types.h"

class CTransform4f;
class CVector2f;
class CVector3f;

namespace NAxal {

// The channels of the mix of all sounds in the world, which is turned into speakers later. The names are guesses.
enum EWorldMix {
  kWM_Front,
  kWM_Right,
  kWM_Left,
  kWM_Back,
  kWM_Center, // what is right in front of the listener
  kWM_LowFrequency,
};

} // namespace NAxal

// Spreads a sound in the world over the directions around the listener. Each returns how many channels the sound has.
// The parameter names are guesses.
class CAxalWorldChannelRouter {
public:
  // Within the first range it is heard from everywhere, beyond the second only from where it is.
  int RouteSpatial(const NAxal::SChannelInfo& info, const CTransform4f& listener, const CTransform4f& source,
                   const CVector2f& range, float center, TChannelRoutings& routings) const;
  int RouteOrientedAmbient(const NAxal::SChannelInfo& info, const CTransform4f& xf, TChannelRoutings& routings) const;
  int RouteHeadRelative(const NAxal::SChannelInfo& info, const CTransform4f& listener, float right, float forward,
                        float center, TChannelRoutings& routings) const;

private:
  void RouteAroundHead(int source, const CTransform4f& listener, float right, float forward, float center,
                       TChannelRoutings& routings) const;
  void AddDirectionalRouting(int source, const CVector3f& direction, TChannelRoutings& routings) const;
};
