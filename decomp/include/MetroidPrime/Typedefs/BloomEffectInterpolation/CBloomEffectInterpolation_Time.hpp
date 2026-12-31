#pragma once

#include "MetroidPrime/ScriptLoader/SLdrBloomEffectInterpolation_Time.hpp"
#include "MetroidPrime/Typedefs/BloomEffectInterpolation/IBloomEffectInterpolation.hpp"

class CBloomEffectInterpolation_Time : public IBloomEffectInterpolation {
public:
  CBloomEffectInterpolation_Time(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CBloomEffectInterpolation_Time() override;

  TYPEDEF_CLASS(BloomEffectInterpolation_Time);

  // The game inlines this; the name is a guess.
  inline float GetDuration() const {
    return static_cast< const SLdrBloomEffectInterpolation_Time& >(*mProperties).x8_;
  }
};
CHECK_SIZEOF(CBloomEffectInterpolation_Time, 0x18);
