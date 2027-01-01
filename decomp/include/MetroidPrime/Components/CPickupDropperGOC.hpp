#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Typedefs/PickupSelector/IPickupSelector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/pair.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
class CAnimUserNotify;
class CTransform4f;

class CPickupDropperGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPickupDropperGOC);

  CPickupDropperGOC(SGOComponentInfo& info);
  ~CPickupDropperGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_ChangeTossState(CStateManager& mgr, const CScriptMsg& msg,
                                const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DEPRECATEDRequestPickup(CStateManager& mgr, const CScriptMsg& msg,
                                        const SLdrDataEnumValueActionPayload& payload);
  void OnAction_RequestPickupWithSelector(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueuePickup(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);

  void HandleOwnerDead(CStateManager& mgr);

  void HandleOwnerDying(CStateManager& mgr);

  void HandleAcquirePickups(CStateManager& mgr, const CAnimUserNotify& notify);

  void AddAnimationUserEventHandlers(CStateManager& mgr);

  void RequestPickup(CStateManager& mgr, const CTransform4f& xf, const CDataEnumValue& pickup);

  bool ShouldOverwriteQueue(const CStateManager& mgr);

  void DropQueuedPickups(CStateManager& mgr);

private:
  // What to drop, and who asked for it.
  rstl::reserved_vector< rstl::pair< CDataEnumValue, TUniqueId >, 5 > mQueue;
  rstl::ncrc_ptr< IPickupSelector > mSelector;
  uint mQueueFrame;
  CDataEnumValue mTossState;
};
CHECK_SIZEOF(CPickupDropperGOC, 0xc0);
