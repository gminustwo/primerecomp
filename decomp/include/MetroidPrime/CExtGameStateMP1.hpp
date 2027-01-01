#pragma once

#include "MetroidPrime/NExtendedGameState.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGameStateMP1;

// What Prime 1 adds to the running game's state. The names of the fields are guesses.
class CExtGameStateMP1 : public IExtendedGameState {
public:
  CExtGameStateMP1();
  CExtGameStateMP1(CInputBitStream& in, uint version);
  ~CExtGameStateMP1() override;
  void ResetFromStream(CInputStream& in, uint version) override;
  void PutTo(COutputBitStream& out) const override;
  void StreamInSystemState(CInputStream& in, uint version) override;
  void StreamOutSystemState(COutputStream& out) const override;
  bool GetGameCompleted() const override;
  uint GetDefaultDifficulty() const override;
  void StreamInStateForGameCompletion(CInputStream& in) override;
  void StreamOutStateForGameCompletion(COutputStream& out) const override;
  const NExtendedGameState::CDataModelDictionary& GetDataModelDictionary() const override;

  inline CGameStateMP1* GameState() const { return mGameState.get(); }

private:
  rstl::single_ptr< CGameStateMP1 > mGameState;
  NExtendedGameState::CDataModelDictionary mDataModel;
};
CHECK_SIZEOF(CExtGameStateMP1, 0x38);
