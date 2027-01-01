#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimVisibilityStateGroupManager.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimVisibilityStateGroupManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAnimVisibilityStateGroupManagerGOC);

  CAnimVisibilityStateGroupManagerGOC(SGOComponentInfo& info);
  ~CAnimVisibilityStateGroupManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  // Both are -1 if no state has the name.
  void GetVisibilityStateBitAndGroupIndexForStateName(const rstl::string& name, int& bit, int& group) const;
  // Shows this state of the group and hides its others, with the explosions for both.
  void SetVisibilityStateBit(CStateManager& mgr, int bit, int group);
  void ClearVisibilityStateBit(CStateManager& mgr, int state, int group);

private:
  inline const SLdrAnimVisibilityStateData& StateData(int group, int state) const {
    return Properties< SLdrAnimVisibilityStateGroupManager >().x8_[group].x0_[state];
  }

  rstl::vector< rstl::vector< int > > mStateBits; // of each group; -1 for a state without a name
  char x50_[0x30]; // never used
};
CHECK_SIZEOF(CAnimVisibilityStateGroupManagerGOC, 0x80);
