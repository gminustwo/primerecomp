#pragma once

#include "Kyoto/Audio/CAxalVoice.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

// Spreads a sound that isn't in the world over the speakers: pan is from -1 (left) to 1, fade from -1 (back) to 1. Those
// and other parameter names are guesses.
class CAxalChannelMixer {
public:
  virtual ~CAxalChannelMixer() {}
  // Returns how many channels the sound has.
  virtual int RouteAbsoluteByChannelMask(const NAxal::SChannelInfo& info, float pan, float fade, float rear,
                                         TChannelRoutings& routings) const = 0;
  // For a sound with one channel.
  virtual void RouteAbsolute(float pan, float fade, float rear, float center, TChannelRoutings& routings) const = 0;

  // Whether sounds with six channels keep the sixth in stereo.
  static void EnableLFE(bool enable);
  static rstl::single_ptr< CAxalChannelMixer > Create_5_1();
  static rstl::single_ptr< CAxalChannelMixer > Create_Stereo();
};

class CAxalChannelMixer5_1 : public CAxalChannelMixer {
public:
  int RouteAbsoluteByChannelMask(const NAxal::SChannelInfo& info, float pan, float fade, float rear,
                                 TChannelRoutings& routings) const override;
  void RouteAbsolute(float pan, float fade, float rear, float center, TChannelRoutings& routings) const override;
};

class CAxalChannelMixerStereo : public CAxalChannelMixer {
public:
  int RouteAbsoluteByChannelMask(const NAxal::SChannelInfo& info, float pan, float fade, float rear,
                                 TChannelRoutings& routings) const override;
  void RouteAbsolute(float pan, float fade, float rear, float center, TChannelRoutings& routings) const override;
};
