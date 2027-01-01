#include "MetroidPrime/Player/CPlayerStateMP1.hpp"

#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"
#include "Reprimed.hpp"

bool is_valid_scan_type(uint type);

// In a header in the game: the scan functions have copies of their own.
inline bool CObjectId::operator<(const CObjectId& other) const { return CGuid::operator<(other); }

// Spelled out so that the checker knows their parameters.
typedef rstl::vector< CPlayerStateMP1::TScanTime >::iterator TScanTimeIt;
template void rstl::sort(TScanTimeIt, TScanTimeIt, const CPlayerStateMP1::TScanInfoPairCompare&);
template void rstl::__insertion_sort(TScanTimeIt, TScanTimeIt,
                                     const CPlayerStateMP1::TScanInfoPairCompare&);
template void rstl::__sort3(CPlayerStateMP1::TScanTime&, CPlayerStateMP1::TScanTime&,
                            CPlayerStateMP1::TScanTime&,
                            const CPlayerStateMP1::TScanInfoPairCompare&);

static const int kPowerUpMax[CPlayerStateMP1::kIT_Max] = {
    1, 1, 1, 1,  250, 1, 1, 8, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 14, 1,   0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};
PORT_TABLE(item_most, kPowerUpMax)
static const int kMissileCosts[] = {5, 10, 10, 10, 1};
static const float kComboAmmoPeriods[] = {0.2f, 0.1f, 0.2f, 0.2f, 1.f};
static const char* const kVisorNames[] = {"CombatVisor", "XRayVisor", "ScanVisor", "ThermalVisor"};

static const float kEnergyTankCapacity = 100.f;
static const float kBaseHealthCapacity = 99.f;
static const float kMaxVisorTransitionFactor = 0.2f;
static const float kEpsilon = 1.1920929e-07f;

CPlayerStateMP1::CPowerUp::CPowerUp(int amount, int capacity)
: mAmount(amount), mCapacity(capacity) {}

CPlayerStateMP1::CPowerUp::CPowerUp(CInputStream& in) {
  mAmount = in.ReadInt32();
  mCapacity = in.ReadInt32();
}

void CPlayerStateMP1::CPowerUp::PutTo(COutputStream& out) const {
  out.WriteInt32(mAmount);
  out.WriteInt32(mCapacity);
}

CPlayerStateMP1::CPlayerStateMP1()
: mAlive(true)
, mFiringComboBeam(false)
, mFusion(false)
, mEnabledItems(0)
, mCurrentBeam(kBI_Power)
, mHealth(kBaseHealthCapacity, 50.f)
, mCurrentVisor(kPV_Combat)
, mTransitioningVisor(kPV_Combat)
, mVisorTransitionFactor(kMaxVisorTransitionFactor)
, mCurrentSuit(kPS_Power)
, mScanCompletionRateFirst(0)
, mScanCompletionRateSecond(0)
, mStaticInterference(5) {
  for (int i = 0; i < kIT_Max; ++i) {
    mPowerUps.push_back(CPowerUp(0, 0));
  }
}

CPlayerStateMP1::CPlayerStateMP1(CInputStream& in, uint version)
: mAlive(true)
, mFiringComboBeam(false)
, mFusion(false)
, mEnabledItems(0)
, mCurrentBeam(kBI_Power)
, mHealth(kBaseHealthCapacity, 50.f)
, mCurrentVisor(kPV_Combat)
, mTransitioningVisor(kPV_Combat)
, mVisorTransitionFactor(kMaxVisorTransitionFactor)
, mCurrentSuit(kPS_Power)
, mScanCompletionRateFirst(0)
, mScanCompletionRateSecond(0)
, mStaticInterference(5) {
  ResetFromStream(in, version);
}

// Saves hold no amounts for kIT_HealthRefill. The version isn't used.
void CPlayerStateMP1::ResetFromStream(CInputStream& in, uint version) {
  mAlive = true;
  mFiringComboBeam = false;
  mFusion = false;
  mCurrentVisor = kPV_Combat;
  mTransitioningVisor = kPV_Combat;
  mVisorTransitionFactor = kMaxVisorTransitionFactor;
  mEnabledItems = in.ReadUint32();
  mHealth = CHealthInfoMP1(in);
  mCurrentBeam = EBeamId(in.ReadInt32());
  mCurrentSuit = EPlayerSuit(in.ReadInt32());

  mPowerUps.clear();
  for (int i = 0; i < kIT_Max; ++i) {
    if (kPowerUpMax[i] == 0) {
      mPowerUps.push_back(CPowerUp(0, 0));
    } else {
      const int amount = in.ReadInt32();
      const int capacity = in.ReadInt32();
      mPowerUps.push_back(CPowerUp(amount, capacity));
    }
  }

  const int scanCount = in.ReadInt32();
  mScanTimes.clear();
  mScanTimes.reserve(scanCount);
  for (int i = 0; i < scanCount; ++i) {
    const CObjectId scan(in);
    const float fraction = in.ReadBool() ? 1.f : 0.f;
    mScanTimes.push_back(TScanTime(scan, fraction));
  }
  mScanCompletionRateFirst = in.ReadInt32();
  mScanCompletionRateSecond = in.ReadInt32();
}

void CPlayerStateMP1::PutTo(COutputStream& out) const {
  out.WriteUint32(mEnabledItems);
  mHealth.PutTo(out);
  out.WriteInt32(mCurrentBeam);
  out.WriteInt32(mCurrentSuit);
  for (int i = 0; i < kIT_Max; ++i) {
    if (kPowerUpMax[i] != 0) {
      out.WriteInt32(mPowerUps[i].mAmount);
      out.WriteInt32(mPowerUps[i].mCapacity);
    }
  }

  out.WriteInt32(mScanTimes.size());
  for (auto it = mScanTimes.begin(); it != mScanTimes.end(); ++it) {
    it->first.PutTo(out);
    out.WriteBool(it->second >= 1.f);
  }
  out.WriteInt32(mScanCompletionRateFirst);
  out.WriteInt32(mScanCompletionRateSecond);
}

int CPlayerStateMP1::GetItemMax(EItemType type) { return kPowerUpMax[type]; }

void CPlayerStateMP1::SetPowerUp(EItemType type, int capacity) {
  mPowerUps[type].mCapacity = 0;
  AddPowerUp(type, capacity);
}

void CPlayerStateMP1::AddPowerUp(EItemType type, int capacity) {
  if (type < 0 || type > kIT_Max - 1) {
    return;
  }

  CPowerUp& pup = mPowerUps[uint(type)];
  pup.mCapacity = CMath::Clamp(0, pup.mCapacity + capacity, kPowerUpMax[uint(type)]);
  pup.mAmount = pup.mAmount < pup.mCapacity ? pup.mAmount : pup.mCapacity;
  if (type >= kIT_PowerSuit && type <= kIT_PhazonSuit) {
    if (HasPowerUp(kIT_PhazonSuit)) {
      mCurrentSuit = kPS_Phazon;
    } else if (HasPowerUp(kIT_GravitySuit)) {
      mCurrentSuit = kPS_Gravity;
    } else if (HasPowerUp(kIT_VariaSuit)) {
      mCurrentSuit = kPS_Varia;
    } else {
      mCurrentSuit = kPS_Power;
    }
  }
}

bool CPlayerStateMP1::HasPowerUp(EItemType type) const {
  if (type < 0 || type > kIT_Max - 1) {
    return false;
  }
  return mPowerUps[uint(type)].mCapacity > 0;
}

float CPlayerStateMP1::GetMaxHealth() const {
  return float(mPowerUps[kIT_EnergyTanks].mAmount) * kEnergyTankCapacity + kBaseHealthCapacity;
}

void CPlayerStateMP1::SetPickup(EItemType type, int amount) {
  mPowerUps[type].mAmount = 0;
  IncrPickUp(type, amount);
}

void CPlayerStateMP1::IncrPickUp(EItemType type, int amount) {
  if (type < 0 || type > kIT_Max - 1 || amount < 0) {
    return;
  }

  switch (type) {
  case kIT_Missiles:
  case kIT_PowerBombs:
  case kIT_ChargeBeam:
  case kIT_SpaceJumpBoots:
  case kIT_EnergyTanks:
  case kIT_Truth:
  case kIT_Strength:
  case kIT_Elder:
  case kIT_Wild:
  case kIT_Lifegiver:
  case kIT_Warrior:
  case kIT_Chozo:
  case kIT_Nature:
  case kIT_Sun:
  case kIT_World:
  case kIT_Spirit:
  case kIT_Newborn:
    mPowerUps[uint(type)].Add(amount);
    break;
  case kIT_HealthRefill: {
    const float health = mHealth.GetHP() + float(amount);
    const float maxHealth = GetMaxHealth();
    if (health > maxHealth) {
      mHealth.SetHP(maxHealth);
    } else {
      mHealth.SetHP(health);
    }
    break;
  }
  default:
    break;
  }

  // A new energy tank refills them all.
  if (type == kIT_EnergyTanks) {
    IncrPickUp(kIT_HealthRefill, 9999);
  }
}

void CPlayerStateMP1::DecrPickUp(EItemType type, int amount) {
  if (type < 0 || type > kIT_Max - 1) {
    return;
  }

  switch (type) {
  case kIT_Missiles:
  case kIT_PowerBombs:
  case kIT_Flamethrower:
    mPowerUps[uint(type)].Dec(amount);
    break;
  default:
    break;
  }
}

int CPlayerStateMP1::GetItemAmount(EItemType type) const {
  if (type < 0 || type > kIT_Max - 1) {
    return 0;
  }

  switch (type) {
  case kIT_Missiles:
  case kIT_PowerBombs:
  case kIT_Flamethrower:
  case kIT_SpaceJumpBoots:
  case kIT_EnergyTanks:
  case kIT_Truth:
  case kIT_Strength:
  case kIT_Elder:
  case kIT_Wild:
  case kIT_Lifegiver:
  case kIT_Warrior:
  case kIT_Chozo:
  case kIT_Nature:
  case kIT_Sun:
  case kIT_World:
  case kIT_Spirit:
  case kIT_Newborn:
    return mPowerUps[uint(type)].mAmount;
  default:
    return 0;
  }
}

int CPlayerStateMP1::GetItemCapacity(EItemType type) const {
  if (type < 0 || type > kIT_Max - 1) {
    return 0;
  }
  return mPowerUps[uint(type)].mCapacity;
}

int CPlayerStateMP1::GetPowerUp(EItemType type) {
  if (type < 0 || type > kIT_Max - 1) {
    return 0;
  }
  return mPowerUps[uint(type)].mCapacity;
}

// One bit for each of the first 32 items.
uint CPlayerStateMP1::ListPowerUps() const {
  uint items = 0;
  for (int i = 0; i < 32; ++i) {
    items |= uint(HasPowerUp(EItemType(i))) << i;
  }
  return items;
}

void CPlayerStateMP1::EnableItem(EItemType type) {
  if (HasPowerUp(type)) {
    mEnabledItems |= 1 << uint(type);
  }
}

void CPlayerStateMP1::DisableItem(EItemType type) {
  if (HasPowerUp(type)) {
    mEnabledItems &= ~(1 << uint(type));
  }
}

bool CPlayerStateMP1::ItemEnabled(EItemType type) const {
  if (HasPowerUp(type)) {
    return (mEnabledItems & (1 << uint(type))) != 0;
  }
  return false;
}

// The GameCube game always goes back to the Combat Visor, with a factor of 0.
void CPlayerStateMP1::ResetVisor(EPlayerVisorMP1 visor) {
  mCurrentVisor = visor;
  mTransitioningVisor = visor;
  mVisorTransitionFactor = kMaxVisorTransitionFactor;
}

void CPlayerStateMP1::StartTransitionToVisor(CStateManager& mgr, EPlayerVisorMP1 visor) {
  const EPlayerVisorMP1 previous = mTransitioningVisor;
  if (previous == visor) {
    return;
  }
  mTransitioningVisor = visor;
  mVisorTransitionStarted.Send(mgr, previous, visor);
}

void CPlayerStateMP1::UpdateVisorTransition(CStateManager& mgr, float dt) {
  if (!GetIsVisorTransitioning()) {
    return;
  }

  if (mCurrentVisor == mTransitioningVisor) {
    const float factor = mVisorTransitionFactor + dt;
    mVisorTransitionFactor = CMath::NeonMin(factor, kMaxVisorTransitionFactor);
  } else {
    mVisorTransitionFactor -= dt;
    if (mVisorTransitionFactor < 0.f) {
      const EPlayerVisorMP1 visor = mTransitioningVisor;
      mCurrentVisor = visor;
      mActiveVisorChanged.Send(mgr, visor);
      mVisorTransitionFactor = __builtin_fminf(__builtin_fabsf(mVisorTransitionFactor),
                                               kMaxVisorTransitionFactor - kEpsilon);
    }
  }
}

bool CPlayerStateMP1::GetIsVisorTransitioning() const {
  return mCurrentVisor != mTransitioningVisor || mVisorTransitionFactor < kMaxVisorTransitionFactor;
}

float CPlayerStateMP1::GetVisorTransitionFactor() const {
  return mVisorTransitionFactor / kMaxVisorTransitionFactor;
}

float CPlayerStateMP1::GetVisorTransitionTimeLeft() const {
  if (mCurrentVisor == mTransitioningVisor) {
    return kMaxVisorTransitionFactor - mVisorTransitionFactor;
  }
  return mVisorTransitionFactor + kMaxVisorTransitionFactor;
}

const char* CPlayerStateMP1::GetVisorDebugName(EPlayerVisorMP1 visor) { return kVisorNames[visor]; }

bool CPlayerStateMP1::HasVisor(EPlayerVisorMP1 visor) const {
  switch (visor) {
  case kPV_Combat:
    return true;
  case kPV_XRay:
    return Capacity(kIT_XRayVisor) > 0;
  case kPV_Scan:
    return Capacity(kIT_ScanVisor) > 0;
  case kPV_Thermal:
    return Capacity(kIT_ThermalVisor) > 0;
  default:
    return false;
  }
}

bool is_valid_scan_type(uint type) { return type >= 1 && type <= 4; }

rstl::pair< int, int > CPlayerStateMP1::CalculateScanPair() const {
  int done = 0;
  int total = 0;
  const CUniverseInfoMP1::TScanInfos& infos = gpUniverseInfo->GetScanInfos();
  for (int i = 0; i < infos.size(); ++i) {
    if (!is_valid_scan_type(infos[i].second)) {
      continue;
    }
    ++total;
    const auto time = rstl::binary_find(mScanTimes.begin(), mScanTimes.end(), infos[i].first,
                                        TScanInfoPairCompare());
    if (time != mScanTimes.end() && time->second == 1.f) {
      ++done;
    }
  }
  return rstl::pair< int, int >(done, total);
}

bool CPlayerStateMP1::IsValidScan(CObjectId scan) const {
  const CUniverseInfoMP1::TScanInfos& infos = gpUniverseInfo->GetScanInfos();
  const auto info =
      rstl::binary_find(infos.begin(), infos.end(), scan, TScanInfoPairCompare());
  return info != infos.end() && is_valid_scan_type(info->second);
}

// Room is made first, twice as much until it is enough.
static inline void AddScanTime(rstl::vector< CPlayerStateMP1::TScanTime >& times, CObjectId scan) {
  const ulong needed = times.size() + 1ul;
  if (needed > ulong(times.capacity())) {
    ulong room = times.capacity() == 0 ? 1 : times.capacity() * 2;
    while (room < needed) {
      room *= 2;
    }
    times.reserve(room);
  }
  times.push_back(CPlayerStateMP1::TScanTime(scan, 0.f));
  rstl::sort(times.begin(), times.end(), CPlayerStateMP1::TScanInfoPairCompare());
}

// A scan nobody asked for before is added, even here.
float CPlayerStateMP1::GetScanFraction(CObjectId scan) const {
  rstl::vector< TScanTime >& times = const_cast< CPlayerStateMP1* >(this)->mScanTimes;
  auto time = rstl::binary_find(times.begin(), times.end(), scan, TScanInfoPairCompare());
  if (time == times.end()) {
    AddScanTime(times, scan);
    return rstl::binary_find(times.begin(), times.end(), scan, TScanInfoPairCompare())->second;
  }
  return time->second;
}

void CPlayerStateMP1::SetScanFraction(CObjectId scan, float fraction) {
  auto time =
      rstl::binary_find(mScanTimes.begin(), mScanTimes.end(), scan, TScanInfoPairCompare());
  if (time == mScanTimes.end()) {
    AddScanTime(mScanTimes, scan);
    rstl::binary_find(mScanTimes.begin(), mScanTimes.end(), scan, TScanInfoPairCompare())->second =
        fraction;
    return;
  }
  time->second = fraction;
}

void CPlayerStateMP1::Kill(CStateManager& mgr) {
  if (mAlive) {
    mDeath.Send(mgr);
  }
  mAlive = false;
}

float CPlayerStateMP1::GetBaseHealthCapacity() { return kBaseHealthCapacity; }

float CPlayerStateMP1::GetEnergyTankCapacity() { return kEnergyTankCapacity; }

void CPlayerStateMP1::UpdateStaticInterference(CStateManager& mgr, const float& dt) {
  mStaticInterference.Update(mgr, dt);
}

CPlayerStateMP1::EPlayerVisorMP1 CPlayerStateMP1::GetActiveVisor(const CStateManager& mgr) const {
  if (TCastToPtr< CFirstPersonCameraMP1 >(GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr))) {
    return mCurrentVisor;
  }
  return kPV_Combat;
}

bool CPlayerStateMP1::CanVisorSeeFog(const CStateManager& mgr) const {
  const EPlayerVisorMP1 visor = GetActiveVisor(mgr);
  return visor == kPV_Combat || visor == kPV_Scan;
}

CPlayerStateMP1::EPlayerSuit CPlayerStateMP1::GetRenderSuit() const { return mCurrentSuit; }

// Remastered never shows the Fusion Suit: the code around it is still there, the models are not.
bool CPlayerStateMP1::IsRenderFusionSuit() const { return false; }

// Which of Samus's models to show: the Gravity Suit has one more, with the Grapple Beam.
int CPlayerStateMP1::GetSamusSuitMPT() const {
  switch (mCurrentSuit) {
  case kPS_Power:
    return 0;
  case kPS_Gravity:
    return Capacity(kIT_GrappleBeam) > 0 ? 3 : 2;
  case kPS_Varia:
    return 1;
  case kPS_Phazon:
    return 4;
  default:
    return -1;
  }
}

int CPlayerStateMP1::GetSamusBeamMPT() const {
  switch (mCurrentBeam) {
  case kBI_Power:
  case kBI_Ice:
  case kBI_Wave:
  case kBI_Plasma:
  case kBI_Phazon:
    return mCurrentBeam;
  default:
    return -1;
  }
}

int CPlayerStateMP1::GetMaxNumPercentageItems() const { return 99; }

int CPlayerStateMP1::GetCurrNumPercentageItems() const {
  const int powerBombs = Capacity(kIT_PowerBombs);
  return Capacity(kIT_IceBeam) + Capacity(kIT_WaveBeam) +
         (powerBombs > 3 ? powerBombs - 3 : powerBombs) + Capacity(kIT_PlasmaBeam) +
         Capacity(kIT_Missiles) / 5 + Capacity(kIT_MorphBallBombs) + Capacity(kIT_Flamethrower) +
         Capacity(kIT_ThermalVisor) + Capacity(kIT_ChargeBeam) + Capacity(kIT_SuperMissile) +
         Capacity(kIT_GrappleBeam) + Capacity(kIT_XRayVisor) + Capacity(kIT_IceSpreader) +
         Capacity(kIT_SpaceJumpBoots) + Capacity(kIT_MorphBall) + Capacity(kIT_BoostBall) +
         Capacity(kIT_SpiderBall) + Capacity(kIT_GravitySuit) + Capacity(kIT_VariaSuit) +
         Capacity(kIT_EnergyTanks) + Capacity(kIT_Truth) + Capacity(kIT_Strength) +
         Capacity(kIT_Elder) + Capacity(kIT_Wild) + Capacity(kIT_Lifegiver) +
         Capacity(kIT_Warrior) + Capacity(kIT_Chozo) + Capacity(kIT_Nature) + Capacity(kIT_Sun) +
         Capacity(kIT_World) + Capacity(kIT_Spirit) + Capacity(kIT_Newborn) +
         Capacity(kIT_Wavebuster);
}

int CPlayerStateMP1::GetCurrItemPercentage() const {
  return GetCurrNumPercentageItems() * 100 / GetMaxNumPercentageItems();
}

int CPlayerStateMP1::GetMaxNumCriticalItems() const { return 63; }

// Of the missiles and energy tanks only as many as the game can be finished with.
int CPlayerStateMP1::GetCurrNumCriticalItems() const {
  const int missiles = Capacity(kIT_Missiles) / 5;
  const int energyTanks = Capacity(kIT_EnergyTanks);
  return Capacity(kIT_IceBeam) + Capacity(kIT_WaveBeam) + Capacity(kIT_PlasmaBeam) +
         Capacity(kIT_MorphBallBombs) + (Capacity(kIT_PowerBombs) > 0 ? 1 : 0) +
         Capacity(kIT_ThermalVisor) + Capacity(kIT_ChargeBeam) + Capacity(kIT_SuperMissile) +
         Capacity(kIT_GrappleBeam) + Capacity(kIT_XRayVisor) + Capacity(kIT_SpaceJumpBoots) +
         Capacity(kIT_MorphBall) + Capacity(kIT_BoostBall) + Capacity(kIT_SpiderBall) +
         Capacity(kIT_GravitySuit) + Capacity(kIT_VariaSuit) + Capacity(kIT_Truth) +
         Capacity(kIT_Strength) + Capacity(kIT_Elder) + Capacity(kIT_Wild) +
         Capacity(kIT_Lifegiver) + Capacity(kIT_Warrior) + Capacity(kIT_Chozo) +
         Capacity(kIT_Nature) + Capacity(kIT_Sun) + Capacity(kIT_World) + Capacity(kIT_Spirit) +
         Capacity(kIT_Newborn) + (missiles < 25 ? missiles : 25) +
         (energyTanks < 10 ? energyTanks : 10);
}

int CPlayerStateMP1::GetCurrCriticalItemPercentage() const {
  return GetCurrNumCriticalItems() * 100 / GetMaxNumCriticalItems();
}

void CPlayerStateMP1::GiveAllPowerUps(CStateManager& mgr) {
  for (int i = 0; i < kIT_Max; ++i) {
    const EItemType item = EItemType(i);
    switch (item) {
    case kIT_PhazonSuit:
    case kIT_HealthRefill:
      break;
    case kIT_ChargeBeam: {
      CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
      if (logic.PlayerState()->GetItemCapacity(item) == 0) {
        logic.PlayerState()->AddPowerUp(item, 1);
        logic.PlayerState()->IncrPickUp(item, 1);
      }
      break;
    }
    case kIT_EnergyTanks: {
      const int missing = kPowerUpMax[i] - mPowerUps[i].mCapacity;
      AddPowerUp(item, missing > 0 ? missing : 0);
      const int used = kPowerUpMax[i] - mPowerUps[i].mAmount;
      IncrPickUp(item, used > 0 ? used : 0);
      break;
    }
    default: {
      AddPowerUp(item, kPowerUpMax[i]);
      const int used = kPowerUpMax[i] - mPowerUps[i].mAmount;
      IncrPickUp(item, used > 0 ? used : 0);
      break;
    }
    }
  }
}

int CPlayerStateMP1::GetComboMinimumFuelAmount() const { return kMissileCosts[mCurrentBeam]; }

float CPlayerStateMP1::GetComboMissileUsagePerSecond() const {
  return kComboAmmoPeriods[mCurrentBeam];
}

// The entries after the Phazon Suit's can't be reached: the functions below give the empty name.
static const CStringHashedCase kSuitNamePower = string_hashed_case_l("Power");
static const CStringHashedCase kSuitNameGravity = string_hashed_case_l("Gravity");
static const CStringHashedCase kSuitNameVaria = string_hashed_case_l("Varia");
static const CStringHashedCase kSuitNamePhazon = string_hashed_case_l("Phazon");
static const CStringHashedCase kSuitNameFusion = string_hashed_case_l("Fusion");
static const CStringHashedCase kSuitNameEmpty = string_hashed_case_l("EmptySuit");
static const CStringHashedCase kSuitNameFusionGravity = string_hashed_case_l("Fusion_Gravity");
static const CStringHashedCase kSuitNameFusionVaria = string_hashed_case_l("Fusion_Varia");
static const CStringHashedCase kSuitNameFusionPhazon = string_hashed_case_l("Fusion_Phazon");
static const CStringHashedCase kNoSuitName = string_hashed_case_l("");
static const CStringHashedCase kTransitionSuitNamePower = string_hashed_case_l("PowerSuit");
static const CStringHashedCase kTransitionSuitNameGravity = string_hashed_case_l("GravitySuit");
static const CStringHashedCase kTransitionSuitNameVaria = string_hashed_case_l("VariaSuit");
static const CStringHashedCase kTransitionSuitNamePhazon = string_hashed_case_l("PhazonSuit");
static const CStringHashedCase kTransitionSuitNameFusion = string_hashed_case_l("FusionSuit");
static const CStringHashedCase kTransitionSuitNameEmpty = string_hashed_case_l("EmptySuit");
static const CStringHashedCase kTransitionSuitNameFusionGravity = string_hashed_case_l("Fusion_Gravity");
static const CStringHashedCase kTransitionSuitNameFusionVaria = string_hashed_case_l("Fusion_Varia");
static const CStringHashedCase kTransitionSuitNameFusionPhazon = string_hashed_case_l("Fusion_Phazon");
static const CStringHashedCase* const kSuitNames[] = {
    &kSuitNamePower,
    &kSuitNameGravity,
    &kSuitNameVaria,
    &kSuitNamePhazon,
    &kSuitNameFusion,
    &kSuitNameEmpty,
    &kSuitNameFusionGravity,
    &kSuitNameFusionVaria,
    &kSuitNameFusionPhazon,
};
static const CStringHashedCase* const kTransitionSuitNames[] = {
    &kTransitionSuitNamePower,
    &kTransitionSuitNameGravity,
    &kTransitionSuitNameVaria,
    &kTransitionSuitNamePhazon,
    &kTransitionSuitNameFusion,
    &kTransitionSuitNameEmpty,
    &kTransitionSuitNameFusionGravity,
    &kTransitionSuitNameFusionVaria,
    &kTransitionSuitNameFusionPhazon,
};

const CStringHashedCase& CPlayerStateMP1::GetSuitTypeNameFromEnum(EPlayerSuit suit) {
  return uint(suit) <= kPS_Phazon ? *kSuitNames[suit] : kNoSuitName;
}

const CStringHashedCase& CPlayerStateMP1::GetTransitionSuitTypeNameFromEnum(EPlayerSuit suit) {
  return uint(suit) <= kPS_Phazon ? *kTransitionSuitNames[suit] : kNoSuitName;
}

rstl::single_ptr< ISlot > CPlayerStateMP1::ConnectVisorTransitionStartedCallback(
    TFunctorR< void, CStateManager&, const EPlayerVisorMP1, const EPlayerVisorMP1 > callback) {
  return mVisorTransitionStarted.Connect(callback);
}

rstl::single_ptr< ISlot > CPlayerStateMP1::ConnectActiveVisorChangedCallback(
    TFunctorR< void, CStateManager&, const EPlayerVisorMP1 > callback) {
  return mActiveVisorChanged.Connect(callback);
}

rstl::single_ptr< ISlot >
CPlayerStateMP1::ConnectDeathCallback(TFunctorR< void, CStateManager& > callback) {
  return mDeath.Connect(callback);
}
