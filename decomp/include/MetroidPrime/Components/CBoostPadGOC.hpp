#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/BoostPadData/IBoostPadData.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CTriggerForceGOC;

class CBoostPadGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CBoostPadGOC);

  CBoostPadGOC(SGOComponentInfo& info);
  ~CBoostPadGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ApplyBoost(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ForgetLastBoost(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ClearLastBoost(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BeforeThink(CStateManager& mgr, float dt);
  void ClearInternals(CStateManager& mgr);
  const IBoostPadData* GetBoostPadData() const;

private:
  // Somebody it has boosted; the names are guesses.
  struct SBoosted {
    TUniqueId mId;
    float mTimeLeft;
    float mForceTimeLeft;
  };

  TFrameSignal::slot mBeforeThinkSlot;
  rstl::auto_ptr< IBoostPadData > mData;
  CTriggerForceGOC* mForce;
  rstl::vector< SBoosted > mBoosted;
};
CHECK_SIZEOF(CBoostPadGOC, 0xc0);
