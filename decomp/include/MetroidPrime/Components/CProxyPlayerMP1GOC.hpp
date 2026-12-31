#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IProxyGOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrBoolActionPayload;

// Stands for the player in the scripts of a room: tells what the player does, and does a few things to them.
class CProxyPlayerMP1GOC : public IProxyGOC {
public:
  COMPONENT_CASTS(CProxyPlayerMP1GOC);

  CProxyPlayerMP1GOC(SGOComponentInfo& info);
  ~CProxyPlayerMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  const CEntityGOC* GetRepresentativeEntity(const CStateManager& mgr) const override;
  CEntityGOC* RepresentativeEntity(CStateManager& mgr) override;

  void OnAction_QueryVisor(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_KillMorphBallWakeEffects(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetPhazonDamageHack(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void OnAction_SetTripleBombJumpHack(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void OnAction_SetExitHalfPipeHack(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void OnAction_SetMorphballTransitionStuckHack(CStateManager& mgr, const CScriptMsg& msg,
                                                const SLdrBoolActionPayload& payload);

  void VisorTransitionStarted(CStateManager& mgr, const CPlayerStateMP1::EPlayerVisorMP1 to,
                              const CPlayerStateMP1::EPlayerVisorMP1 from);
  void ScanStateChanged(CStateManager& mgr, const CPlayerMP1::EPlayerScanState to,
                        const CPlayerMP1::EPlayerScanState from);
  void EnteredMorphBallState(CStateManager& mgr, const CPlayerMP1::EPlayerMorphBallStateMP1 state);
  void InsideFluidStateChanged(CStateManager& mgr, const bool inside);
  void PhazonBeamStateChanged(CStateManager& mgr, const bool on);
  void FrozenStateChanged(CStateManager& mgr, const bool frozen);
  void PlayerDeath(CStateManager& mgr);
  void PowerBombStatusChanged(CStateManager& mgr, const TUniqueId& bomb);

private:
  // To what the player tells; the names are guesses.
  rstl::single_ptr< ISlot > mVisorTransitionStarted;
  rstl::single_ptr< ISlot > mScanStateChanged;
  rstl::single_ptr< ISlot > mEnteredMorphBallState;
  rstl::single_ptr< ISlot > mInsideFluidStateChanged;
  rstl::single_ptr< ISlot > mPhazonBeamStateChanged;
  rstl::single_ptr< ISlot > mFrozenStateChanged;
  rstl::single_ptr< ISlot > mPlayerDeath;
  rstl::single_ptr< ISlot > mPowerBombStatusChanged;
};
CHECK_SIZEOF(CProxyPlayerMP1GOC, 0x80);
