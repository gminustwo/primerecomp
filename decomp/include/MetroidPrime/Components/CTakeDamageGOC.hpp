#pragma once

#include "MetroidPrime/CContactManager.hpp"
#include "MetroidPrime/CDamageOverTime.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CChainLightningGOC;
class CDamageDescriptor;
class CDamageInfo;
class CDamageResult;
struct SLdrDamageInfoPayload;
struct SLdrHealPayload;
namespace NDamageUtil {
struct SDamageParameters;
}

class CTakeDamageGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CTakeDamageGOC);

  // What another component does with an object's damage.
  class ITakeDamageHook {
  public:
    virtual ~ITakeDamageHook() {}
    virtual void ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                             CDamageResult& result) = 0;
    virtual void Heal(CStateManager& mgr, int amount) = 0;
    virtual void DeflectDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info) = 0;
    virtual bool IsHurtBy(const CStateManager& mgr, const CDamageDescriptor& damage) const = 0;
    virtual bool CanReflect(const CStateManager& mgr, const CDamageDescriptor& damage) const = 0;
    virtual int GetRemainingHP(const CStateManager& mgr) const = 0;
    virtual int GetMaxHP(const CStateManager& mgr) const = 0;
    virtual bool IsAlive(const CStateManager& mgr) const = 0;
  };

  CTakeDamageGOC(SGOComponentInfo& info);
  ~CTakeDamageGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ApplyKillDamage(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ApplyDamage(CStateManager& mgr, const CScriptMsg& msg, const SLdrDamageInfoPayload& payload);
  void OnAction_Heal(CStateManager& mgr, const CScriptMsg& msg, const SLdrHealPayload& payload);

  void Think(CStateManager& mgr, float dt);
  void ConnectDamageHook(ITakeDamageHook& hook);
  typedef TFunctorR< void, CStateManager&, const TUniqueId, const CDamageInfo&, const CDamageResult& > TDamagedCallback;
  void ConnectDamaged(const TDamagedCallback& callback);
  inline CContactManager& ContactManager() { return mContactManager; } // the name is a guess
  inline void DisconnectDamageHook() { mDamageHook = nullptr; } // the name is a guess
  int GetRemainingHP(const CStateManager& mgr) const;
  int GetMaxHP(const CStateManager& mgr) const;
  bool IsAlive(const CStateManager& mgr) const;
  void AddDamageOverTime(const CStateManager& mgr, const NDamageUtil::CDamageOverTime& damage);
  // Whether there is none to refresh.
  bool RefreshDamageOverTime(TUniqueId originator,
                             const rstl::optional_object< NDamageUtil::CDamageOverTime >& damage);

  void ApplyDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info,
                   CDamageResult& result);
  void NotifyDamaged(CStateManager& mgr, TUniqueId originator, const CDamageInfo& info, const CDamageResult& result);
  CContactResult ProcessContact(CStateManager& mgr, const CContactResult& mine, const CContactResult& other);
  void ApplyKillDamage(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, CDamageResult& result);
  bool HasDamageResponse(const CStateManager& mgr, const CDamageDescriptor& damage) const;
  bool IsHurtBy(const CStateManager& mgr, const CDamageDescriptor& damage) const;

private:
  void CacheComponents();
  CChainLightningGOC* GetChainLightningGOC(const CStateManager& mgr) const;

  TFrameSignal::slot mThinkSlot;
  ITakeDamageHook* mDamageHook;
  rstl::vector< TDamagedCallback > mDamagedCallbacks;
  CContactManager mContactManager;
  rstl::vector< NDamageUtil::CDamageOverTime > mDamageOverTime;
  rstl::vector< TUniqueId > mDamageResponders;
  TUniqueId mChainLightningId;
};
CHECK_SIZEOF(CTakeDamageGOC, 0x100);
