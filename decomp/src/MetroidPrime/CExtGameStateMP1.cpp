#include "MetroidPrime/CExtGameStateMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Streams/CInputBitStream.hpp"
#include "Kyoto/Streams/COutputBitStream.hpp"
#include "MetroidPrime/CTrilogyUtilMPT.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"

// The name is a guess: the game inlines it.
static inline CGameStateMP1* ReadGameState(CInputStream& in, uint version) { return NEW CGameStateMP1(in, version); }

CExtGameStateMP1::CExtGameStateMP1() : mGameState(NEW CGameStateMP1()), mDataModel() {}

CExtGameStateMP1::CExtGameStateMP1(CInputBitStream& in, uint version)
: mGameState(ReadGameState(in.Stream(), version)), mDataModel() {
  const CGameStateMP1::EDifficulty difficulty = mGameState->GetDifficulty();
  const uint completed = mGameState->GetCompletedDifficulties();
  int percentage;
  int energyTanks;
  if (mGameState->GetGameCompleted()) {
    percentage = mGameState->GetCompletedItemPercentage();
    energyTanks = mGameState->GetCompletedEnergyTanks();
  } else {
    percentage = mGameState->IsIntroLevel() ? 0 : mGameState->GetPlayerState()->GetCurrItemPercentage();
    energyTanks = mGameState->GetPlayerState()->GetItemCapacity(CPlayerStateMP1::kIT_EnergyTanks);
  }
  CTrilogyUtilMPT::UpdateFrontEndDataEntries(
      mDataModel, CTrilogyUtilMPT::kPG_MP1, difficulty, completed, percentage, energyTanks,
      CTrilogyUtilMPT::ESamusSuit(mGameState->GetPlayerState()->GetSamusSuitMPT()));
}

void CExtGameStateMP1::ResetFromStream(CInputStream& in, uint version) {
  if (mGameState.get() != nullptr) {
    mGameState->ResetFromStream(in, version);
  } else {
    mGameState.reset(NEW CGameStateMP1(in, version));
  }
}

void CExtGameStateMP1::PutTo(COutputBitStream& out) const { mGameState->PutTo(out.Stream()); }

void CExtGameStateMP1::StreamInSystemState(CInputStream& in, uint version) {
  mGameState->StreamInSystemState(in, version);
}

void CExtGameStateMP1::StreamOutSystemState(COutputStream& out) const { mGameState->StreamOutSystemState(out); }

bool CExtGameStateMP1::GetGameCompleted() const { return mGameState->GetGameCompleted(); }

uint CExtGameStateMP1::GetDefaultDifficulty() const { return CGameStateMP1::kD_Normal; }

void CExtGameStateMP1::StreamInStateForGameCompletion(CInputStream& in) {
  mGameState->StreamInStateForGameCompletion(in);
}

void CExtGameStateMP1::StreamOutStateForGameCompletion(COutputStream& out) const {
  mGameState->StreamOutStateForGameCompletion(out);
}

CExtGameStateMP1::~CExtGameStateMP1() {}

const NExtendedGameState::CDataModelDictionary& CExtGameStateMP1::GetDataModelDictionary() const { return mDataModel; }
