#include "Kyoto/Audio/CAxalAcousticEffect.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"

void CAxalAcousticEffect::AuxUpdate() {}

CAxalAcousticEffect::~CAxalAcousticEffect() {
  FreeEffectBuffer();
  mAllocator = nullptr;
}

void CAxalAcousticEffect::FreeEffectBuffer() {
  if (mBuffer == nullptr) {
    return;
  }
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator != nullptr &&
      mAllocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    mapped->FreeMappedMemory(mBuffer);
  } else {
    CMemory::FreeMappedMemory(mBuffer);
  }
  mBuffer = nullptr;
}

bool CAxalAcousticEffect::CheckUpdateValue(float* value, float constant, const CMayaSpline& spline, float t) {
  const float current = spline.GetKnotCount() != 0 ? spline.EvaluateAt(t, nullptr) : constant;
  if (*value != current) {
    *value = current;
    return true;
  }
  return false;
}

void CAxalAcousticEffect::Begin(CAxalSystem& system) { SetChannelContributions(system, mContribution); }

void CAxalAcousticEffect::End(CAxalSystem& system) {}

bool CAxalAcousticEffect::HasEnded(CAxalSystem& system) { return true; }

void CAxalAcousticEffect::AllocateEffectBuffer(size_t size) {
  const size_t len = (size + 0x3f) & ~size_t(0x3f);
  const IAllocator::EHint hint = IAllocator::EHint(0x2000 | IAllocator::kHI_Aligned);
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator != nullptr &&
      mAllocator->QueryInterface(IAllocator::kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    mBuffer = mapped->AllocMappedMemory(len, 0x40, hint, IMappedMemory::kMT_Audio, nullptr);
  } else {
    mBuffer = CMemory::AllocMappedMemory(len, hint, IMappedMemory::kMT_Audio, IAllocator::kSC_Default, 0x40,
                                         nullptr, nullptr);
  }
}

nn::TimeSpan CAxalAcousticEffect::ToTimespan(float milliseconds) {
  return nn::TimeSpan::FromNanoSeconds(long(milliseconds * 1000000.f));
}

void CAxalAcousticEffect::SetChannelContributions(CAxalSystem& system,
                                                  const NAxal::SChannelContribution& contribution) {
  mContribution = contribution;
}

void CAxalAcousticEffect::SetReturnLevel(CAxalSystem& system, float level) {
  if (!mInitialized || mWetMix == 0) {
    return;
  }
  if (nn::audio::SubMixType* mix = system.WetMix(mWetMix)) {
    nn::audio::SetSubMixVolume(mix, mReturnLevel * level);
  }
}

void CAxalAcousticEffect::SetWetDryMix(CAxalSystem& system, float mix) {}

void CAxalAcousticEffect::GetLaneIndicies(const CAxalSystem& system, int count, uint lane,
                                          rstl::array< signed char, 6 >& out) {
  const rstl::array< signed char, 6 >& indices = system.GetWorldMixerIndices();
  for (int i = 0; i < count; ++i) {
    out[i] = indices[i] + lane * 6;
  }
}
