#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileInaccuracyFlat.hpp"
#include "MetroidPrime/Typedefs/ProjectileInaccuracy/IProjectileInaccuracy.hpp"
#include "rstl/optional_object.hpp"

class CCreatureProjectileLauncherGOC;
class CEntityGOC;
class CCreatureTargetingGOC;
class CLineOfSightGOC;

class CProjectileInaccuracyFlat : public IProjectileInaccuracy {
public:
  CProjectileInaccuracyFlat(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProjectileInaccuracyFlat() override;

  TYPEDEF_CLASS(ProjectileInaccuracyFlat);

  void Initialize(const CStateManager& mgr, TUniqueId launcher) override;
  bool AdjustProjectile(CStateManager& mgr, const CVector3f& up, const CVector3f& origin, float gravity,
                        CVector3f& velocity, CVector3f& target) override;
  void Reset(CStateManager& mgr) override;
  void ResetAccuracyBoost() override;
  void SetAimBias(uint bias) override;

  static const uint kNoBias = 0xffffffff;

  const CCreatureProjectileLauncherGOC* GetOwnerGOC(const CStateManager& mgr) const;
  const CEntityGOC* GetEntityGOC(const CStateManager& mgr) const;
  const CCreatureTargetingGOC* GetCreatureTargetingGOC(const CStateManager& mgr) const;
  const CLineOfSightGOC* GetLineOfSightGOC(const CStateManager& mgr) const;
  bool IsEntityOnScreenAndVisible(CStateManager& mgr) const;

  // The game has these two in AdjustProjectile; the names are guesses.
  inline bool MissFirstShot(CStateManager& mgr, const CVector3f& origin, float gravity, CVector3f& velocity,
                            CVector3f& target) const;
  inline bool Miss(CStateManager& mgr, const CVector3f& origin, float gravity, CVector3f& velocity, CVector3f& target);

private:
  const SLdrProjectileInaccuracyFlat& GetData() const {
    return static_cast< const SLdrProjectileInaccuracyFlat& >(*mProperties);
  }

  TUniqueId mLauncherId;
  rstl::optional_object< CVector3f > mLastTargetPosition;
  int mShots;
  uint mAimBias;
  float mStillTargetFactor;
};
CHECK_SIZEOF(CProjectileInaccuracyFlat, 0x38);
