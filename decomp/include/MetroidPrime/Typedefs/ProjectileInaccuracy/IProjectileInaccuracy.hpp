#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileInaccuracy.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CStateManager;
class CVector3f;

// How the shots of a creature miss.
class IProjectileInaccuracy : public ITypedefInterface {
public:
  IProjectileInaccuracy(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IProjectileInaccuracy() override;

  TYPEDEF_INTERFACE(ProjectileInaccuracy);

  virtual void Initialize(const CStateManager& mgr, TUniqueId launcher) = 0;
  // Moves the target and the velocity that would hit it. Returns whether it did.
  virtual bool AdjustProjectile(CStateManager& mgr, const CVector3f& up, const CVector3f& origin, float gravity,
                                CVector3f& velocity, CVector3f& target) = 0;
  virtual void Reset(CStateManager& mgr) = 0;
  virtual void ResetAccuracyBoost() = 0;
  virtual void SetAimBias(uint bias) = 0; // to one side, for the next shot
};
CHECK_SIZEOF(IProjectileInaccuracy, 0x18);
