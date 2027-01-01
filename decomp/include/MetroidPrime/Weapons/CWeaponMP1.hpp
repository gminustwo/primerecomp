#pragma once

#include "Collision/CMaterialFilterMP1.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "types.h"

// Anything that does damage: the owner is who gets the blame.
class CWeaponMP1 : public CActorMP1 {
public:
  // The GameCube game's.
  enum EProjectileAttrib {
    kPA_None = 0,
    kPA_PartialCharge = (1 << 0),
    kPA_PlasmaProjectile = (1 << 1),
    kPA_Charged = (1 << 2),
    kPA_Ice = (1 << 3),
    kPA_Wave = (1 << 4),
    kPA_Plasma = (1 << 5),
    kPA_Phazon = (1 << 6),
    kPA_ComboShot = (1 << 7),
    kPA_Bombs = (1 << 8),
    kPA_PowerBombs = (1 << 9),
    kPA_BigProjectile = (1 << 10),
    kPA_ArmCannon = (1 << 11),
    kPA_BigStrike = (1 << 12),
    kPA_DamageFalloff = (1 << 13),
    kPA_StaticInterference = (1 << 14),
    kPA_PlayerUnFreeze = (1 << 15),
    kPA_ParticleOPTS = (1 << 16),
    kPA_KeepInCinematic = (1 << 17)
  };
  // By what the sizes are used for; only the last name is the game's.
  enum EWaterRippleSize {
    kWR_Power,
    kWR_Ice,
    kWR_Wave,
    kWR_Plasma,
    kWR_Missile,
    kWR_Phazon,
    kWR_Charged,
    kWR_ComboShot,
    kWR_Max
  };

  CWeaponMP1(const CStateManager& mgr, const CEntityInfoMP1& info, TUniqueId owner,
             EWeaponType type, const rstl::string& name, const CTransform4f& xf,
             const CMaterialFilterMP1& filter, const CMaterialListMP1& material,
             const CDamageInfoMP1& damage, int attribs, const CModelDataMP1& model);
  ~CWeaponMP1() override;

  void* TypesMatch(int type) const override;
  void Think(float dt, CStateManager& mgr) override;
  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;
  void Render(const CStateManager& mgr) const override;
  EWeaponCollisionResponseTypes GetCollisionResponseType(CStateManager& mgr, const CVector3f& pos,
                                                         const CVector3f& dir,
                                                         const CWeaponModeMP1& mode,
                                                         int attributes) const override;
  void FluidFXThink(EFluidState state, CScriptWaterMP1& water, CStateManager& mgr) override;
  virtual CVector3f GetVelocity() const { return CVector3f::skZeroVector; } // new

  void SetWeakenTime(float time); // how long its damage lasts, with kPA_DamageFalloff
  float GetWeaponWaterRippleSize(EWaterRippleSize size) const;

  // The names are the GameCube game's.
  inline int GetAttribField() const { return mProjectileAttribs; }
  inline bool HasAttrib(EProjectileAttrib attrib) const {
    return (mProjectileAttribs & attrib) == attrib;
  }
  inline TUniqueId GetOwnerId() const { return mOwnerId; }
  inline void SetOwnerId(TUniqueId id) { mOwnerId = id; }
  inline EWeaponType GetType() const { return mWeaponType; }
  inline CMaterialFilterMP1 GetFilter() const { return mFilter; } // a copy
  inline void SetFilter(const CMaterialFilterMP1& filter) { mFilter = filter; } // only the old one
  inline CDamageInfoMP1& OrigDamageInfo() { return mOrigDamageInfo; }
  inline CDamageInfoMP1& CurrentDamageInfo() { return mCurDamageInfo; }
  inline const CDamageInfoMP1& GetCurrentDamageInfo() const { return mCurDamageInfo; }
  inline float GetDamageDuration() const { return mDamageDuration; }
  inline float GetInterferenceDuration() const { return mInterferenceDuration; }
  inline void SetDamageDuration(float duration) {
    mProjectileAttribs |= kPA_BigStrike;
    mDamageDuration = duration;
  }
  inline void SetInterferenceDuration(float duration) {
    mProjectileAttribs |= kPA_StaticInterference;
    mInterferenceDuration = duration;
  }

protected:
  NEffectUtils::SExternalDataHelper mParticleData;
  int mProjectileAttribs; // EProjectileAttrib's
  TUniqueId mOwnerId;
  EWeaponType mWeaponType;
  CMaterialFilterMP1 mFilter;
  CIncludeExcludeCollisionFilterMP1 mCollisionFilter; // the same for the new collision
  CDamageInfoMP1 mOrigDamageInfo;
  CDamageInfoMP1 mCurDamageInfo;
  float mCurTime;
  float mDamageFalloffSpeed;
  float mDamageDuration;
  float mInterferenceDuration;

  friend struct SWeaponMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SWeaponMP1Layout {
  CHECK_OFFSETOF(CWeaponMP1, mParticleData, 0x1e8);
  CHECK_OFFSETOF(CWeaponMP1, mProjectileAttribs, 0x220);
  CHECK_OFFSETOF(CWeaponMP1, mFilter, 0x230);
  CHECK_OFFSETOF(CWeaponMP1, mCollisionFilter, 0x248);
  CHECK_OFFSETOF(CWeaponMP1, mOrigDamageInfo, 0x2d8);
  CHECK_OFFSETOF(CWeaponMP1, mCurDamageInfo, 0x308);
  CHECK_OFFSETOF(CWeaponMP1, mInterferenceDuration, 0x344);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CWeaponMP1, 0x380);
