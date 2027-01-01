#include "MetroidPrime/Player/CGameStateMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/Tweaks/CTweakGameMP1.hpp"
#include "rstl/algorithm.hpp"
#include "Reprimed.hpp"

struct SGameStateMP1Check {
  CHECK_OFFSETOF(CGameStateMP1, mPlayerState, 0x20);
  CHECK_OFFSETOF(CGameStateMP1, mGameOptions, 0x40);
  CHECK_OFFSETOF(CGameStateMP1, mRedundantHintManager, 0x2a0);
  CHECK_OFFSETOF(CGameStateMP1, mCompleted, 0x2bc);
  CHECK_OFFSETOF(CGameStateMP1, mCompletedEnergyTanks, 0x2cc);
};

static const CObjectId skIntroWorld(CGuid("4b5e8635-0f43-4ffb-9427-2e62186e517d"));

// Of the items in the gallery that say what was completed. The names are guesses.
static const NGalleryItemsMP1::EGalleryItemsMP1 kGI_HardModeCompleted =
    NGalleryItemsMP1::EGalleryItemsMP1(28);
static const NGalleryItemsMP1::EGalleryItemsMP1 kGI_MetroidPrimeCompleted =
    NGalleryItemsMP1::EGalleryItemsMP1(60);

CSystemStateMP1::CSystemStateMP1()
: mAutoMapperPaneMode(kAMPM_Both)
, mNumFreezeInstructionsFirstPerson(0)
, mNumFreezeInstructionsMorphBall(0)
, mNumPowerBombPickupMessages(0)
, mPercentSlideShowScans(0)
, mMetroidPrimeCompleted(false)
, mHardModeCompleted(false)
, mAllPickupsFound(false) {}

CSystemStateMP1::CSystemStateMP1(CInputStream& in)
: mAutoMapperPaneMode(EAutoMapperPaneMode(in.ReadInt32()))
, mNumFreezeInstructionsFirstPerson(in.ReadInt32())
, mNumFreezeInstructionsMorphBall(in.ReadInt32())
, mNumPowerBombPickupMessages(in.ReadInt32())
, mPercentSlideShowScans(in.ReadInt32())
, mMetroidPrimeCompleted(in.ReadBool())
, mHardModeCompleted(in.ReadBool())
, mAllPickupsFound(in.ReadBool()) {}

void CSystemStateMP1::PutTo(COutputStream& out) const {
  out.WriteInt32(mAutoMapperPaneMode);
  out.WriteInt32(mNumFreezeInstructionsFirstPerson);
  out.WriteInt32(mNumFreezeInstructionsMorphBall);
  out.WriteInt32(mNumPowerBombPickupMessages);
  out.WriteInt32(mPercentSlideShowScans);
  out.WriteBool(mMetroidPrimeCompleted);
  out.WriteBool(mHardModeCompleted);
  out.WriteBool(mAllPickupsFound);
}

bool CSystemStateMP1::AreFreezeInstructionsStillEnabledFirstPerson() const {
  return uint(mNumFreezeInstructionsFirstPerson) < 3u;
}

void CSystemStateMP1::IncNumFreezeInstructionsPrintedFirstPerson() {
  mNumFreezeInstructionsFirstPerson = rstl::min_val(mNumFreezeInstructionsFirstPerson + 1, 3);
}

bool CSystemStateMP1::AreFreezeInstructionsStillEnabledMorphBall() const {
  return uint(mNumFreezeInstructionsMorphBall) < 3u;
}

void CSystemStateMP1::IncNumFreezeInstructionsPrintedMorphBall() {
  mNumFreezeInstructionsMorphBall = rstl::min_val(mNumFreezeInstructionsMorphBall + 1, 3);
}

bool CSystemStateMP1::ArePowerBombPickupMessagesStillEnabled() const {
  return uint(mNumPowerBombPickupMessages) < 1u;
}

void CSystemStateMP1::IncNumPowerBombPickupMessages() {
  mNumPowerBombPickupMessages = rstl::min_val(mNumPowerBombPickupMessages + 1, 1);
}

int CSystemStateMP1::GetPercentSlideShowScans() const { return mPercentSlideShowScans; }

void CSystemStateMP1::SetPercentSlideShowScans(int percent) { mPercentSlideShowScans = percent; }

bool CSystemStateMP1::IsMetroidPrimeCompleted() const {
  return gpGameState->GetGameOptions().IsGalleryItemSelectable(kGI_MetroidPrimeCompleted);
}

bool CSystemStateMP1::IsHardModeCompleted() const {
  return gpGameState->GetGameOptions().IsGalleryItemSelectable(kGI_HardModeCompleted);
}

void CSystemStateMP1::SetIsMetroidPrimeCompleted(bool completed) {
  mMetroidPrimeCompleted = completed;
}

void CSystemStateMP1::SetIsHardModeCompleted(bool completed) { mHardModeCompleted = completed; }

void CSystemStateMP1::SetIsAllPickupsFound(bool found) { mAllPickupsFound = found; }

void CSystemStateMP1::SetAutoMapperPaneMode(EAutoMapperPaneMode mode) {
  mAutoMapperPaneMode = mode;
}

CWorldStateMP1::CWorldStateMP1(CObjectId world)
: mWorldAssetId(world)
, mCurrentArea(CObjectId::Invalid())
, mMailbox(rstl::make_ncrc_ptr< CScriptMailboxMP1 >())
, mMapWorldInfo(rstl::make_ncrc_ptr< CMapWorldInfoMP1 >())
, mDesiredAreaAssetId(gkInvalidAssetId) {}

CWorldStateMP1::CWorldStateMP1(CInputStream& in, uint version)
: mWorldAssetId(in)
, mCurrentArea(CObjectId::Invalid())
, mDesiredAreaAssetId(gkInvalidAssetId) {
  mCurrentArea = CObjectId(in);
  mMailbox = rstl::make_ncrc_ptr< CScriptMailboxMP1 >(in, version);
  mMapWorldInfo = rstl::make_ncrc_ptr< CMapWorldInfoMP1 >(in);
}

void CWorldStateMP1::PutTo(COutputStream& out) const {
  mWorldAssetId.PutTo(out);
  mCurrentArea.PutTo(out);
  mMailbox->PutTo(out);
  mMapWorldInfo->PutTo(out);
}

CObjectId CWorldStateMP1::GetWorldAssetId() const { return mWorldAssetId; }

rstl::ncrc_ptr< CScriptMailboxMP1 >& CWorldStateMP1::Mailbox() { return mMailbox; }

rstl::ncrc_ptr< CMapWorldInfoMP1 >& CWorldStateMP1::MapWorldInfo() { return mMapWorldInfo; }

rstl::rc_ptr< CScriptMailboxMP1 > CWorldStateMP1::GetMailbox() const { return mMailbox; }

rstl::rc_ptr< CMapWorldInfoMP1 > CWorldStateMP1::GetMapWorldInfo() const { return mMapWorldInfo; }

CObjectId CWorldStateMP1::GetCurrentArea() const { return mCurrentArea; }

void CWorldStateMP1::SetCurrentArea(CObjectId area) {
#ifdef REPRIMED
  reprimed_current_area(this, &area);
#endif
  mCurrentArea = area;
}

CObjectId CWorldStateMP1::GetDesiredAreaAssetId() const { return mDesiredAreaAssetId; }

void CWorldStateMP1::SetDesiredAreaAssetId(CObjectId area) { mDesiredAreaAssetId = area; }

CGameStateMP1::CGameStateMP1()
: mCurrentWorldId(gkInvalidAssetId)
, mPlayerState(NEW CPlayerStateMP1())
, mDifficulty(kD_Normal)
, mCompleted(kD_Max, false)
, x2c4_(0)
, mCompletedItemPercentage(0)
, mCompletedEnergyTanks(0)
, mGameCompleted(false)
, mInitPowerupsAtFirstSpawn(true) {}

CGameStateMP1::CGameStateMP1(CInputStream& in, uint version)
: mCurrentWorldId(gkInvalidAssetId)
, mDifficulty(kD_Normal)
, mCompleted(kD_Max, false)
, x2c4_(0)
, mCompletedItemPercentage(0)
, mCompletedEnergyTanks(0)
, mGameCompleted(false)
, mInitPowerupsAtFirstSpawn(false) {
  ResetFromStream(in, version);
}

void CGameStateMP1::ResetFromStream(CInputStream& in, uint version) {
  x2c4_ = 0;
  if (version < 28) {
    mGameCompleted = false;
  }
  mInitPowerupsAtFirstSpawn = in.ReadBool();
  mCurrentWorldId = CObjectId(in);
  if (mPlayerState.get() != nullptr) {
    mPlayerState->ResetFromStream(in, version);
  } else {
    mPlayerState.reset(NEW CPlayerStateMP1(in, version));
  }
  mGameOptions = CGameOptionsMP1(in, version);
  mRedundantHintManager = CRedundantHintManagerMP1(in);
  mDifficulty = EDifficulty(in.ReadInt32());
  mCompleted = rstl::reserved_vector< bool, kD_Max >(in);
  if (version >= 28) {
    mCompletedItemPercentage = in.ReadInt32();
    mCompletedEnergyTanks = in.ReadInt32();
    mGameCompleted = in.ReadBool();
  }
  mWorldStates.clear();
  const int count = in.ReadInt32();
  mWorldStates.reserve(ulong(long(count)));
  for (int i = 0; i < count; ++i) {
    mWorldStates.push_back(CWorldStateMP1(in, version));
  }
}

void CGameStateMP1::InitializeWithUniverseInfo(const CGameState& state) {
  mRedundantHintManager.InitializeHintStates();
  if (const CAreaInfo* area = state.GetUniverseInfo()->GetAreaInfo(state.GetCurrentAreaId())) {
    gpGameState->SetCurrentWorldId(area->GetWorldId());
  }
}

void CGameStateMP1::SetCurrentWorldId(CObjectId world) {
  StateForWorld(world);
  mCurrentWorldId = world;
}

void CGameStateMP1::PutTo(COutputStream& out) const {
  out.WriteBool(mInitPowerupsAtFirstSpawn);
  mCurrentWorldId.PutTo(out);
  mPlayerState->PutTo(out);
  mGameOptions.PutTo(out);
  mRedundantHintManager.PutTo(out);
  out.WriteInt32(mDifficulty);
  mCompleted.PutTo(out);
  out.WriteInt32(mCompletedItemPercentage);
  out.WriteInt32(mCompletedEnergyTanks);
  out.WriteBool(mGameCompleted);
  mWorldStates.PutTo(out);
}

void CGameStateMP1::StreamInSystemState(CInputStream& in, uint version) {
  mSystemState = CSystemStateMP1(in);
}

void CGameStateMP1::StreamOutSystemState(COutputStream& out) const { mSystemState.PutTo(out); }

void CGameStateMP1::StreamInStateForGameCompletion(CInputStream& in) {
  mPlayerState->ScanTimes().clear();
  mPlayerState->ScanTimes().push_back(in, rstl::false_type());
  mPlayerState->SetScanCompletionRateFirst(in.ReadInt32());
  mPlayerState->SetScanCompletionRateSecond(in.ReadInt32());
  mDifficulty = EDifficulty(in.ReadInt32());
  mCompleted.clear();
  mCompleted.push_back(in);
  mGameCompleted = in.ReadBool();
  mCompletedItemPercentage = in.ReadInt32();
  mCompletedEnergyTanks = in.ReadInt32();
}

void CGameStateMP1::StreamOutStateForGameCompletion(COutputStream& out) const {
  const rstl::vector< CPlayerStateMP1::TScanTime >& scanTimes = mPlayerState->GetScanTimes();
  out.WriteInt32(scanTimes.size());
  for (const CPlayerStateMP1::TScanTime& time : scanTimes) {
    time.first.PutTo(out);
    out.WriteReal32(time.second);
  }
  out.WriteInt32(mPlayerState->GetScanCompletionRateFirst());
  out.WriteInt32(mPlayerState->GetScanCompletionRateSecond());
  out.WriteInt32(mDifficulty);
  mCompleted.PutTo(out);
  out.WriteBool(mGameCompleted);
  out.WriteInt32(mCompletedItemPercentage);
  out.WriteInt32(mCompletedEnergyTanks);
}

void CGameStateMP1::CopyInSystemStateFrontEndSettings(const CSystemStateMP1& state) {
  mSystemState.SetPercentSlideShowScans(state.GetPercentSlideShowScans());
  mSystemState.SetIsAllPickupsFound(state.IsAllPickupsFound());
  mSystemState.SetIsMetroidPrimeCompleted(state.IsMetroidPrimeCompleted());
  mSystemState.SetIsHardModeCompleted(state.IsHardModeCompleted());
}

CWorldStateMP1& CGameStateMP1::StateForWorld(CObjectId world) {
  for (CWorldStateMP1& state : mWorldStates) {
    if (state.GetWorldAssetId() == world) {
      return state;
    }
  }
  mWorldStates.reserve(ulong(long(mWorldStates.size() + 1)));
  mWorldStates.push_back(CWorldStateMP1(world));
  return mWorldStates.back();
}

CWorldStateMP1& CGameStateMP1::CurrentWorldState() { return StateForWorld(mCurrentWorldId); }

const CWorldStateMP1& CGameStateMP1::GetCurrentWorldState() const {
  return const_cast< CGameStateMP1* >(this)->StateForWorld(mCurrentWorldId);
}

rstl::single_ptr< CPlayerStateMP1 >& CGameStateMP1::PlayerState() { return mPlayerState; }

const rstl::single_ptr< CPlayerStateMP1 >& CGameStateMP1::GetPlayerState() const {
  return mPlayerState;
}

void CGameStateMP1::SetGameCompleted(bool completed) {
  mGameCompleted = completed;
  if (completed) {
    mCompleted[mDifficulty] = true;
    mCompletedItemPercentage = mPlayerState->GetCurrItemPercentage();
    mCompletedEnergyTanks = mPlayerState->GetItemCapacity(CPlayerStateMP1::kIT_EnergyTanks);
  } else {
    mCompletedItemPercentage = 0;
    mCompletedEnergyTanks = 0;
  }
}

float CGameStateMP1::GetDamageMultiplier() const {
  switch (mDifficulty) {
  case kD_Casual:
    return gpTweakGame->GetCasualModeDamageMultiplier();
  case kD_Hard:
    return gpTweakGame->GetHardModeDamageMultiplier();
  default:
    return 1.0f;
  }
}

float CGameStateMP1::GetWeaponMultiplier() const {
  switch (mDifficulty) {
  case kD_Casual:
    return gpTweakGame->GetCasualModeWeaponMultiplier();
  case kD_Hard:
    return gpTweakGame->GetHardModeWeaponMultiplier();
  default:
    return 1.0f;
  }
}

bool CGameStateMP1::IsIntroLevel() const { return mCurrentWorldId == skIntroWorld; }
