#pragma once

#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCollisionLogicGOC;
class CCreatureHealthGOC;

// Hands a creature's damage to its health.
class CCreatureDamageHook : public CTakeDamageGOC::ITakeDamageHook {
public:
  typedef TFunctorR< const bool, const CDamageDescriptor& > TIsHurtByCallback;

  inline CCreatureDamageHook(CCreatureHealthGOC& health, CCollisionLogicGOC* collisionLogic)
  : mHealth(&health), mCollisionLogic(collisionLogic) {}
  ~CCreatureDamageHook() override;
  void ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                   CDamageResult& result) override;
  void Heal(CStateManager& mgr, int amount) override;
  void DeflectDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info) override;
  bool IsHurtBy(const CStateManager& mgr, const CDamageDescriptor& damage) const override;
  bool CanReflect(const CStateManager& mgr, const CDamageDescriptor& damage) const override;
  int GetRemainingHP(const CStateManager& mgr) const override;
  int GetMaxHP(const CStateManager& mgr) const override;
  bool IsAlive(const CStateManager& mgr) const override;

  void ConnectIsHurtByFunctor(const TIsHurtByCallback& callback);

private:
  CCreatureHealthGOC* mHealth;
  CCollisionLogicGOC* mCollisionLogic;
  rstl::vector< TIsHurtByCallback > mIsHurtBy;
};
CHECK_SIZEOF(CCreatureDamageHook, 0x28);
