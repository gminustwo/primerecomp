#pragma once

#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileBounceData.hpp"
#include "types.h"

class CCollisionContact;
class CCollisionInfoList;
class CDynamicActorCollisionGOC;
class CStateManager;
class IProjectileGOC;

// Lets a projectile bounce off what it hits.
class CProjectileBouncer {
public:
  CProjectileBouncer(const SLdrProjectileBounceData& data);
  virtual ~CProjectileBouncer();

  void SetupPhysicsObject(CStateManager& mgr, IProjectileGOC& projectile);
  void ResetForGeneration();
  bool CheckForBounce(CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list) const;
  void DoBounce(CStateManager& mgr, IProjectileGOC& projectile, CDynamicActorCollisionGOC& collision,
                const CCollisionInfoList& list);

private:
  bool IsBlocked(const CCollisionContact& contact) const;

  SLdrProjectileBounceData mData;
  int mBounces;
  CUnitVector3f mNormal; // of what it hit last
};
CHECK_SIZEOF(CProjectileBouncer, 0x78);
