#include "MetroidPrime/CRedundantHintSetMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Player/CRedundantHintManagerMP1.hpp"
#include "rstl/algorithm.hpp"

struct SRedundantHintManagerMP1Check {
  CHECK_OFFSETOF(CRedundantHintManagerMP1, mNextHintIdx, 0x10);
  CHECK_OFFSETOF(CRedundantHintManagerMP1, mOnHold, 0x14);
};

const float CRedundantHintManagerMP1::kSecondsPerHintString = 3.0f;

static const CRedundantHintSetMP1 skEmptyHints;

// The two hints for the Plasma Beam share one state.
static const int kPlasmaBeamHint = 27;
static const int kPlasmaBeam2Hint = 28;
static const char* const kPlasmaBeam2HintName = "Plasma Beam 2";
// Comes on only for those who have the Thermal Visor.
static const int kThermalVisorHint = 17;

static const float kDelayAfterText = 5.0f;
static const float kDismissedTime = 20.0f;
static const float kEpsilon = 1.1920929e-07f;

CRedundantHintBeaconMP1::CRedundantHintBeaconMP1(CInputStream& in)
: mWorldAssetId(in), mAreaAssetId(in), mStringId(in.ReadUint32()) {}

CRedundantHintMP1::CRedundantHintMP1(CInputStream& in, int version)
: mName(in, rstl::string::kSF_LengthPrefixed)
, mImmediateTime(in.ReadReal32())
, mNormalTime(in.ReadReal32())
, mStringId(in.ReadUint32())
, mTextTime(CRedundantHintManagerMP1::kSecondsPerHintString *
            float(version > 0 ? in.ReadInt32() : 1))
, mBeacons(in) {}

CRedundantHintSetMP1::CRedundantHintSetMP1(CInputStream& in) {
  mHints.reserve(ulong(long(in.ReadInt32())));
  for (int i = 0; i < mHints.capacity(); ++i) {
    mHints.push_back(CRedundantHintMP1(in, 1));
  }
}

CRedundantHintSetMP1::CRedundantHintSetMP1() {}

const CRedundantHintSetMP1& CRedundantHintSetMP1::EmptyHints() { return skEmptyHints; }

uint CRedundantHintManagerMP1::CurrentVersion() {
  return NAssetTypesList::query_asset_type_info_by_type(ResType())->mVersion;
}

uint CRedundantHintManagerMP1::ResType() { return 'LUHR'; }

CRedundantHintManagerMP1::SHintState::SHintState()
: mState(kHS_Zero), mTime(0.0f), mDismissedTime(0.0f) {}

CRedundantHintManagerMP1::SHintState::SHintState(EHintState state, float time)
: mState(state), mTime(time), mDismissedTime(0.0f) {}

bool CRedundantHintManagerMP1::SHintState::IsOnLastStringIndex() const {
  return mTime / kSecondsPerHintString < 1.0f;
}

CRedundantHintManagerMP1::CRedundantHintManagerMP1() : mNextHintIdx(-1), mOnHold(false) {}

CRedundantHintManagerMP1::CRedundantHintManagerMP1(CInputStream& in)
: mNextHintIdx(-1), mOnHold(false) {
  mHintStates.reserve(in.ReadUint32());
  for (int i = 0; i < mHintStates.capacity(); ++i) {
    const EHintState state = EHintState(in.ReadInt32());
    const float time = in.ReadReal32();
    mHintStates.push_back(
        SHintState(state, state == kHS_Waiting || state == kHS_Displaying ? time : 0.0f));
    if (state == kHS_Displaying && mNextHintIdx == -1) {
      mNextHintIdx = i;
    }
  }
}

void CRedundantHintManagerMP1::TimeOutHighestPriorityActiveHint() {
  if (mNextHintIdx == -1) {
    return;
  }
  SHintState& state = mHintStates[mNextHintIdx];
  const CRedundantHintMP1& hint = gpUniverseInfo->GetRedundantHintSet().GetHints()[mNextHintIdx];
  state.mTime = hint.GetTextTime() + kDelayAfterText;
}

void CRedundantHintManagerMP1::EnsureDelayedHighestPriorityActiveHint() {
  if (mNextHintIdx == -1) {
    return;
  }
  SHintState& state = mHintStates[mNextHintIdx];
  const CRedundantHintMP1& hint = gpUniverseInfo->GetRedundantHintSet().GetHints()[mNextHintIdx];
  state.mTime = rstl::max_val(hint.GetTextTime() + kDelayAfterText, state.mTime);
}

void CRedundantHintManagerMP1::DelayHighestPriorityActiveHint(float time) {
  if (mNextHintIdx == -1) {
    return;
  }
  SHintState& state = mHintStates[mNextHintIdx];
  const CRedundantHintMP1& hint = gpUniverseInfo->GetRedundantHintSet().GetHints()[mNextHintIdx];
  state.mTime = rstl::max_val(hint.GetTextTime() + time, state.mTime);
}

void CRedundantHintManagerMP1::PutTo(COutputStream& out) const {
  out.WriteInt32(mHintStates.size());
  for (const SHintState& state : mHintStates) {
    out.WriteInt32(state.mState);
    out.WriteReal32(state.mTime);
  }
}

void CRedundantHintManagerMP1::InitializeHintStates() {
  if (mHintStates.empty()) {
    mHintStates.assign(ulong(long(gpUniverseInfo->GetRedundantHintSet().GetHints().size())),
                       SHintState());
  }
}

void CRedundantHintManagerMP1::Update(float dt, const CStateManager& mgr) {
  mNextHintIdx = -1;
  for (int i = 0; i < mHintStates.size(); ++i) {
    SHintState& state = mHintStates[i];
    const rstl::vector< CRedundantHintMP1 >& hints =
        gpUniverseInfo->GetRedundantHintSet().GetHints();
    switch (state.mState) {
    case kHS_Zero:
    case kHS_Delayed:
      break;
    case kHS_Waiting: {
      const float textTime = hints[i].GetTextTime();
      if (i == kThermalVisorHint && !GameLogicMP1(mgr).GetPlayerState()->HasPowerUp(
                                        CPlayerStateMP1::kIT_ThermalVisor)) {
        break;
      }
      state.mTime -= dt;
      if (mOnHold) {
        state.mTime = CMath::NeonMax(state.mTime, kEpsilon);
      }
      if (state.mTime <= 0.0f) {
        state.mState = kHS_Displaying;
        state.mTime = textTime;
      }
      break;
    }
    case kHS_Displaying:
      if (mNextHintIdx == -1) {
        mNextHintIdx = i;
      }
      break;
    }
  }

  if (mNextHintIdx == -1) {
    return;
  }
  SHintState& state = mHintStates[mNextHintIdx];
  const CRedundantHintMP1& hint = gpUniverseInfo->GetRedundantHintSet().GetHints()[mNextHintIdx];
  if (mOnHold) {
    state.mTime = rstl::max_val(state.mTime - dt, hint.GetTextTime());
  } else {
    state.mTime = CMath::NeonMax(state.mTime - dt, 0.0f);
  }
  if (state.mTime == 0.0f && state.mDismissedTime > 0.0f) {
    state.mDismissedTime -= dt;
    if (state.mDismissedTime <= 0.0f) {
      state.mTime = hint.GetNormalTime();
      state.mDismissedTime = kDismissedTime;
    }
  }
  if (state.mTime < hint.GetTextTime()) {
    const rstl::vector< CRedundantHintBeaconMP1 >& beacons = hint.GetBeacons();
    for (int i = 0; i < beacons.size(); ++i) {
      const CRedundantHintBeaconMP1& beacon = beacons[i];
      const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
      if (beacon.GetWorldAssetId() == logic.GetWorld()->GetWorldAssetId() &&
          beacon.GetAreaAssetId() == logic.GetCurrentAreaAssetId()) {
        state.mTime = hint.GetNormalTime();
        state.mDismissedTime = kDismissedTime;
        return;
      }
    }
  }
}

void CRedundantHintManagerMP1::IncrementHint(const rstl::string& name) {
  const int idx = GetHintIndex(name);
  if (idx == -1) {
    return;
  }
  const CRedundantHintMP1& hint = gpUniverseInfo->GetRedundantHintSet().GetHints()[idx];
  SHintState& state = mHintStates[idx];
  if (state.mState == kHS_Zero) {
    state.mState = kHS_Waiting;
    state.mTime = hint.GetImmediateTime();
  } else if (state.mState != kHS_Waiting) {
    return;
  }
  if (name == rstl::string_l(kPlasmaBeam2HintName)) {
    const CRedundantHintMP1& hint2 =
        gpUniverseInfo->GetRedundantHintSet().GetHints()[kPlasmaBeam2Hint];
    state.mTime = rstl::min_val(hint2.GetImmediateTime(), state.mTime);
  }
}

int CRedundantHintManagerMP1::GetHintIndex(const rstl::string& name) {
  const rstl::vector< CRedundantHintMP1 >& hints = gpUniverseInfo->GetRedundantHintSet().GetHints();
  for (int i = 0; i < hints.size(); ++i) {
    if (hints[i].GetName() == name) {
      return i == kPlasmaBeam2Hint ? kPlasmaBeamHint : i;
    }
  }
  return -1;
}

void CRedundantHintManagerMP1::DecrementHint(const rstl::string& name) {
  const int idx = GetHintIndex(name);
  if (idx == -1) {
    return;
  }
  if (idx == mNextHintIdx) {
    for (SHintState& state : mHintStates) {
      state.mTime += 60.0f;
    }
  }
  mHintStates[idx].mState = kHS_Delayed;
}

void CRedundantHintManagerMP1::ActivateHint(const rstl::string& name) {
  const int idx = name.empty() ? mNextHintIdx : GetHintIndex(name);
  if (idx == -1) {
    return;
  }
  SHintState& state = mHintStates[idx];
  if (state.mState == kHS_Displaying) {
    state.mTime = gpUniverseInfo->GetRedundantHintSet().GetHints()[idx].GetTextTime();
  }
}

const CRedundantHintManagerMP1::SHintState*
CRedundantHintManagerMP1::GetHighestPriorityActiveHint() const {
  if (!gpGameState->GetGameOptions().GetIsRedundantHintSystem() || mNextHintIdx == -1) {
    return nullptr;
  }
  const CRedundantHintMP1& hint = gpUniverseInfo->GetRedundantHintSet().GetHints()[mNextHintIdx];
  const SHintState& state = mHintStates[mNextHintIdx];
  if (state.mTime >= hint.GetTextTime()) {
    return nullptr;
  }
  return state.mTime >= kSecondsPerHintString && state.mDismissedTime > 0.0f ? nullptr : &state;
}

int CRedundantHintManagerMP1::GetHighestPriorityActiveHintIndex() const {
  return gpGameState->GetGameOptions().GetIsRedundantHintSystem() ? mNextHintIdx : -1;
}

void CRedundantHintManagerMP1::TriggeredHighestPriorityActiveHint() {
  if (mNextHintIdx == -1) {
    return;
  }
  SHintState& state = mHintStates[mNextHintIdx];
  const CRedundantHintMP1& hint = gpUniverseInfo->GetRedundantHintSet().GetHints()[mNextHintIdx];
  if (state.mTime < hint.GetTextTime()) {
    state.mTime = hint.GetNormalTime();
    state.mDismissedTime = kDismissedTime;
  }
}

const CFactoryFnReturn FRedundantHintSetFactoryMP1(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                   IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(static_cast< IAllocator::EHint >(
      CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  CFormDescriptor form(in);
  CRedundantHintSetMP1* hints = NEW CRedundantHintSetMP1(in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CRedundantHintSetMP1 >(hints));
}

extern const SFactoryDefinition FRedundantHintSetFactoryMP1Def;
const SFactoryDefinition FRedundantHintSetFactoryMP1Def = {&FRedundantHintSetFactoryMP1, 0, 'LUHR'};
