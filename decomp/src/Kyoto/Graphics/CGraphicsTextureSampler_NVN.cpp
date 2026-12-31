#include "Kyoto/Graphics/CGraphicsTextureSampler_NVN.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CFrameDelayedKiller_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDescriptorTable_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsDevice_NVN.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "rstl/reserve_by_doubling.hpp"
#include "rstl/reserved_vector.hpp"

namespace {

// The numbers of the last column are NVN's.
struct SBorderColor {
  int mBorder;
  float mColor[4];
};
const SBorderColor kBorderColors[3] = {
    {0, {0.f, 0.f, 0.f, 0.f}},
    {1, {0.f, 0.f, 0.f, 1.f}},
    {2, {1.f, 1.f, 1.f, 1.f}},
};
const int kWrapModes[5] = {7, 1, 6, 2, 5};

inline int GetMinFilter(ETextureFilter filter, ETextureMipFilter mipFilter) {
  switch (int(filter)) {
  case 0:
    return int(mipFilter) == 0 ? 2 : int(mipFilter) == 1 ? 4 : 2;
  case 1:
    return int(mipFilter) == 0 ? 3 : int(mipFilter) == 1 ? 5 : 3;
  default:
    return 2;
  }
}

inline int GetWrapMode(ETextureWrap wrap) {
  return uint(wrap) < 5 ? kWrapModes[int(wrap)] : 1;
}

inline float GetMaxAnisotropy(ETextureAnisotropicRatio ratio) {
  switch (int(ratio)) {
  case 1:
    return 2.f;
  case 2:
    return 4.f;
  case 3:
    return 8.f;
  case 4:
    return 16.f;
  default:
    return 1.f;
  }
}

inline int GetCompareFunction(ECompareFunction compare) {
  switch (int(compare)) {
  case 0:
    return 1;
  case 2:
    return 6;
  case 3:
    return 2;
  case 4:
    return 4;
  case 5:
    return 3;
  case 6:
    return 7;
  case 7:
    return 5;
  default:
    return 8;
  }
}

rstl::single_ptr< NVNManaged::CSampler >
BuildSampler(CGraphicsDevice_NVN& device, const SBuildTextureSamplerParams_NVN& params) {
  NVNsamplerBuilder builder;
  pfnc_nvnSamplerBuilderSetDefaults(&builder);
  pfnc_nvnSamplerBuilderSetLodBias(&builder, params.mParams.mLodBias);
  pfnc_nvnSamplerBuilderSetLodClamp(&builder, params.mParams.mMinLod, params.mParams.mMaxLod);
  pfnc_nvnSamplerBuilderSetMinMagFilter(&builder, GetMinFilter(params.mParams.mFilter, params.mParams.mMipFilter),
                                        int(params.mParams.mFilter) == 1);
  pfnc_nvnSamplerBuilderSetWrapMode(&builder, GetWrapMode(params.mParams.mWrapU),
                                    GetWrapMode(params.mParams.mWrapV), GetWrapMode(params.mParams.mWrapW));
  if (params.mParams.mBorder != kTB_None) {
    pfnc_nvnSamplerBuilderSetBorderColor(&builder, kBorderColors[int(params.mParams.mBorder)].mColor);
  }
  if (params.mParams.mAnisotropy != kTAR_None) {
    pfnc_nvnSamplerBuilderSetMaxAnisotropy(&builder, GetMaxAnisotropy(params.mParams.mAnisotropy));
  }
  if (params.mParams.mCompare != kCF_None) {
    pfnc_nvnSamplerBuilderSetCompare(&builder, 1, GetCompareFunction(params.mParams.mCompare));
  }
  rstl::single_ptr< NVNManaged::CSampler > sampler(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(6)) NVNManaged::CSampler());
  if (!sampler->Init(device, builder)) {
    return rstl::single_ptr< NVNManaged::CSampler >();
  }
  return sampler;
}

} // namespace

SBuildTextureSamplerParams_NVN::SBuildTextureSamplerParams_NVN(
    const SBuildTextureSamplerParams& params, TTextureSamplerFlagsNVN flags)
: mParams(params), mFlags(flags) {}

CGraphicsTextureSampler_NVN::CGraphicsTextureSampler_NVN() : mId(-1), mPlainId(-1) {
  for (int i = 0; i < kNumBiased; ++i) {
    mBiasedIds[i] = -1;
  }
}

CGraphicsTextureSampler_NVN::~CGraphicsTextureSampler_NVN() { Destroy(); }

void CGraphicsTextureSampler_NVN::Destroy() {
  rstl::reserved_vector< uint, 6 > ids;
  CFrameDelayedKiller_NVN::AddSampler(rstl::move(mSampler));
  CFrameDelayedKiller_NVN::AddSampler(rstl::move(mPlain));
  if (mId != -1) {
    ids.push_back(uint(mId));
    mId = -1;
  }
  if (mPlainId != -1) {
    ids.push_back(uint(mPlainId));
    mPlainId = -1;
  }
  for (int i = 0; i < kNumBiased; ++i) {
    CFrameDelayedKiller_NVN::AddSampler(rstl::move(mBiased[ulong(i)]));
    if (mBiasedIds[i] != -1) {
      ids.push_back(uint(mBiasedIds[i]));
      mBiasedIds[i] = -1;
    }
  }
  CFrameDelayedKiller_NVN::AddSamplerDescriptors(ids.data(), uint(ids.size()));
}

bool CGraphicsTextureSampler_NVN::BuildFromParams(CGraphicsDevice_NVN& device,
                                                  const SBuildTextureSamplerParams_NVN& params) {
  Destroy();
  const bool biased = params.mParams.x2c_;
  rstl::reserved_vector< STextureSamplerRegistrationRequest, 6 > requests;

  mSampler = BuildSampler(device, params);
  if (mSampler.get() == nullptr) {
    return false;
  }
  SetData(params.mParams);
  mFlags = params.mFlags;
  STextureSamplerRegistrationRequest request = {&mSampler->GetSampler(), &mId};
  requests.push_back(request);

  if (biased) {
    SBuildTextureSamplerParams_NVN plain(params);
    plain.mParams.mLodBias = -1.f;
    mPlain = BuildSampler(device, plain);
    if (mPlain.get() == nullptr) {
      return false;
    }
    STextureSamplerRegistrationRequest plainRequest = {&mPlain->GetSampler(), &mPlainId};
    requests.push_back(plainRequest);
  }

  // The same with the sharpest levels left out, in quarters of a level.
  for (int i = 0; i < kNumBiased; ++i) {
    SBuildTextureSamplerParams_NVN other(params);
    other.mParams.mMinLod += float(i + 1) * 0.25f;
    if (__builtin_fabsf(other.mParams.mMinLod - float(int(other.mParams.mMinLod))) >= 1e-05f) {
      other.mParams.mMipFilter = ETextureMipFilter(1);
    }
    mBiased[ulong(i)] = BuildSampler(device, other);
    if (mBiased[ulong(i)].get() == nullptr) {
      return false;
    }
    STextureSamplerRegistrationRequest otherRequest = {&mBiased[ulong(i)]->GetSampler(),
                                                       &mBiasedIds[i]};
    requests.push_back(otherRequest);
  }

  if (requests.size() != 0) {
    CGraphicsDescriptorTable_NVN* const table = CGraphicsServerDevice::NVN_DescriptorTable();
    if (table == nullptr || !table->RegisterSamplers(requests.data(), uint(requests.size()))) {
      return false;
    }
  }
  if (!biased) {
    mPlainId = mId;
  }
  return true;
}

CGraphicsTextureSamplerCache_NVN::CGraphicsTextureSamplerCache_NVN() {}

CGraphicsTextureSamplerCache_NVN::~CGraphicsTextureSamplerCache_NVN() {}

rstl::rc_ptr< CGraphicsTextureSampler_NVN >
CGraphicsTextureSamplerCache_NVN::GetSampler(CGraphicsDevice_NVN& device,
                                             const SBuildTextureSamplerParams_NVN& params) {
  for (const rstl::rc_ptr< CGraphicsTextureSampler_NVN >& sampler : mSamplers) {
    if (sampler->GetParams() == params.mParams && sampler->GetFlags().GetBits() == params.mFlags.GetBits()) {
      return sampler;
    }
  }
  CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  rstl::ncrc_ptr< CGraphicsTextureSampler_NVN > sampler =
      rstl::allocate_ncrc_ptr< CGraphicsTextureSampler_NVN >(TGraphicsAllocator());
  if (!sampler->BuildFromParams(device, params)) {
    return rstl::rc_ptr< CGraphicsTextureSampler_NVN >();
  }
  rstl::reserve_by_doubling(mSamplers, ulong(long(mSamplers.size()) + 1), 1);
  mSamplers.push_back(sampler);
  return sampler;
}

void CGraphicsTextureSamplerCache_NVN::ClearCache() { mSamplers.clear(); }
