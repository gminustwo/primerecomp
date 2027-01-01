#include "Kyoto/Animation/CPASDatabase.hpp"

#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"

CPASDatabase::CPASDatabase() {}

CPASDatabase::CPASDatabase(const CPASDatabase& other) : mStates(other.mStates) {}

CPASDatabase::CPASDatabase(CInputStream& in) {
  const NPASDatabase::EFileVersion version = NPASDatabase::EFileVersion(in.Get< int >());
  const uint count = in.Get< uint >();
  mStates.reserve(count);
  if (version == NPASDatabase::kFV_Pas4) {
    in.Get< int >(); // the default state, no longer used
  }
  for (uint i = 0; i < count; ++i) {
    AddAnimState(CPASAnimState(version, in));
  }
}

void CPASDatabase::AddAnimState(CPASAnimState&& state) {
  mStates.emplace(
      rstl::lower_bound(mStates.begin(), mStates.end(), state, rstl::less< CPASAnimState >()),
      rstl::move(state));
}

inline CPASDatabase::TStates::const_iterator CPASDatabase::Find(int id) const {
  return rstl::binary_find(mStates.begin(), mStates.end(), CPASAnimState(id),
                           rstl::less< CPASAnimState >());
}

CPASSearchResult CPASDatabase::FindFirstAnimation(const CPASAnimParmData& data, float weight,
                                                  int ignore) const {
  const TStates::const_iterator state = Find(data.GetStateId());
  if (state == mStates.end()) {
    return CPASSearchResult(0.f, -1, -1);
  }
  return state->FindFirstAnimation(data.GetAnimParmData(), weight, ignore);
}

CPASSearchResult CPASDatabase::FindBestAnimation(const CPASAnimParmData& data, CRandom16& random,
                                                 int ignore) const {
  const TStates::const_iterator state = Find(data.GetStateId());
  if (state == mStates.end()) {
    return CPASSearchResult(0.f, -1, -1);
  }
  return state->FindBestAnimation(data.GetAnimParmData(), random, ignore);
}

bool CPASDatabase::HasAnimState(int id) const { return Find(id) != mStates.end(); }

const CPASAnimState* CPASDatabase::GetAnimState(int id) const { return Find(id).get_pointer(); }

const CPASAnimState* CPASDatabase::FindAnimState(int id) const {
  const TStates::const_iterator state = Find(id);
  return state != mStates.end() ? state.get_pointer() : nullptr;
}

void CPASDatabase::PutTo(COutputStream& out) const {
  out.WriteInt32(NPASDatabase::kFV_Pas4);
  out.WriteUint32(uint(mStates.size()));
  out.WriteInt32(-1);
  for (uint i = 0; i < uint(mStates.size()); ++i) {
    mStates[i].PutTo(NPASDatabase::kFV_Pas4, out);
  }
}
