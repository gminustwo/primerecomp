#include "MetroidPrime/CUniverseState.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "rstl/algorithm.hpp"

CUniverseState::CUniverseState() {}

CUniverseState::CUniverseState(CInputBitStream& in, uint version) { ResetFromStream(in, version); }

void CUniverseState::ResetFromStream(CInputBitStream& in, uint version) {
  const uint count = in.ReadBits(16);
  mAreas.clear();
  for (uint i = 0; i < count; ++i) {
    mAreas.push_back(CAreaState(in, version));
  }
  mViewedCinematics = rstl::reserved_vector< CGuid, 300 >(in.Stream());
  rstl::sort(mViewedCinematics.begin(), mViewedCinematics.end());
}

CUniverseState::~CUniverseState() {}

void CUniverseState::PutTo(COutputBitStream& out) const {
  out.WriteBits(ushort(mAreas.size()), 16);
  for (const CAreaState* it = mAreas.begin(); it != mAreas.end(); ++it) {
    it->PutTo(out);
  }
  COutputStream& stream = out.Stream();
  stream.WriteInt32(mViewedCinematics.size());
  for (const CGuid& id : mViewedCinematics) {
    id.PutTo(stream);
  }
}

const CAreaState* CUniverseState::GetAreaState(const CGuid& area) const {
  for (const CAreaState& state : mAreas) {
    if (state.GetId() == area) {
      return &state;
    }
  }
  return nullptr;
}

CAreaState* CUniverseState::AreaState(const CGuid& area) {
  for (CAreaState& state : mAreas) {
    if (state.GetId() == area) {
      return &state;
    }
  }
  return nullptr;
}

CAreaState& CUniverseState::AddStateForArea(const CAreaInfo& area) {
  CAreaState* const state = AreaState(area.GetId());
  if (state != nullptr) {
    return *state;
  }
  mAreas.push_back(CAreaState(area));
  return mAreas.back();
}

CAreaState& CUniverseState::AddStateForArea(const CObjectId& area) {
  CAreaState* const state = AreaState(area);
  if (state != nullptr) {
    return *state;
  }
  mAreas.push_back(CAreaState(area));
  return mAreas.back();
}

bool CUniverseState::HasViewedCinematic(const CGuid& id) const {
  return rstl::binary_find(mViewedCinematics.begin(), mViewedCinematics.end(), id, rstl::less< CGuid >()) !=
         mViewedCinematics.end();
}

void CUniverseState::MarkCinematicAsViewed(const CGuid& id) {
  CGuid* const at =
      rstl::lower_bound(mViewedCinematics.begin(), mViewedCinematics.end(), id, rstl::less< CGuid >());
  if (*at != id) { // even at the end, where there's room for one more
    mViewedCinematics.insert(at, id);
  }
}

void CUniverseState::ResetEnvironmentVariablesToDefault() {
  for (CAreaState* it = mAreas.begin(); it != mAreas.end(); ++it) {
    it->EnvironmentVars().ResetValuesToDefault();
  }
}

void CUniverseState::RemoveEnvironmentVariables() {
  for (CAreaState& state : mAreas) {
    state.EnvironmentVars().RemoveValues();
  }
}
