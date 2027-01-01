#pragma once

#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/FSM/CFSMController.hpp"
#include "MetroidPrime/NContainerUtils.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/bitset.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CChar;
class CFSMProperties;
class CFiniteStateMachineInstance;
enum EFSMStateMsg : int;

namespace NScriptMsg {
// Their maps are in this order.
inline bool operator<(EScriptLink a, EScriptLink b) { return a.mValue < b.mValue; }
inline bool operator<(EScriptEvent a, EScriptEvent b) { return a.mValue < b.mValue; }
inline bool operator<(EScriptAction a, EScriptAction b) { return a.mValue < b.mValue; }
} // namespace NScriptMsg

// Runs a state machine for scripts: it sees the actions that came, sends events, and reads and writes numbers of linked
// objects. With a character it also chooses its animations. The names of the fields are guesses.
class CFSMManagerGOC : public CGameObjectComponent {
public:
  enum EActionBit { kAB_Count = 80 }; // the number of an internal action; its values are not known by name
  typedef TFunctorR< void, CFiniteStateMachineInstance& > TSetupCallback;

  COMPONENT_CASTS(CFSMManagerGOC);

  CFSMManagerGOC(SGOComponentInfo& info);
  ~CFSMManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaLoadedCallback(CStateManager& mgr) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_InternalAction0(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction1(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction2(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction3(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction4(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction5(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction6(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction7(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction8(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction9(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction10(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction11(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction12(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction13(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction14(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction15(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction16(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction17(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction18(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction19(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction20(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction21(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction22(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction23(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction24(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction25(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction26(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction27(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction28(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction29(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction30(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction31(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction32(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction33(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction34(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction35(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction36(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction37(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction38(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction39(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction40(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction41(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction42(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction43(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction44(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction45(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction46(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction47(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction48(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction49(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction50(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction51(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction52(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction53(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction54(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction55(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction56(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction57(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction58(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction59(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction60(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction61(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction62(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction63(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction64(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction65(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction66(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction67(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction68(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction69(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction70(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction71(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction72(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction73(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction74(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction75(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction76(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction77(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction78(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_InternalAction79(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reserved3(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reserved7(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reserved6(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reserved2(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reserved5(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reserved1(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reserved9(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reserved8(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reserved4(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void ConnectSetupAnimStateMachine(const TSetupCallback& callback);
  void SetParameterDataRemapFunctor(const CAnimationController::TParameterDataRemapFunctor& functor);
  void SetAnimRate(CChar* character, float rate);
  CChar* CharacterForFSM(CStateManager& mgr);

  inline CFSMController* Controller() const { return mController.get(); } // the game inlines it; the name is a guess

private:
  struct SLinkedPhaseResponderObjects {
    explicit SLinkedPhaseResponderObjects(NScriptMsg::EScriptLink link);

    NScriptMsg::EScriptLink mLink;
    CPhaseDriverUtil mDriver;
  };
  CHECK_SIZEOF(SLinkedPhaseResponderObjects, 0x58);

  struct TLists : rstl::key_value_vector< uint, rstl::vector< float > > {}; // the constructor clears all its bytes

  void QueueActionForProcessing(const CScriptMsg& msg, EActionBit bit);
  void WakeUpFromThinkSleep();
  CPhaseDriverUtil* FindPhaseDriverUtil(NScriptMsg::EScriptLink link);
  CPhaseDriverUtil* FindOrCreatePhaseDriverUtil(CStateManager& mgr, NScriptMsg::EScriptLink link);
  CChar* CharacterForComponent(TUniqueId id, CStateManager& mgr) const;
  void SetupAnimStateMachine(CFiniteStateMachineInstance& machine);
  void SendEvent(CStateManager& mgr, NScriptMsg::EScriptEvent event); // the game inlines it; the name is a guess

  bool OnAction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasActions(CStateManager& mgr, const CFSMProperties& properties) const;
  bool OnTopAction(CStateManager& mgr, const CFSMProperties& properties) const;
  bool OnTopActionPop(CStateManager& mgr, const CFSMProperties& properties) const;
  bool TriggerIsEmpty(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsObjectActive(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsObjectLinked(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanThinkSleep(CStateManager& mgr, const CFSMProperties& properties) const;

  void DoEvent(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DoUniqueEvent(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ClearEventHistory(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void PopTopAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ImportValue(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ExportValue(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetPhase(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void GetPhase(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void RefreshPhaseResponders(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ResetPhase(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void SetUseExternalTimeOnPhaseResponder(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void UpdateAnimationRate(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ResetValueToDefault(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DistFromPlayer(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DistBetween(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void AssignLink(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ResetLinkToDefault(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void AssignEvent(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ResetEventToDefault(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ThinkSleep(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void WakeThinkOnAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void WakeThinkOnAnyAction(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void CreateList(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ListAddElement(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ListElementAt(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ListSize(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void ListClear(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void BroadcastGlobal(CStateManager& mgr, const CFSMProperties& properties, float dt);

  void MusicState(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);

  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< CFSMController > mController;
  rstl::single_ptr< CAnimationControllerProxy > mAnimation; // only with a character
  rstl::vector< SLinkedPhaseResponderObjects > mPhaseDrivers;
  mutable rstl::reserved_vector< NScriptMsg::EScriptAction, 32 > mActions; // since the last update
  NScriptMsg::SOriginator mOriginator;                                     // of the last action
  NScriptMsg::EScriptEvent mLastEvent;
  NScriptMsg::EScriptAction mCurrentAction; // when the machine is updated once for each
  float mAnimRate;
  // What the machine has replaced, by the original.
  NContainerUtils::vector_map< NScriptMsg::EScriptLink, NScriptMsg::EScriptLink > mLinks;
  NContainerUtils::vector_map< NScriptMsg::EScriptEvent, NScriptMsg::EScriptEvent > mEvents;
  bool mSleeping;
  alignas(8) rstl::bitset< 128 > mWakeActions; // that end its sleep
  rstl::vector< TSetupCallback > mSetupCallbacks;
  TLists mLists; // the machine's, by their numbers
};
CHECK_SIZEOF(CFSMManagerGOC, 0x200);
