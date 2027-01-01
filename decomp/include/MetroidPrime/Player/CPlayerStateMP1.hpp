#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/Player/CStaticInterferenceMP1.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CStateManager;
class CStringHashedCase;

class CPlayerStateMP1 {
public:
  // Same order and values as the GameCube game's.
  enum EItemType {
    kIT_Invalid = -1,
    kIT_PowerBeam = 0,
    kIT_IceBeam = 1,
    kIT_WaveBeam = 2,
    kIT_PlasmaBeam = 3,
    kIT_Missiles = 4,
    kIT_ScanVisor = 5,
    kIT_MorphBallBombs = 6,
    kIT_PowerBombs = 7,
    kIT_Flamethrower = 8,
    kIT_ThermalVisor = 9,
    kIT_ChargeBeam = 10,
    kIT_SuperMissile = 11,
    kIT_GrappleBeam = 12,
    kIT_XRayVisor = 13,
    kIT_IceSpreader = 14,
    kIT_SpaceJumpBoots = 15,
    kIT_MorphBall = 16,
    kIT_CombatVisor = 17,
    kIT_BoostBall = 18,
    kIT_SpiderBall = 19,
    kIT_PowerSuit = 20,
    kIT_GravitySuit = 21,
    kIT_VariaSuit = 22,
    kIT_PhazonSuit = 23,
    kIT_EnergyTanks = 24,
    kIT_UnknownItem1 = 25,
    kIT_HealthRefill = 26,
    kIT_UnknownItem2 = 27,
    kIT_Wavebuster = 28,
    kIT_Truth = 29,
    kIT_Strength = 30,
    kIT_Elder = 31,
    kIT_Wild = 32,
    kIT_Lifegiver = 33,
    kIT_Warrior = 34,
    kIT_Chozo = 35,
    kIT_Nature = 36,
    kIT_Sun = 37,
    kIT_World = 38,
    kIT_Spirit = 39,
    kIT_Newborn = 40,
    kIT_Max
  };
  enum EPlayerVisorMP1 { kPV_Combat, kPV_XRay, kPV_Scan, kPV_Thermal };
  enum EPlayerSuit { kPS_Invalid = -1, kPS_Power, kPS_Gravity, kPS_Varia, kPS_Phazon };
  enum EBeamId { kBI_Invalid = -1, kBI_Power, kBI_Ice, kBI_Wave, kBI_Plasma, kBI_Phazon };
  enum EChargeStage { kCS_Normal, kCS_Charged };

  struct CPowerUp {
    CPowerUp(int amount, int capacity);
    CPowerUp(CInputStream& in);
    void PutTo(COutputStream& out) const;

    inline void Add(int amount) {
      const int sum = mAmount + amount;
      mAmount = sum > mCapacity ? mCapacity : sum;
    }
    inline void Dec(int amount) {
      const int left = mAmount - amount;
      mAmount = left < 0 ? 0 : left;
    }

    int mAmount;
    int mCapacity;
  };

  // By scan. The fraction is 0 or 1 in saves.
  typedef rstl::pair< CObjectId, float > TScanTime;
  struct TScanInfoPairCompare {
    template < typename T >
    inline bool operator()(const rstl::pair< CObjectId, T >& a, const CObjectId& b) const {
      return a.first < b;
    }
    template < typename T >
    inline bool operator()(const CObjectId& a, const rstl::pair< CObjectId, T >& b) const {
      return a < b.first;
    }
    template < typename T >
    inline bool operator()(const rstl::pair< CObjectId, T >& a,
                           const rstl::pair< CObjectId, T >& b) const {
      return a.first < b.first;
    }
  };

  CPlayerStateMP1();
  CPlayerStateMP1(CInputStream& in, uint version);
  void ResetFromStream(CInputStream& in, uint version);
  void PutTo(COutputStream& out) const;

  static int GetItemMax(EItemType type);
  void SetPowerUp(EItemType type, int capacity);
  void AddPowerUp(EItemType type, int capacity);
  bool HasPowerUp(EItemType type) const;
  float GetMaxHealth() const;
  inline CHealthInfoMP1& HealthInfo() { return mHealth; }
  inline const CHealthInfoMP1& GetHealthInfo() const { return mHealth; }
  void SetPickup(EItemType type, int amount);
  void IncrPickUp(EItemType type, int amount);
  void DecrPickUp(EItemType type, int amount);
  int GetItemAmount(EItemType type) const;
  int GetItemCapacity(EItemType type) const;
  int GetPowerUp(EItemType type);
  uint ListPowerUps() const;
  void GiveAllPowerUps(CStateManager& mgr);
  void EnableItem(EItemType type);
  void DisableItem(EItemType type);
  bool ItemEnabled(EItemType type) const;

  void ResetVisor(EPlayerVisorMP1 visor);
  void StartTransitionToVisor(CStateManager& mgr, EPlayerVisorMP1 visor);
  void UpdateVisorTransition(CStateManager& mgr, float dt);
  bool GetIsVisorTransitioning() const;
  float GetVisorTransitionFactor() const;
  float GetVisorTransitionTimeLeft() const;
  static const char* GetVisorDebugName(EPlayerVisorMP1 visor);
  bool HasVisor(EPlayerVisorMP1 visor) const;
  EPlayerVisorMP1 GetActiveVisor(const CStateManager& mgr) const;
  inline bool IsPlayerAlive() const { return mAlive; }
  inline bool GetIsFiringComboBeam() const { return mFiringComboBeam; }
  inline void SetIsFiringComboBeam(bool firing) { mFiringComboBeam = firing; }
  inline bool IsFusionEnabled() const { return mFusion; } // set while a pause screen is wanted
  inline void SetIsFusionEnabled(bool enabled) { mFusion = enabled; }
  inline EBeamId GetCurrentBeam() const { return mCurrentBeam; }
  inline void SetCurrentBeam(EBeamId beam) { mCurrentBeam = beam; }
  inline EPlayerVisorMP1 GetCurrentVisor() const { return mCurrentVisor; }
  inline EPlayerVisorMP1 GetTransitioningVisor() const { return mTransitioningVisor; }
  inline const rstl::vector< TScanTime >& GetScanTimes() const { return mScanTimes; }
  inline rstl::vector< TScanTime >& ScanTimes() { return mScanTimes; }
  inline int GetScanCompletionRateFirst() const { return mScanCompletionRateFirst; }
  inline int GetScanCompletionRateSecond() const { return mScanCompletionRateSecond; }
  inline void SetScanCompletionRateFirst(int rate) { mScanCompletionRateFirst = rate; }
  inline void SetScanCompletionRateSecond(int rate) { mScanCompletionRateSecond = rate; }
  bool CanVisorSeeFog(const CStateManager& mgr) const;

  // How many scans are done, and how many there are.
  rstl::pair< int, int > CalculateScanPair() const;
  bool IsValidScan(CObjectId scan) const;
  float GetScanFraction(CObjectId scan) const;
  void SetScanFraction(CObjectId scan, float fraction);

  void Kill(CStateManager& mgr);
  static float GetBaseHealthCapacity();
  static float GetEnergyTankCapacity();
  void UpdateStaticInterference(CStateManager& mgr, const float& dt);

  inline EPlayerSuit GetCurrentSuitRaw() const { return mCurrentSuit; }
  inline CStaticInterferenceMP1& StaticInterference() { return mStaticInterference; }
  inline const CStaticInterferenceMP1& GetStaticInterference() const { return mStaticInterference; }
  EPlayerSuit GetRenderSuit() const;
  bool IsRenderFusionSuit() const;
  int GetSamusSuitMPT() const;
  int GetSamusBeamMPT() const;

  int GetMaxNumPercentageItems() const;
  int GetCurrNumPercentageItems() const;
  int GetCurrItemPercentage() const;
  int GetMaxNumCriticalItems() const;
  int GetCurrNumCriticalItems() const;
  int GetCurrCriticalItemPercentage() const;

  int GetComboMinimumFuelAmount() const;
  float GetComboMissileUsagePerSecond() const;

  static const CStringHashedCase& GetSuitTypeNameFromEnum(EPlayerSuit suit);
  static const CStringHashedCase& GetTransitionSuitTypeNameFromEnum(EPlayerSuit suit);

  rstl::single_ptr< ISlot > ConnectVisorTransitionStartedCallback(
      TFunctorR< void, CStateManager&, const EPlayerVisorMP1, const EPlayerVisorMP1 > callback);
  rstl::single_ptr< ISlot > ConnectActiveVisorChangedCallback(
      TFunctorR< void, CStateManager&, const EPlayerVisorMP1 > callback);
  rstl::single_ptr< ISlot > ConnectDeathCallback(TFunctorR< void, CStateManager& > callback);

private:
  inline int Capacity(EItemType type) const { return mPowerUps[type].mCapacity; }

  bool mAlive : 1;
  bool mFiringComboBeam : 1;
  bool mFusion : 1;
  uint mEnabledItems;
  EBeamId mCurrentBeam;
  CHealthInfoMP1 mHealth;
  EPlayerVisorMP1 mCurrentVisor;
  EPlayerVisorMP1 mTransitioningVisor;
  float mVisorTransitionFactor;
  EPlayerSuit mCurrentSuit;
  rstl::reserved_vector< CPowerUp, kIT_Max > mPowerUps; // always full
  rstl::vector< TScanTime > mScanTimes;                 // in the order of their ids
  int mScanCompletionRateFirst;                         // the GameCube game's names
  int mScanCompletionRateSecond;
  CStaticInterferenceMP1 mStaticInterference;
  TSignalR< void, CStateManager&, const EPlayerVisorMP1, const EPlayerVisorMP1 >
      mVisorTransitionStarted;
  TSignalR< void, CStateManager&, const EPlayerVisorMP1 > mActiveVisorChanged;
  TSignalR< void, CStateManager& > mDeath;

  friend struct SPlayerStateLayout;
};

struct SPlayerStateLayout {
  CHECK_OFFSETOF(CPlayerStateMP1, mHealth, 0xc);
  CHECK_OFFSETOF(CPlayerStateMP1, mCurrentVisor, 0x18);
  CHECK_OFFSETOF(CPlayerStateMP1, mCurrentSuit, 0x24);
  CHECK_OFFSETOF(CPlayerStateMP1, mPowerUps, 0x28);
  CHECK_OFFSETOF(CPlayerStateMP1, mScanTimes, 0x178);
  CHECK_OFFSETOF(CPlayerStateMP1, mStaticInterference, 0x190);
  CHECK_OFFSETOF(CPlayerStateMP1, mVisorTransitionStarted, 0x1a0);
  CHECK_OFFSETOF(CPlayerStateMP1, mActiveVisorChanged, 0x1c8);
  CHECK_OFFSETOF(CPlayerStateMP1, mDeath, 0x1f0);
};
CHECK_SIZEOF(CPlayerStateMP1, 0x218);
