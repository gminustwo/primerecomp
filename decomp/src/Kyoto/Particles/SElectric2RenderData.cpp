#include "Kyoto/Particles/SElectric2RenderData.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "rstl/new.hpp"

// The game inlines it; the name is a guess.
template < typename T >
static inline T GetVarSize(uint type) {
  switch (type) {
  case NEvaluator::kVT_Int:
    return sizeof(int);
  case NEvaluator::kVT_Real:
    return sizeof(float);
  case NEvaluator::kVT_Vector:
    return sizeof(CVector3f);
  case NEvaluator::kVT_Rotation:
    return sizeof(CQuaternion);
  case NEvaluator::kVT_Color:
    return sizeof(CColor4f16);
  default:
    return 0;
  }
}

SElectric2RenderData::SLightningBolt::SLightningBolt(int nodeCount) { mNodes.resize_uninitialized(long(nodeCount)); }

SElectric2RenderData::SLightningBolt::const_iterator SElectric2RenderData::SLightningBolt::const_iterator::operator++() {
  if (mLevel == 0) {
    mLevel = 1;
  } else if (mLevel <= mBolt->mBranches.size()) {
    if (mBranch >= mBolt->mBranches[mLevel - 1].size() - 1) {
      ++mLevel;
      mBranch = 0;
    } else {
      ++mBranch;
    }
  }
  return *this;
}

SElectric2RenderData::SElectric2RenderData(int boltCount, int nodeCount, int sideCount, float* boltVars,
                                           float* nodeVars, uint boltVarCount, uint nodeVarCount,
                                           const NEvaluator::SAddVarAddress* addresses, int addressCount)
: mSegmentCount(0)
, mSideCount(sideCount)
, mNodeCount(nodeCount)
, mUV(SUVElementSet::Default())
, mTextureSpan(0)
, mDiffuseSlice(0.f)
, mBoltVars(boltVars)
, mNodeVars(nodeVars)
, mBoltVarCount(boltVarCount)
, mNodeVarCount(nodeVarCount)
, mAddresses(addresses)
, mAddressCount(addressCount)
, mGather() {
  mTextureTransform.mValid = false;
  for (int i = 0; i < boltCount; ++i) {
    mBolts.push_back(rstl::auto_ptr< SLightningBolt >(NEW SLightningBolt(nodeCount)));
  }
}

SElectric2RenderData* SElectric2RenderData::New(int boltCount, int nodeCount, int sideCount, float* boltVars,
                                                float* nodeVars, uint boltVarCount, uint nodeVarCount,
                                                const NEvaluator::SAddVarAddress* addresses, int addressCount) {
  int* const sizes = static_cast< int* >(__builtin_alloca(size_t(addressCount) * sizeof(int)));
  int size = sizeof(SElectric2RenderData);
  for (int i = 0; i < addressCount; ++i) {
    const NEvaluator::SAddVarAddress& address = addresses[i];
    if (!address.mHasId) {
      continue;
    }
    switch (address.mContext) {
    case NEvaluator::kVC_System:
      sizes[i] = GetVarSize< int >(address.mType);
      break;
    case NEvaluator::kVC_Particle:
      sizes[i] = GetVarSize< int >(address.mType) * boltCount;
      break;
    case NEvaluator::kVC_SubParticle:
      sizes[i] = nodeCount * boltCount * GetVarSize< int >(address.mType);
      break;
    default:
      continue;
    }
    size += sizes[i];
  }
  void* const memory = CMemoryPooled::AllocPooled(size_t(long(size)), false, IAllocator::ECategory(15), nullptr);
  SElectric2RenderData* const data = new (memory) SElectric2RenderData(
      boltCount, nodeCount, sideCount, boltVars, nodeVars, boltVarCount, nodeVarCount, addresses, addressCount);
  uchar* place = reinterpret_cast< uchar* >(data + 1);
  for (int i = 0; i < addressCount; ++i) {
    const NEvaluator::SAddVarAddress& address = addresses[i];
    if (!address.mHasId) {
      continue;
    }
    data->mVarData[i] = place;
    place += sizes[i];
    switch (address.mContext) {
    case NEvaluator::kVC_System:
      data->mGather[i] = &SElectric2RenderData::GatherSystemAddlVar;
      break;
    case NEvaluator::kVC_Particle:
      data->mGather[i] = &SElectric2RenderData::GatherParticleAddlVar;
      break;
    case NEvaluator::kVC_SubParticle:
      data->mGather[i] = &SElectric2RenderData::GatherSubParticleAddlVar;
      break;
    }
  }
  return data;
}

void SElectric2RenderData::GatherSystemAddlVar(NEvaluator::CVarContext& ctx, const NEvaluator::SAddVarAddress& address,
                                               uchar* out) {
  CBasics::FastMemCopy(out, ctx.GetVar(address), GetVarSize< long >(address.mType));
}

void SElectric2RenderData::GatherParticleAddlVar(NEvaluator::CVarContext& ctx,
                                                 const NEvaluator::SAddVarAddress& address, uchar* out) {
  const long size = GetVarSize< long >(address.mType);
  for (const int bolt : mRunning) {
    ctx.mVars[NEvaluator::kVC_Particle] = mBoltVars + mBoltVarCount * uint(bolt);
    CBasics::FastMemCopy(out, ctx.GetVar(address), size);
    out += size;
  }
}

void SElectric2RenderData::GatherSubParticleAddlVar(NEvaluator::CVarContext& ctx,
                                                    const NEvaluator::SAddVarAddress& address, uchar* out) {
  const long size = GetVarSize< long >(address.mType);
  const uint stride = uint(mNodeCount) * mNodeVarCount;
  for (const int bolt : mRunning) {
    ctx.mVars[NEvaluator::kVC_SubParticle] = mNodeVars + stride * uint(bolt);
    for (int i = 0; i < mNodeCount; ++i) {
      CBasics::FastMemCopy(out, ctx.GetVar(address), size);
      out += size;
      ctx.mVars[NEvaluator::kVC_SubParticle] += mNodeVarCount;
    }
  }
}

void SElectric2RenderData::CopyBoltSimulationData(uint index, const rstl::vector< SElectric2NodeData >& nodes,
                                                  const rstl::vector< rstl::vector< TPoints > >& branches) {
  SLightningBolt& bolt = *mBolts[index];
  if (nodes.size() != 0) {
    mSegmentCount += nodes.size() - 1;
    for (int i = 0; i < nodes.size(); ++i) {
      bolt.mNodes[i] = nodes[i];
    }
  }
  while (bolt.mBranches.size() < branches.size()) {
    bolt.mBranches.reserve(long(bolt.mBranches.size()) + 1);
    bolt.mBranches.push_back(rstl::vector< rstl::vector< SElectric2NodeData > >());
  }
  while (bolt.mBranches.size() > branches.size()) {
    bolt.mBranches.pop_back();
  }
  for (int i = 0; i < branches.size(); ++i) {
    const rstl::vector< TPoints >& from = branches[i];
    rstl::vector< rstl::vector< SElectric2NodeData > >& to = bolt.mBranches[i];
    while (to.size() < from.size()) {
      to.reserve(long(to.size()) + 1);
      to.push_back(rstl::vector< SElectric2NodeData >());
      to.back().resize_uninitialized(long(nodes.size()));
      for (SElectric2NodeData& node : to.back()) {
        node.mRadiusScale = 1.f;
        node.mOrientation = CQuaternion::sNoRotation;
        node.mColor = CColor4f16::White();
        node.mLeftRadius = 0.1f;
        node.mRightRadius = 0.1f;
        node.x30_ = 0.f;
        node.x34_ = 0.f;
        node.mActive = true;
      }
    }
    while (to.size() > from.size()) {
      to.pop_back();
    }
    for (int j = 0; j < from.size(); ++j) {
      const TPoints& points = from[j];
      if (points.size() != 0) {
        mSegmentCount += points.size() - 1;
        for (int k = 0; k < points.size(); ++k) {
          to[j][k].mTranslation = points[k];
        }
      }
    }
  }
}

void SElectric2RenderData::GatherAddlVarData(NEvaluator::CVarContext& ctx) {
  for (int i = 0; i < mAddressCount; ++i) {
    if (mAddresses[i].mHasId) {
      (this->*mGather[i])(ctx, mAddresses[i], mVarData[i]);
    }
  }
}
