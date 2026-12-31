#include "Kyoto/Graphics/CWindModelDataSource.hpp"

#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CModelDataSourceManager.hpp"
#include "Kyoto/Graphics/CWindModelDataSourceInstance.hpp"
#include "Kyoto/Graphics/CWindModelDataSourceManager.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector_grow.hpp"

const CFourCC CWindModelDataSource::skType(0x444e4957);
const SWindExternalData* CWindModelDataSourceInstance::spExternalData = nullptr;
float* CWindModelDataSourceInstance::spGlobalTime = nullptr;

SWindSet::SWindSet(const CVector3f& amplitude, const CVector3f& xc, float rate, float ownPart, float ownStrength)
: mAmplitude(amplitude), xc_(xc), mRate(rate), mOwnPart(ownPart), mOwnStrength(ownStrength) {}

SWindSet::SWindSet(CInputStream& in)
: mAmplitude(in), xc_(in), mRate(in.ReadReal32()), mOwnPart(in.ReadReal32()), mOwnStrength(in.ReadReal32()) {}

void SWindSet::PutTo(COutputStream& out) const {
  mAmplitude.PutTo(out);
  xc_.PutTo(out);
  out.WriteReal32(mRate);
  out.WriteReal32(mOwnPart);
  out.WriteReal32(mOwnStrength);
}

bool SWindSet::Compare(const SWindSet& a, const SWindSet& b) { return __builtin_memcmp(&a, &b, sizeof(SWindSet)) == 0; }

SWindExternalImpulseData::SWindExternalImpulseData()
: mPosition(CVector3f::skZeroVector), mScale(CVector3f::skOneVector), x18_(0.f), x1c_(0.f), x20_(0.f), x24_(0.f) {}

SWindExternalData::SWindExternalData() : mDirection(CVector3f::skRightVector), mStrength(1.f) {}

CWindModelDataSource::CWindModelDataSource(const rstl::vector< SWindSet >& sets, const rstl::vector< uchar >& meshes)
: CModelDataSource(CFourCC(0x444e4957)), mSets(sets), mMeshes(meshes) {}

CWindModelDataSource::CWindModelDataSource(CInputStream& in)
: CModelDataSource(CFourCC(0x444e4957)), mSets(in), mMeshes(in) {}

void CWindModelDataSource::PutTo(COutputStream& out) const {
  CModelDataSource::PutTo(out);
  coutput_stream_helper(mSets, out);
  mMeshes.PutTo(out);
}

CModelDataSourceInstance* CWindModelDataSource::BuildInstance() const {
  return new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(4)) CWindModelDataSourceInstance;
}

CWindModelDataSourceManager::CWindModelDataSourceManager() {}

CWindModelDataSourceManager::~CWindModelDataSourceManager() {}

void CWindModelDataSourceManager::ResetToInitialState() {
  for (int i = 0; i < mData.size(); ++i) {
    *mData[i] = CWindAnimMaterialData(EMaterialDataId(100));
    mBoundPadding[i] = CVector3f(0.f, 0.f, 0.f);
    SimulateSingle(SWindSimVars(), 0.f, uint(i));
  }
}

// How far the wind reaches along an axis: some of it comes from the side.
static inline float Reach(float direction) { return __builtin_fabsf(direction) * 0.75f + 0.25f; }

void CWindModelDataSourceManager::SimulateSingle(const SWindSimVars& vars, float dt, uint handle) {
  CWindAnimMaterialData& data = *mData[handle];
  const SWindSet& set = mSets[handle];
  SWindDataPOD& wind = data.WindAnimData();
  const float time = CWindModelDataSourceInstance::spGlobalTime != nullptr
                         ? set.mRate * *CWindModelDataSourceInstance::spGlobalTime
                         : wind.mTime + set.mRate * dt;
  const float ownPart = set.mOwnPart;
  const float scenePart = 1.f - ownPart;
  const float strength = vars.mStrength;
  const CVector3f direction = vars.mDirection;
  const CVector3f amplitude = set.mAmplitude;
  wind.mAmplitude = amplitude;
  wind.mTime = time;
  const float sceneStrength = scenePart * strength;
  wind.mDirection = CVector3f(direction.GetX() * sceneStrength, sceneStrength * direction.GetY(),
                              sceneStrength * direction.GetZ());
  const float half = strength * 0.5f;
  wind.mMagnitude = half + ownPart * (set.mOwnStrength - half);
  const CVector3f reach(Reach(direction.GetX()), Reach(direction.GetY()), Reach(direction.GetZ()));
  wind.x20_ = set.xc_;
  wind.x30_ = CVector3f(ownPart + scenePart * reach.GetX(), ownPart + scenePart * reach.GetY(),
                        ownPart + scenePart * reach.GetZ());
  for (uint i = 0; i < 2; ++i) {
    const SWindExternalImpulseData& impulse = vars.mImpulses[i];
    data.SetImpulse(i, impulse.mPosition, impulse.mScale, impulse.x18_, impulse.x1c_, impulse.x20_, impulse.x24_);
  }
  const float largest = rstl::max_val(rstl::max_val(amplitude.GetZ(), amplitude.GetY()), amplitude.GetX());
  const float padding = largest * 1.5f * vars.mStrength;
  mBoundPadding[handle] = CVector3f(reach.GetX() * padding, reach.GetY() * padding, reach.GetZ() * padding);
}

uint CWindModelDataSourceManager::RegisterWindSet(const SWindSet& set) {
  for (int i = 0; i < mSets.size(); ++i) {
    if (SWindSet::Compare(set, mSets[i])) {
      ++mUsers[i];
      return uint(i);
    }
  }
  for (int i = 0; i < mUsers.size(); ++i) {
    if (mUsers[i] == 0) {
      mSets[i] = set;
      ++mUsers[i];
      SimulateSingle(SWindSimVars(), 0.f, uint(i));
      return uint(i);
    }
  }
  rstl::make_room(mUsers);
  rstl::make_room(mData);
  rstl::make_room(mSets);
  rstl::make_room(mBoundPadding);
  mUsers.push_back(1);
  mData.push_back(rstl::single_ptr< CWindAnimMaterialData >(
      new ("NA", nullptr, IAllocator::EHint(0), IAllocator::ECategory(4)) CWindAnimMaterialData(EMaterialDataId(100))));
  mSets.push_back(set);
  mBoundPadding.push_back(CVector3f(0.f, 0.f, 0.f));
  SimulateSingle(SWindSimVars(), 0.f, uint(mUsers.size() - 1));
  return uint(mUsers.size() - 1);
}

void CWindModelDataSourceManager::ReleaseWindSet(uint handle) { --mUsers[handle]; }

const CWindAnimMaterialData* CWindModelDataSourceManager::GetDataForHandle(uint handle) const {
  return mData[handle].get();
}

const CVector3f& CWindModelDataSourceManager::GetBoundPaddingForHandle(uint handle) const {
  return mBoundPadding[handle];
}

void CWindModelDataSourceManager::Simulate(float dt) {
  if (mData.empty()) {
    return;
  }
  const SWindSimVars vars;
  for (int i = 0; i < mData.size(); ++i) {
    if (mUsers[i] != 0) {
      SimulateSingle(vars, dt, uint(i));
    }
  }
}

CWindModelDataSourceManager::SWindSimVars::SWindSimVars()
: mDirection(SWindDataPOD::skDefaultDirection), mStrength(SWindDataPOD::skDefaultMagnitude) {
  if (const SWindExternalData* const external = CWindModelDataSourceInstance::spExternalData) {
    mDirection = external->mDirection;
    mStrength = external->mStrength;
    mImpulses[0] = external->mImpulses[0];
    mImpulses[1] = external->mImpulses[1];
  }
}

CWindModelDataSourceInstance::CWindModelDataSourceInstance() : CModelDataSourceInstance(CFourCC(0x444e4957)) {}

CWindModelDataSourceInstance::~CWindModelDataSourceInstance() {
  for (uint handle : mHandles) {
    mManager->ReleaseWindSet(handle);
  }
}

CModelDataSourceInstance::TPasses CWindModelDataSourceInstance::GetUsedPasses() const {
  TPasses passes;
  passes.Set(kP_Simulate, true);
  return passes;
}

void CWindModelDataSourceInstance::Build(CModelDataSourceManager& manager,
                                         const rstl::rc_ptr< CModelDataSource >& source, TMaterials& materials) {
  mManager = manager.WindManager();
  const rstl::rc_ptr< CWindModelDataSource > wind = rstl::static_pointer_cast< CWindModelDataSource >(source);
  mHandles.resize_uninitialized(ulong(long(wind->GetSets().size())));
  for (int i = 0; i < wind->GetSets().size(); ++i) {
    mHandles[i] = mManager->RegisterWindSet(wind->GetSets()[i]);
  }
  for (int i = 0; i < materials.size(); ++i) {
    const uchar which = wind->GetMeshes()[i];
    if (which != 0xff) {
      materials[i].AddMaterialData(mManager->GetDataForHandle(mHandles[which]));
    }
  }
}

void CWindModelDataSourceInstance::ResetToInitialState() {}

void CWindModelDataSourceInstance::Simulate(IModelDataSourceOwner& owner, float dt) {
  if (mHandles.size() == 1) {
    owner.SetBoundPadding(mManager->GetBoundPaddingForHandle(mHandles[0]));
    return;
  }
  CVector3f padding = CVector3f::skZeroVector;
  for (uint handle : mHandles) {
    const CVector3f& other = mManager->GetBoundPaddingForHandle(handle);
    padding.SetX(CMath::FastMax(padding.GetX(), other.GetX()));
    padding.SetY(CMath::FastMax(padding.GetY(), other.GetY()));
    padding.SetZ(CMath::FastMax(padding.GetZ(), other.GetZ()));
  }
  owner.SetBoundPadding(padding);
}

CWindModelDataSource::~CWindModelDataSource() {}
