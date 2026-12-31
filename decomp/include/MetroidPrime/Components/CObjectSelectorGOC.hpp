#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Typedefs/ObjectSelectionMethod/IObjectSelectionMethod.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Chooses one of the objects it is connected to and tells the scripts which.
class CObjectSelectorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CObjectSelectorGOC);

  CObjectSelectorGOC(SGOComponentInfo& info);
  ~CObjectSelectorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Select(CStateManager& mgr, const CScriptMsg& msg);

  TUniqueId GetRepresentativeObjectId(const CStateManager& mgr) const;
  TUniqueId Select(CStateManager& mgr);

  // The game inlines it; the name is a guess.
  inline const rstl::vector< TUniqueId >& GetConnectedObjects() const { return mConnectedObjects; }
  inline const TUniqueId& GetSelectedId() const { return mSelectedId; }

private:
  rstl::auto_ptr< IObjectSelectionMethod > mMethod;
  // The names are guesses.
  TUniqueId mSelectedId;
  TUniqueId mFallbackId; // moved to where the method wants an object when it has none
  rstl::vector< TUniqueId > mConnectedObjects;
};
CHECK_SIZEOF(CObjectSelectorGOC, 0x80);
