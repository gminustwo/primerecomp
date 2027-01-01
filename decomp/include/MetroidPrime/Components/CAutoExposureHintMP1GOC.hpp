#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAutoExposureHintMP1GOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAutoExposureHintMP1GOC);

  CAutoExposureHintMP1GOC(SGOComponentInfo& info);
  ~CAutoExposureHintMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CombinedRequestOff(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CombinedRequestOn(CStateManager& mgr, const CScriptMsg& msg);

private:
  void ActiveVisorChanged(CStateManager& mgr, const CPlayerStateMP1::EPlayerVisorMP1 visor);
  void EnteredMorphBallState(CStateManager& mgr, const CPlayerMP1::EPlayerMorphBallStateMP1 state);
  void CinematicStarted(CStateManager& mgr);
  void CinematicEnded(CStateManager& mgr);
  void UpdateExposures(CStateManager& mgr);

  rstl::single_ptr< ISlot > mActiveVisorChangedSlot;
  rstl::single_ptr< ISlot > mMorphBallStateSlot;
  rstl::single_ptr< ISlot > mCinematicStartedSlot;
  rstl::single_ptr< ISlot > mCinematicEndedSlot;
  TUniqueId mNormalHint; // the names are guesses
  TUniqueId mThermalHint;
  bool mUnmorphed;
  bool mThermalVisor;
  bool mInCinematic;
  bool mShowsNormal;
  char x6c_[0x14]; // never used
};
CHECK_SIZEOF(CAutoExposureHintMP1GOC, 0x80);
