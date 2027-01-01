#pragma once

#include "MetroidPrime/CContactResult.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/IActorInteractionAdapter.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CActorInteractionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CActorInteractionGOC);

  CActorInteractionGOC(SGOComponentInfo& info);
  ~CActorInteractionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  typedef TFunctorR< void, const CStateManager&, const CEntityGOC&, IRulesConditions& > TUpdateConditionsCallback;

  void Configure(const rstl::ncrc_ptr< IActorInteractionAdapter >& adapter);
  CContactResult ProcessContact(CStateManager& mgr, const CContactResult& a, const CContactResult& b);
  void UpdateConditions(const CStateManager& mgr, const CEntityGOC& entity, IRulesConditions& conditions) const;
  bool IsValidForCompositeBoundsCheck(const CStateManager& mgr, const CAABox& bounds) const;
  void ConnectUpdateConditionsForSpecificGame(const TUpdateConditionsCallback& callback);

  inline const IActorInteractionAdapter* GetAdapter() const { return mAdapter.get(); }

private:
  rstl::ncrc_ptr< IActorInteractionAdapter > mAdapter;
  TUpdateConditionsCallback mUpdateConditionsForSpecificGame;
};
CHECK_SIZEOF(CActorInteractionGOC, 0x80);
