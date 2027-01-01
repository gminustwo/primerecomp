#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/CUniverseStateManager.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameInstanceState;
class CGameOptions;
class CPlayerState;
namespace NExtendedGameState {
class CDataModelDictionary;
}
struct SAreaInfoContext;
struct SSaveInfo;

// What the settings of the machine's user remember. The name of the field is a guess.
class CSystemState {
public:
  CSystemState();
  CSystemState(CInputBitStream& in, uint version);

  void PutTo(COutputBitStream& out) const;
  int GetCurrentSaveGameSlot() const;
  void SetCurrentSaveGameSlot(int slot);

private:
  int mCurrentSaveGameSlot;
};

// What one of the games adds to the state.
class IExtendedGameState {
public:
  virtual inline ~IExtendedGameState() {}
  virtual void ResetFromStream(CInputStream& in, uint version) = 0;
  virtual void PutTo(COutputBitStream& out) const = 0;
  virtual void StreamInSystemState(CInputStream& in, uint version) = 0;
  virtual void StreamOutSystemState(COutputStream& out) const = 0;
  virtual bool GetGameCompleted() const = 0;
  virtual uint GetDefaultDifficulty() const = 0;
  virtual void StreamInStateForGameCompletion(CInputStream& in) = 0;
  virtual void StreamOutStateForGameCompletion(COutputStream& out) const = 0;
  virtual const NExtendedGameState::CDataModelDictionary& GetDataModelDictionary() const = 0;
};

// The running game, as it is saved. The names of the fields are guesses.
class CGameState {
public:
  // Where a game starts. The names of the fields are guesses.
  struct SInitialState {
    SInitialState(const CObjectId& area);
    SInitialState(const CObjectId& area, const SSaveInfo& save);
    SInitialState(CInputStream& in, uint version);

    void PutTo(COutputStream& out) const;

    CObjectId mAreaAssetId;
    int mSaveId; // -1 without a save
  };

  enum EReturnTrueIfAreaInvalid { kRTIAI_No, kRTIAI_Yes };
  enum EForcePreserveData { kFPD_No, kFPD_Yes };

  CGameState(const rstl::ncrc_ptr< CUniverseInfo >& info, const SInitialState& initialState);
  CGameState(CInputBitStream& in, const rstl::ncrc_ptr< CUniverseInfo >& info, uint version,
             const rstl::ncrc_ptr< CGameOptions >& options);
  ~CGameState();

  static rstl::auto_ptr< CGameState > StreamNewGameState(CInputStream& in, const rstl::ncrc_ptr< CUniverseInfo >& info,
                                                         uint version,
                                                         const rstl::ncrc_ptr< CGameOptions >& options);
  static rstl::auto_ptr< CGameState > CreateNewGameState(const rstl::ncrc_ptr< CUniverseInfo >& info,
                                                         const SInitialState& initialState);
  static rstl::auto_ptr< CGameState > ResetGameState(const CGameState& state, const SInitialState& initialState,
                                                     EForcePreserveData preserve);

  inline const SInitialState& GetInitialState() const { return mInitialState; }
  inline const CGuid& GetCurrentAreaId() const { return mCurrentAreaId; }
  inline const rstl::ncrc_ptr< CUniverseInfo >& GetUniverseInfo() const { return mUniverseState.GetUniverseInfo(); }
  inline const CUniverseStateManager& GetUniverseState() const { return mUniverseState; }
  inline CUniverseStateManager& UniverseState() { return mUniverseState; }
  inline CGameOptions* GameOptions() const { return mGameOptions.get(); }
  inline rstl::ncrc_ptr< CGameOptions >& GameOptionsPtr() { return mGameOptions; } // the name is a guess
  inline const CObjectId& GetCurrentAreaAssetId() const { return mCurrentAreaId; }
  inline const CFourCC& GetGameType() const { return mGameType; }
  inline const CObjectId& GetSavePointId() const { return mSavePointId; }
  inline void SetSavePointId(const CObjectId& id) { mSavePointId = id; }
  inline bool IsAutoSaveDisabled() const { return xffb48_; } // the name is a guess
  inline CGameInstanceState* GameInstanceState() const { return mGameInstanceState.get(); }
  inline CSystemState& SystemState() { return mSystemState; }
  inline const CSystemState& GetSystemState() const { return mSystemState; }
  inline uint GetDifficulty() const { return mGameProgress; } // the extended state gives the default one
  inline void SetDifficulty(uint difficulty) { mGameProgress = difficulty; }
  inline const IExtendedGameState* GetExtendedState() const { return mExtendedState.get(); }
  // The names of these are guesses.
  inline IExtendedGameState* ExtendedState() { return mExtendedState.get(); }
  inline rstl::reserved_vector< uchar, 0xffa81 >& QuickLoadBuffer() { return mQuickLoadBuffer; }
  inline uint& QuickLoadVersion() { return mQuickLoadVersion; }
  inline const rstl::ncrc_ptr< CGameOptions >& GetGameOptionsPtr() const { return mGameOptions; }
  inline const rstl::vector< CGuid >& GetSkippableCinematics() const { return mSkippableCinematics; }
  inline void SetSkippableCinematics(const rstl::vector< CGuid >& cinematics) { mSkippableCinematics = cinematics; }

  CPlayerState& PlayerState();
  void ConstructAreaStatesIfRequired(const SAreaInfoContext& context);
  const CPlayerState& GetPlayerState() const;
  const rstl::string& GetSavePointName() const;
  void SetSavePointName(const rstl::string& name);
  void PreSave(const CObjectId& savePoint);
  void InitQuickLoadBuffer();
  void ResetWithQuickLoadBuffer();
  void InitializeFromStream(CInputBitStream& in, uint version);
  void PutTo(COutputBitStream& out) const;
  void ResetGameInstanceState();
  void StreamInSystemState(CInputStream& in, uint version);
  void StreamOutSystemState(COutputStream& out) const;
  void CopyOutSystemStateFrontEndSettings(CSystemState& state) const;
  void SetDesiredAreaId(const CObjectId& area);
  void ComputeGameProgress();
  void SetTotalPlayTime(double seconds);
  inline double GetTotalPlayTime() const { return mTotalPlayTime; } // the name is a guess
  const CFourCC& GetGameMode4CC() const;
  bool IsInFrontEndArea(EReturnTrueIfAreaInvalid invalid) const;
  bool WasLoadedFromSaveFile() const;
  void SetSaveSlot(int slot);
  bool IsCinematicSkippable(const CGuid& cinematic) const;
  void SetCinematicSkippable(const CGuid& cinematic, bool skippable);
  void SetInitialState(const SInitialState& initialState);
  static void SetCinematicForceSkippableOverride(bool skippable);
  static void ContinueWithNewInitialState(CGameState& state, const SInitialState& initialState);

private:
  static bool mCinematicForceSkippableOverride;
  static const int skQuickLoadSize = 0xffa81;

  rstl::reserved_vector< uchar, skQuickLoadSize > mQuickLoadBuffer; // as it was saved last
  uint mQuickLoadVersion;
  SInitialState mInitialState;
  CObjectId mCurrentAreaId;
  CFourCC mGameType; // of the current area
  CObjectId mSavePointId;
  rstl::string mSavePointName;
  rstl::single_ptr< CGameInstanceState > mGameInstanceState;
  CUniverseStateManager mUniverseState;
  rstl::single_ptr< CPlayerState > mPlayerState;
  double mTotalPlayTime; // in seconds
  uint mGameProgress;
  CSystemState mSystemState;
  rstl::ncrc_ptr< CGameOptions > mGameOptions;
  rstl::vector< CGuid > mSkippableCinematics;
  rstl::auto_ptr< IExtendedGameState > mExtendedState;
  bool xffb48_;

  friend struct SGameStateLayout;
};
bool operator==(const CGameState::SInitialState& a, const CGameState::SInitialState& b); // whatever their saves
bool operator!=(const CGameState::SInitialState& a, const CGameState::SInitialState& b);

struct SGameStateLayout {
  CHECK_OFFSETOF(CGameState, mInitialState, 0xffa8c);
  CHECK_OFFSETOF(CGameState, mGameInstanceState, 0xffae0);
  CHECK_OFFSETOF(CGameState, mPlayerState, 0xffb00);
  CHECK_OFFSETOF(CGameState, mGameOptions, 0xffb18);
};
CHECK_SIZEOF(CGameState, 0xffb50);
