#pragma once

#include "MetroidPrime/ScriptLoader/SLdrProjectileInaccuracyCone.hpp"
#include "MetroidPrime/Typedefs/ProjectileInaccuracy/IProjectileInaccuracy.hpp"

class CCreatureProjectileLauncherGOC;
class CEntityGOC;

class CProjectileInaccuracyCone : public IProjectileInaccuracy {
public:
  CProjectileInaccuracyCone(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProjectileInaccuracyCone() override;

  TYPEDEF_CLASS(ProjectileInaccuracyCone);

  void Initialize(const CStateManager& mgr, TUniqueId launcher) override;
  bool AdjustProjectile(CStateManager& mgr, const CVector3f& up, const CVector3f& origin, float gravity,
                        CVector3f& velocity, CVector3f& target) override;
  void Reset(CStateManager& mgr) override;
  void ResetAccuracyBoost() override;
  void SetAimBias(uint bias) override;

  const CCreatureProjectileLauncherGOC* GetOwnerGOC(const CStateManager& mgr) const;
  const CEntityGOC* GetEntityGOC(const CStateManager& mgr) const;

private:
  const SLdrProjectileInaccuracyCone& GetData() const {
    return static_cast< const SLdrProjectileInaccuracyCone& >(*mProperties);
  }

  TUniqueId mLauncherId;
};
CHECK_SIZEOF(CProjectileInaccuracyCone, 0x20);
