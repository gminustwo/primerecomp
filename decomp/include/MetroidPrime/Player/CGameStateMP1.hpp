#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/Player/CGameOptionsMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Player/CRedundantHintManagerMP1.hpp"
#include "MetroidPrime/Player/CSystemStateMP1.hpp"
#include "MetroidPrime/Player/CWorldStateMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameState;
class CInputStream;
class COutputStream;

class CGameStateMP1 {
public:
  enum EDifficulty { kD_Casual, kD_Normal, kD_Hard, kD_Max };

  CGameStateMP1();
  CGameStateMP1(CInputStream& in, uint version);
  void ResetFromStream(CInputStream& in, uint version);
  void InitializeWithUniverseInfo(const CGameState& state);
  void PutTo(COutputStream& out) const;
  void StreamInSystemState(CInputStream& in, uint version);
  void StreamOutSystemState(COutputStream& out) const;
  void StreamInStateForGameCompletion(CInputStream& in);
  void StreamOutStateForGameCompletion(COutputStream& out) const;
  void CopyInSystemStateFrontEndSettings(const CSystemStateMP1& state);

  void SetCurrentWorldId(CObjectId world);
  CWorldStateMP1& StateForWorld(CObjectId world);
  CWorldStateMP1& CurrentWorldState();
  const CWorldStateMP1& GetCurrentWorldState() const;
  rstl::single_ptr< CPlayerStateMP1 >& PlayerState();
  const rstl::single_ptr< CPlayerStateMP1 >& GetPlayerState() const;
  void SetGameCompleted(bool completed);
  float GetDamageMultiplier() const;
  float GetWeaponMultiplier() const;
  bool IsIntroLevel() const;

  inline const CObjectId& GetCurrentWorldId() const { return mCurrentWorldId; }
  inline CSystemStateMP1& SystemState() { return mSystemState; }
  inline const CSystemStateMP1& GetSystemState() const { return mSystemState; }
  inline CGameOptionsMP1& GameOptions() { return mGameOptions; }
  inline const CGameOptionsMP1& GetGameOptions() const { return mGameOptions; }
  inline CRedundantHintManagerMP1& RedundantHintManager() { return mRedundantHintManager; }
  inline EDifficulty GetDifficulty() const { return mDifficulty; }
  inline void SetDifficulty(EDifficulty difficulty) { mDifficulty = difficulty; }
  inline bool GetGameCompleted() const { return mGameCompleted; }
  inline int GetCompletedItemPercentage() const { return mCompletedItemPercentage; }
  inline int GetCompletedEnergyTanks() const { return mCompletedEnergyTanks; }
  inline uint GetCompletedDifficulties() const { // a bit for each; the name is a guess
    return mCompleted[kD_Casual] | mCompleted[kD_Normal] << 1 | mCompleted[kD_Hard] << 2;
  }
  inline bool GetInitPowerupsAtFirstSpawn() const { return mInitPowerupsAtFirstSpawn; }
  inline void SetInitPowerupsAtFirstSpawn(bool init) { mInitPowerupsAtFirstSpawn = init; }

private:
  friend struct SGameStateMP1Check;

  CObjectId mCurrentWorldId;
  rstl::vector< CWorldStateMP1 > mWorldStates;
  rstl::single_ptr< CPlayerStateMP1 > mPlayerState;
  CSystemStateMP1 mSystemState;
  CGameOptionsMP1 mGameOptions;
  CRedundantHintManagerMP1 mRedundantHintManager;
  EDifficulty mDifficulty;
  rstl::reserved_vector< bool, kD_Max > mCompleted; // by difficulty
  int x2c4_;
  int mCompletedItemPercentage; // when the game was completed, like the next one
  int mCompletedEnergyTanks;
  bool mGameCompleted : 1;
  bool mInitPowerupsAtFirstSpawn : 1;
};
CHECK_SIZEOF(CGameStateMP1, 0x2d8);

extern CGameStateMP1* gpGameState;
