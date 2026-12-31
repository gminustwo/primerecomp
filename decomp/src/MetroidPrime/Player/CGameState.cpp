#include "MetroidPrime/Player/CGameState.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/CMemoryOutStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "MetroidPrime/CAreaPakManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CSaveGameManager.hpp"
#include "MetroidPrime/NMultiGameSetupManager.hpp"
#include "MetroidPrime/Player/CGameOptions.hpp"
#include "MetroidPrime/SAreaInfoContext.hpp"

bool CGameState::mCinematicForceSkippableOverride;

static inline CGameInstanceState* BuildInstanceState(CFourCC game) {
  const rstl::auto_ptr< NGameInstanceState::IPlayerInstanceState > player =
      NMultiGameSetupManager::CreateNewPlayerInstanceState(game);
  return NEW CGameInstanceState(player);
}

CGameState::SInitialState::SInitialState(const CObjectId& area) : mAreaAssetId(area), mSaveId(-1) {}

CGameState::SInitialState::SInitialState(const CObjectId& area, const SSaveInfo& save)
: mAreaAssetId(area), mSaveId(save.mSlot) {}

CGameState::SInitialState::SInitialState(CInputStream& in, uint)
: mAreaAssetId(CObjectId::Invalid()), mSaveId(-1) {
  mAreaAssetId = CObjectId(in);
  // Once there were two more things that could be missing.
  if (in.ReadBool()) {
    in.SkipAhead(in.ReadUint32());
  }
  if (in.ReadBool()) {
    in.SkipAhead(in.ReadUint32());
  }
}

void CGameState::SInitialState::PutTo(COutputStream& out) const {
  mAreaAssetId.PutTo(out);
  out.WriteBool(false);
  out.WriteBool(false);
}

bool operator==(const CGameState::SInitialState& a, const CGameState::SInitialState& b) {
  return a.mAreaAssetId == b.mAreaAssetId;
}

bool operator!=(const CGameState::SInitialState& a, const CGameState::SInitialState& b) { return !(a == b); }

CGameState::CGameState(const rstl::ncrc_ptr< CUniverseInfo >& info, const SInitialState& initialState)
: mQuickLoadBuffer(skQuickLoadSize, 0)
, mQuickLoadVersion(CSaveGameManager::GetDevVersion())
, mInitialState(initialState)
, mCurrentAreaId(initialState.mAreaAssetId)
, mGameType(gpAreaPakManager->GetGameTypeByRoom(mCurrentAreaId))
, mSavePointId(mCurrentAreaId)
, mGameInstanceState(BuildInstanceState(mGameType))
, mUniverseState(info)
, mTotalPlayTime(0.0)
, mGameProgress(0)
, mGameOptions(rstl::make_ncrc_ptr< CGameOptions >())
, mExtendedState(NMultiGameSetupManager::CreateNewExtGameState(mGameType))
, xffb48_(false) {
  mPlayerState.reset(NEW CPlayerState(*this));
  if (mExtendedState.get() != nullptr) {
    mGameProgress = mExtendedState->GetDefaultDifficulty();
  }
  InitQuickLoadBuffer();
}

void CGameState::InitQuickLoadBuffer() {
  CMemoryOutStream out(mQuickLoadBuffer.data(), skQuickLoadSize, CMemoryOutStream::kOS_NotOwned);
  COutputBitStream bits(out);
  PutTo(bits);
  mQuickLoadVersion = CSaveGameManager::GetDevVersion();
}

CGameState::CGameState(CInputBitStream& in, const rstl::ncrc_ptr< CUniverseInfo >& info, uint version,
                       const rstl::ncrc_ptr< CGameOptions >& options)
: mQuickLoadBuffer(skQuickLoadSize, 0)
, mQuickLoadVersion(CSaveGameManager::GetDevVersion())
, mInitialState(gkInvalidAssetId)
, mCurrentAreaId(gkInvalidAssetId)
, mGameType('LVNI')
, mSavePointId(gkInvalidAssetId)
, mUniverseState(info)
, mTotalPlayTime(0.0)
, mGameProgress(0)
, mGameOptions(options)
, xffb48_(false) {
  InitializeFromStream(in, version);
  mInitialState = SInitialState(mSavePointId);
  mCurrentAreaId = mSavePointId;
  mGameType = gpAreaPakManager->GetGameTypeByRoom(mCurrentAreaId);
  ResetGameInstanceState();
  InitQuickLoadBuffer();
}

void CGameState::InitializeFromStream(CInputBitStream& in, uint version) {
  in.Stream().ReadUint32(); // 'GMSV'
  mInitialState = SInitialState(in.Stream(), version);
  mCurrentAreaId = CObjectId(in.Stream());
  mGameType = CFourCC(in.Stream());
  if (mPlayerState.get() == nullptr) {
    mPlayerState.reset(NEW CPlayerState(*this, in, version));
  } else {
    mPlayerState->ResetFromStream(in, version);
  }
  mSavePointId = CObjectId(in.Stream());
  mSavePointName.FromStream(in.Stream(), rstl::string::kSF_LengthPrefixed);
  mTotalPlayTime = __builtin_bit_cast(double, in.Read64Bits());
  mGameProgress = in.Stream().ReadUint32();
  mSkippableCinematics.clear();
  const int count = in.Stream().ReadInt32();
  mSkippableCinematics.reserve(count);
  for (int i = 0; i < count; ++i) {
    mSkippableCinematics.push_back(CGuid(in.Stream()));
  }
  mUniverseState.LoadStateFromStream(in, version);
  in.Stream().ReadUint32(); // 'GMND'
  NMultiGameSetupManager::ResetExtGameStateFromStream(mGameType, mExtendedState, in.Stream(), version);
}

void CGameState::ResetGameInstanceState() {
  mGameInstanceState.reset(BuildInstanceState(mGameType));
}

CGameState::~CGameState() {}

void CGameState::PreSave(const CObjectId& savePoint) {
  if (savePoint == CObjectId::Invalid()) {
    return;
  }
  mInitialState.mSaveId = mSystemState.GetCurrentSaveGameSlot();
  mInitialState.mAreaAssetId = savePoint;
  mCurrentAreaId = savePoint;
  mSavePointId = savePoint;
  SetSavePointName(gpAreaPakManager->GetWorldNameByResourceId(savePoint));
}

void CGameState::SetSavePointName(const rstl::string& name) { mSavePointName = name; }

void CGameState::PutTo(COutputBitStream& out) const {
  out.Stream().WriteUint32('GMSV');
  mInitialState.PutTo(out.Stream());
  mCurrentAreaId.PutTo(out.Stream());
  mGameType.PutTo(out.Stream());
  if (mPlayerState.get() != nullptr) {
    mPlayerState->PutTo(out);
  }
  mSavePointId.CGuid::PutTo(out.Stream());
  mSavePointName.PutTo(out.Stream(), rstl::string::kSF_LengthPrefixed);
  out.Write64Bits(__builtin_bit_cast(ulong, mTotalPlayTime));
  out.Stream().WriteUint32(mGameProgress);
  const int count = mSkippableCinematics.size();
  out.Stream().WriteInt32(count);
  for (int i = 0; i < count; ++i) {
    const CGuid& cinematic = mSkippableCinematics[i];
    cinematic.PutTo(out.Stream());
  }
  mUniverseState.PutStateToStream(out);
  out.Stream().WriteUint32('GMND');
  if (mExtendedState.get() != nullptr) {
    mExtendedState->PutTo(out);
  }
}

void CGameState::StreamInSystemState(CInputStream& in, uint version) {
  CInputBitStream bits(in);
  mSystemState = CSystemState(bits, version);
  if (mExtendedState.get() != nullptr) {
    mExtendedState->StreamInSystemState(bits.Stream(), version);
  }
}

void CGameState::StreamOutSystemState(COutputStream& out) const {
  COutputBitStream bits(out);
  mSystemState.PutTo(bits);
  if (mExtendedState.get() != nullptr) {
    mExtendedState->StreamOutSystemState(bits.Stream());
  }
}

void CGameState::CopyOutSystemStateFrontEndSettings(CSystemState& state) const {
  state.SetCurrentSaveGameSlot(mSystemState.GetCurrentSaveGameSlot());
}

void CGameState::ConstructAreaStatesIfRequired(const SAreaInfoContext& context) {
  mUniverseState.ConstructAreaStateIfRequired(context.mArea);
}

void CGameState::SetDesiredAreaId(const CObjectId& area) { mCurrentAreaId = area; }

const rstl::string& CGameState::GetSavePointName() const { return mSavePointName; }

CPlayerState& CGameState::PlayerState() { return *mPlayerState; }

const CPlayerState& CGameState::GetPlayerState() const { return *mPlayerState; }

void CGameState::ComputeGameProgress() {}

void CGameState::SetTotalPlayTime(double seconds) {
  const double most = 359999.0; // 99:59:59
  const double least = 0.0 - seconds >= 0.0 ? 0.0 : seconds;
  mTotalPlayTime = least - most >= 0.0 ? most : least;
}

const CFourCC& CGameState::GetGameMode4CC() const {
  static const CFourCC skSingle('S', 'N', 'G', 'L');
  static const CFourCC skFrontEnd('F', 'E', 'G', 'M');
  return IsInFrontEndArea(kRTIAI_No) ? skFrontEnd : skSingle;
}

bool CGameState::IsInFrontEndArea(EReturnTrueIfAreaInvalid invalid) const {
  if (mCurrentAreaId == gkInvalidAssetId) {
    return invalid == kRTIAI_Yes;
  }
  return gpAreaPakManager->GetRoomTypeByResourceId(mCurrentAreaId) == NGameArea::kRT_Ui5;
}

bool CGameState::WasLoadedFromSaveFile() const { return mInitialState.mSaveId != -1; }

void CGameState::SetSaveSlot(int slot) {
  mInitialState.mSaveId = slot;
  mSystemState.SetCurrentSaveGameSlot(slot);
}

bool CGameState::IsCinematicSkippable(const CGuid& cinematic) const {
  if (mCinematicForceSkippableOverride) {
    return true;
  }
  for (const CGuid& id : mSkippableCinematics) {
    if (id == cinematic) {
      return true;
    }
  }
  return false;
}

void CGameState::SetCinematicSkippable(const CGuid& cinematic, bool skippable) {
  for (rstl::vector< CGuid >::iterator it = mSkippableCinematics.begin(); it != mSkippableCinematics.end(); ++it) {
    if (*it == cinematic) {
      if (!skippable) {
        mSkippableCinematics.erase(it);
      }
      return;
    }
  }
  if (skippable) {
    mSkippableCinematics.reserve_back(1);
    mSkippableCinematics.push_back(cinematic);
  }
}

void CGameState::SetCinematicForceSkippableOverride(bool skippable) { mCinematicForceSkippableOverride = skippable; }

rstl::auto_ptr< CGameState > CGameState::StreamNewGameState(CInputStream& in,
                                                            const rstl::ncrc_ptr< CUniverseInfo >& info, uint version,
                                                            const rstl::ncrc_ptr< CGameOptions >& options) {
  CInputBitStream bits(in);
  return rstl::auto_ptr< CGameState >(NEW CGameState(bits, info, version, options));
}

rstl::auto_ptr< CGameState > CGameState::CreateNewGameState(const rstl::ncrc_ptr< CUniverseInfo >& info,
                                                            const SInitialState& initialState) {
  CAudioManager::ReInit(CAudioManager::kRE_Game);
  return rstl::auto_ptr< CGameState >(NEW CGameState(info, initialState));
}

rstl::auto_ptr< CGameState > CGameState::ResetGameState(const CGameState& state, const SInitialState& initialState,
                                                        EForcePreserveData preserve) {
  rstl::auto_ptr< CGameState > result = CreateNewGameState(state.GetUniverseInfo(), initialState);
  if (preserve == kFPD_Yes || state.mGameType == result->mGameType) {
    result->mSystemState = state.mSystemState;
    result->mGameOptions = state.mGameOptions;
    result->mGameProgress = state.mGameProgress;
  }
  return result;
}

void CGameState::ContinueWithNewInitialState(CGameState& state, const SInitialState& initialState) {
  state.SetInitialState(initialState);
}

void CGameState::SetInitialState(const SInitialState& initialState) {
  mInitialState = initialState;
  mCurrentAreaId = initialState.mAreaAssetId;
}

void CGameState::ResetWithQuickLoadBuffer() {
  CMemoryInStream in(mQuickLoadBuffer.data(), skQuickLoadSize);
  CInputBitStream bits(in);
  InitializeFromStream(bits, mQuickLoadVersion);
}
