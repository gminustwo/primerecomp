#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NTouchableTriggerUtils.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/GameTriggerLogic/IGameTriggerLogic.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class ITouchableGOC;
class CDataEnumValue;
class CTouchableTriggerGOC;

class CTriggerLogicGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CTriggerLogicGOC);

  CTriggerLogicGOC(SGOComponentInfo& info);
  ~CTriggerLogicGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryInhabitantState(CStateManager& mgr, const CScriptMsg& msg);

  void AddPossibleInhabitantTouches(CStateManager& mgr, CSpecialCaseTouchVisitor& visitor);

  const NTouchableTriggerUtils::EInhabitantType PassesTouchLogic(const CStateManager& mgr, const ITouchableGOC& other,
                                                                 const CDataEnumValue& filter,
                                                                 NTouchableTriggerUtils::EInhabitantContext context) const;
  void InhabitantAdded(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger);
  void InhabitantRemoved(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger);
  void UpdateOptimizations(CStateManager& mgr);
  const bool IsSpecialCaseTouchable(const CStateManager& mgr, const ITouchableGOC& other) const;
  void UpdateInhabitantState(CStateManager& mgr, const TUniqueId& id, CTouchableTriggerGOC& trigger);

private:
  inline void ConnectIsSpecialCaseTouchable(CStateManager& mgr); // the name is a guess

  // The names of the enum and of the fields are guesses.
  enum EInhabitantState { kIS_Empty, kIS_Inhabited, kIS_Complete };

  TTouchVisitorSignal::slot mAddPossibleInhabitantTouchesSlot;
  rstl::auto_ptr< IGameTriggerLogic > mLogic;
  rstl::single_ptr< ISlot > mPassesTouchLogic;
  rstl::single_ptr< ISlot > mInhabitantAdded;
  rstl::single_ptr< ISlot > mInhabitantRemoved;
  rstl::single_ptr< ISlot > mIsSpecialCaseTouchable;
  TUniqueId mTriggerId;
  EInhabitantState mInhabitantState;
  uint mNumSpecialInhabitants; // at the last change
  bool mHasExpectedLinks;
  bool mHasSpecialCaseTouches; // one of the expected ones isn't there yet, or has no touchable the trigger takes
  bool mHasIgnoredLinks;
};
CHECK_SIZEOF(CTriggerLogicGOC, 0xc0);
