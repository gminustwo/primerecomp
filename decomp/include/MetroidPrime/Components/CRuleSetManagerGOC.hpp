#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Typedefs/ActorModuleData/CCreatureRuleSetData.hpp"
#include "types.h"

// // Has the rules by which creatures of different kinds treat each other.
class CRuleSetManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRuleSetManagerGOC);

  CRuleSetManagerGOC(SGOComponentInfo& info);
  ~CRuleSetManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  inline const CCreatureRuleSetData& GetRuleSetData() const { return mRuleSetData; } // the name is a guess

private:
  // The game inlines these; the names are guesses.
  inline void SetCurrent(CStateManager& mgr);
  inline void RemoveCurrent(CStateManager& mgr);

  CCreatureRuleSetData mRuleSetData;
};
CHECK_SIZEOF(CRuleSetManagerGOC, 0xc0);
