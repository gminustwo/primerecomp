#pragma once

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/NVNManaged.hpp"
#include "rstl/array.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDevice_NVN;

enum ETextureSamplerFlagNVN : int {};
typedef rstl::enum_bit_field< ETextureSamplerFlagNVN, uchar, ETextureSamplerFlagNVN(8) >
    TTextureSamplerFlagsNVN;

struct SBuildTextureSamplerParams_NVN {
  SBuildTextureSamplerParams_NVN(const SBuildTextureSamplerParams& params,
                                 TTextureSamplerFlagsNVN flags);

  SBuildTextureSamplerParams mParams;
  TTextureSamplerFlagsNVN mFlags;
};
CHECK_SIZEOF(SBuildTextureSamplerParams_NVN, 0x34);

// A sampler, and the same one for a few other levels of detail.
class CGraphicsTextureSampler_NVN : public CGraphicsTextureSampler {
public:
  static const int kNumBiased = 4;

  CGraphicsTextureSampler_NVN();
  ~CGraphicsTextureSampler_NVN() override;

  void Destroy();
  bool BuildFromParams(CGraphicsDevice_NVN& device, const SBuildTextureSamplerParams_NVN& params);

  inline TTextureSamplerFlagsNVN GetFlags() const { return mFlags; }
  inline int GetId() const { return mId; }
  inline int GetPlainId() const { return mPlainId; }
  inline int GetBiasedId(int i) const { return mBiasedIds[i]; }

private:
  rstl::single_ptr< NVNManaged::CSampler > mSampler;
  rstl::single_ptr< NVNManaged::CSampler > mPlain; // what differs in it isn't known
  TTextureSamplerFlagsNVN mFlags;
  int mId; // in the descriptor table, none is -1
  int mPlainId;
  rstl::array< rstl::single_ptr< NVNManaged::CSampler >, kNumBiased > mBiased;
  int mBiasedIds[kNumBiased];
};
CHECK_SIZEOF(CGraphicsTextureSampler_NVN, 0x88);

// Every kind of sampler once.
class CGraphicsTextureSamplerCache_NVN {
public:
  CGraphicsTextureSamplerCache_NVN();
  ~CGraphicsTextureSamplerCache_NVN();

  // None when it can't be made.
  rstl::rc_ptr< CGraphicsTextureSampler_NVN >
  GetSampler(CGraphicsDevice_NVN& device, const SBuildTextureSamplerParams_NVN& params);
  void ClearCache();

private:
  rstl::vector< rstl::rc_ptr< CGraphicsTextureSampler_NVN > > mSamplers;
};
CHECK_SIZEOF(CGraphicsTextureSamplerCache_NVN, 0x10);
