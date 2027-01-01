#include "Kyoto/Audio/CAxalCPUEffectInterAuralCrosstalk.hpp"

inline void CAxalCPUEffectInterAuralCrosstalk::UpdateMix() {
  mMix = int(NAxal::ConvertDbToScale(mSettings.mVolume) * 65536.f);
  if (mSettings.mInvert) {
    mMix = -mMix;
  }
}

static inline void MixPair(int& left, int& right, long mix) {
  const int l = left;
  const int r = right;
  left = l + int(ulong(r * mix) >> 16);
  right = r + int(ulong(l * mix) >> 16);
}

CAxalCPUEffectInterAuralCrosstalk::CAxalCPUEffectInterAuralCrosstalk(
    const NAxal::SInterAuralCrosstalkSettings& settings)
: mSettings(settings) {
  UpdateMix();
}

void CAxalCPUEffectInterAuralCrosstalk::SendProperties() { UpdateMix(); }

NAxal::EEffectType CAxalCPUEffectInterAuralCrosstalk::GetType() const { return NAxal::kET_InterAuralCrosstalk; }

void CAxalCPUEffectInterAuralCrosstalk::Init(CAxalSystem& system, uint channels, float wetDry,
                                             const rstl::array< signed char, 6 >& indices) {}

void CAxalCPUEffectInterAuralCrosstalk::SetProperties(const NAxal::SInterAuralCrosstalkSettings& settings) {
  mSettings = settings;
  UpdateMix();
}

void CAxalCPUEffectInterAuralCrosstalk::Process(int* samples, uint count) {
  const long mix = mMix;
  if (mMix == 0) {
    return;
  }
  // All samples of a channel are together: front left and right, then the rear ones.
  for (uint i = 0; i < count; ++i) {
    MixPair(samples[i], samples[count + i], mix);
    MixPair(samples[count * 2 + i], samples[count * 3 + i], mix);
  }
}
