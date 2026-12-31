#pragma once

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The names of the members of these are guesses.

// One place that a bolt goes through.
struct SElectric2NodeData {
  inline SElectric2NodeData()
  : mRadiusScale(1.f)
  , mColor(CColor4f16::White())
  , mLeftRadius(0.1f)
  , mRightRadius(0.1f)
  , x30_(0.f)
  , x34_(0.f)
  , mActive(true) {}

  CQuaternion mOrientation;
  CVector3f mTranslation;
  float mRadiusScale;
  CColor4f16 mColor;
  float mLeftRadius;
  float mRightRadius;
  float x30_;
  float x34_;
  bool mActive : 1;
};
CHECK_SIZEOF(SElectric2NodeData, 0x3c);

// What is drawn of an electric effect of the new engine. Behind it lie the variables that the shaders get.
struct SElectric2RenderData {
  enum { kMaxBolts = 32, kMaxVars = 1 };
  typedef rstl::vector< CVector3f > TPoints;
  typedef void (SElectric2RenderData::*TGather)(NEvaluator::CVarContext& ctx, const NEvaluator::SAddVarAddress& address,
                                                uchar* out);

  struct SLightningBolt {
    // Goes over the bolt and its branches.
    class const_iterator {
    public:
      const_iterator operator++();

      const SLightningBolt* mBolt;
      int mLevel; // 0: the bolt itself
      int mBranch;
    };

    SLightningBolt(int nodeCount);

    rstl::vector< SElectric2NodeData > mNodes;
    rstl::vector< rstl::vector< rstl::vector< SElectric2NodeData > > > mBranches; // by level
  };

  SElectric2RenderData(int boltCount, int nodeCount, int sideCount, float* boltVars, float* nodeVars, uint boltVarCount,
                       uint nodeVarCount, const NEvaluator::SAddVarAddress* addresses, int addressCount);

  static SElectric2RenderData* New(int boltCount, int nodeCount, int sideCount, float* boltVars, float* nodeVars,
                                   uint boltVarCount, uint nodeVarCount, const NEvaluator::SAddVarAddress* addresses,
                                   int addressCount);
  static inline void* operator new(size_t, void* at) { return at; }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  void GatherSystemAddlVar(NEvaluator::CVarContext& ctx, const NEvaluator::SAddVarAddress& address, uchar* out);
  void GatherParticleAddlVar(NEvaluator::CVarContext& ctx, const NEvaluator::SAddVarAddress& address, uchar* out);
  void GatherSubParticleAddlVar(NEvaluator::CVarContext& ctx, const NEvaluator::SAddVarAddress& address, uchar* out);
  void CopyBoltSimulationData(uint index, const rstl::vector< SElectric2NodeData >& nodes,
                              const rstl::vector< rstl::vector< TPoints > >& branches);
  void GatherAddlVarData(NEvaluator::CVarContext& ctx);

  rstl::reserved_vector< rstl::auto_ptr< SLightningBolt >, kMaxBolts > mBolts;
  rstl::reserved_vector< int, kMaxBolts > mRunning; // the numbers of those there are
  int mSegmentCount;                                // of all, with their branches
  int mSideCount;
  int mNodeCount; // of each bolt
  SUVElementSet mUV;
  SUVTransform mTextureTransform;
  int mTextureSpan;
  float mDiffuseSlice; // of a texture with several pictures; the name is the swoosh's
  float* mBoltVars;
  float* mNodeVars;
  uint mBoltVarCount;
  uint mNodeVarCount;
  const NEvaluator::SAddVarAddress* mAddresses;
  int mAddressCount;
  uchar* mVarData[kMaxVars];
  TGather mGather[kMaxVars];
};
CHECK_SIZEOF(SElectric2RenderData, 0x310);
CHECK_OFFSETOF(SElectric2RenderData, mRunning, 0x208);
CHECK_OFFSETOF(SElectric2RenderData, mUV, 0x298);
CHECK_OFFSETOF(SElectric2RenderData, mTextureSpan, 0x2c4);
CHECK_OFFSETOF(SElectric2RenderData, mBoltVars, 0x2d0);
CHECK_OFFSETOF(SElectric2RenderData, mGather, 0x300);
