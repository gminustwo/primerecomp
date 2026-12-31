#pragma once

#include "Kyoto/Audio/IAxalCPUEffect.hpp"
#include "types.h"

namespace NAxal {

struct SInterAuralCrosstalkSettings {
  float mVolume; // in dB
  bool mInvert;
};
CHECK_SIZEOF(SInterAuralCrosstalkSettings, 0x8);

} // namespace NAxal

// Mixes each side a little into the other.
class CAxalCPUEffectInterAuralCrosstalk final : public IAxalCPUEffect {
public:
  CAxalCPUEffectInterAuralCrosstalk(const NAxal::SInterAuralCrosstalkSettings& settings);

  void SendProperties() override;
  NAxal::EEffectType GetType() const override;
  void Init(CAxalSystem& system, uint channels, float wetDry,
            const rstl::array< signed char, 6 >& indices) override;
  void Process(int* samples, uint count) override;

  void SetProperties(const NAxal::SInterAuralCrosstalkSettings& settings);

private:
  inline void UpdateMix(); // the name is a guess

  NAxal::SInterAuralCrosstalkSettings mSettings;
  int mMix; // 16 bits of it behind the point
};
CHECK_SIZEOF(CAxalCPUEffectInterAuralCrosstalk, 0x18);
