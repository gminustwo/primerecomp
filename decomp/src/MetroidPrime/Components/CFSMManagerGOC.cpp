#include "MetroidPrime/Components/CFSMManagerGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CBooleanGOC.hpp"
#include "MetroidPrime/Components/CColorModifierGOC.hpp"
#include "MetroidPrime/Components/CCounterGOC.hpp"
#include "MetroidPrime/Components/CEnvironmentVarModifierGOC.hpp"
#include "MetroidPrime/Components/CEnvironmentVarQueryGOC.hpp"
#include "MetroidPrime/Components/CGenericSplineControlGOC.hpp"
#include "MetroidPrime/Components/CInventoryItemGOC.hpp"
#include "MetroidPrime/Components/CMusicStateTransitionDataGOC.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/CSplineMotionGOC.hpp"
#include "MetroidPrime/Components/CTimeKeyframeGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/Components/ITimerGOC.hpp"
#include "MetroidPrime/FSM/CAutoVarFSM.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorAssignEvent.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorAssignLink.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorDistBetween.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorDistFromPlayer.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorExportValue_Cooked.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionForLinkedObject.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionInt1Variable1.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionInt1Variable1Variable2.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithDataEnumValue.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerPairData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorImportValue_Cooked.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorMusicState.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorResetEventToDefault.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorResetLinkToDefault.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorResetValueToDefault.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerForLinkedObject.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerData.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NScriptData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFSMManager.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/functional.hpp"
#include "rstl/reserve_by_doubling.hpp"

#include <float.h>

using NScriptMsg::EScriptAction;
using NScriptMsg::EScriptEvent;
using NScriptMsg::EScriptLink;

typedef NContainerUtils::vector_map< EScriptLink, EScriptLink > TLinks;
typedef rstl::pair< EScriptAction, CFSMManagerGOC::EActionBit > TActionBit;

static const uint kAnimationControllerType = 0xbca078f7; // CAnimationControllerGOC

// Whose character the machine moves: any object's, or a render component's. The names are guesses.
static const EScriptLink skCharacterLink = {0x92a00503};
static const EScriptLink skRenderLink = {0xcdf17016};

static const float skSmallestRate = 1e-5f;

// Which of the machine's actions each is. In order of the actions from the first component on.
static bool skActionBitsSorted = false;
static TActionBit skActionBits[] = {
    {{0xad80f1ad}, CFSMManagerGOC::EActionBit(0)},
    {{0x83ae25d3}, CFSMManagerGOC::EActionBit(1)},
    {{0xc87fd53d}, CFSMManagerGOC::EActionBit(2)},
    {{0x33692150}, CFSMManagerGOC::EActionBit(3)},
    {{0xbf672228}, CFSMManagerGOC::EActionBit(4)},
    {{0x2ca015b3}, CFSMManagerGOC::EActionBit(5)},
    {{0x046beacf}, CFSMManagerGOC::EActionBit(6)},
    {{0xd182d786}, CFSMManagerGOC::EActionBit(7)},
    {{0x109c5602}, CFSMManagerGOC::EActionBit(8)},
    {{0x13aca659}, CFSMManagerGOC::EActionBit(9)},
    {{0x8867b540}, CFSMManagerGOC::EActionBit(10)},
    {{0x0d5b6279}, CFSMManagerGOC::EActionBit(11)},
    {{0xfae46ccc}, CFSMManagerGOC::EActionBit(12)},
    {{0x41df5aec}, CFSMManagerGOC::EActionBit(13)},
    {{0xdf198996}, CFSMManagerGOC::EActionBit(14)},
    {{0xb19376e4}, CFSMManagerGOC::EActionBit(15)},
    {{0x0d4454bc}, CFSMManagerGOC::EActionBit(16)},
    {{0xebbd53a3}, CFSMManagerGOC::EActionBit(17)},
    {{0x5cec0eed}, CFSMManagerGOC::EActionBit(18)},
    {{0xd9a913a9}, CFSMManagerGOC::EActionBit(19)},
    {{0x894e8f77}, CFSMManagerGOC::EActionBit(20)},
    {{0x6de78039}, CFSMManagerGOC::EActionBit(21)},
    {{0xd9cd9238}, CFSMManagerGOC::EActionBit(22)},
    {{0x8a65a38c}, CFSMManagerGOC::EActionBit(23)},
    {{0x3699d329}, CFSMManagerGOC::EActionBit(24)},
    {{0x11dac449}, CFSMManagerGOC::EActionBit(25)},
    {{0x42b53b97}, CFSMManagerGOC::EActionBit(26)},
    {{0x7ba7fced}, CFSMManagerGOC::EActionBit(27)},
    {{0xabb0a3e3}, CFSMManagerGOC::EActionBit(28)},
    {{0x53f8f9ff}, CFSMManagerGOC::EActionBit(29)},
    {{0x9c99bad8}, CFSMManagerGOC::EActionBit(30)},
    {{0x8ce4d704}, CFSMManagerGOC::EActionBit(31)},
    {{0x5ccae50d}, CFSMManagerGOC::EActionBit(32)},
    {{0x84af6ee5}, CFSMManagerGOC::EActionBit(33)},
    {{0x8a56e1d1}, CFSMManagerGOC::EActionBit(34)},
    {{0xfa8d74fb}, CFSMManagerGOC::EActionBit(35)},
    {{0xfe236cb2}, CFSMManagerGOC::EActionBit(36)},
    {{0xd041097f}, CFSMManagerGOC::EActionBit(37)},
    {{0xec51e99d}, CFSMManagerGOC::EActionBit(38)},
    {{0xf760609f}, CFSMManagerGOC::EActionBit(39)},
    {{0x6f67d937}, CFSMManagerGOC::EActionBit(40)},
    {{0x1bae7b05}, CFSMManagerGOC::EActionBit(41)},
    {{0xb4e45061}, CFSMManagerGOC::EActionBit(42)},
    {{0x1a9935e1}, CFSMManagerGOC::EActionBit(43)},
    {{0xad056c5b}, CFSMManagerGOC::EActionBit(44)},
    {{0x9f5c2a71}, CFSMManagerGOC::EActionBit(45)},
    {{0x5f48f147}, CFSMManagerGOC::EActionBit(46)},
    {{0xcbdda1e5}, CFSMManagerGOC::EActionBit(47)},
    {{0xf5bc8859}, CFSMManagerGOC::EActionBit(48)},
    {{0x1733b98c}, CFSMManagerGOC::EActionBit(49)},
    {{0x69c3286b}, CFSMManagerGOC::EActionBit(50)},
    {{0x17284d6f}, CFSMManagerGOC::EActionBit(51)},
    {{0x7acbf384}, CFSMManagerGOC::EActionBit(52)},
    {{0xbfd97135}, CFSMManagerGOC::EActionBit(53)},
    {{0xff3fd307}, CFSMManagerGOC::EActionBit(54)},
    {{0x216826f1}, CFSMManagerGOC::EActionBit(55)},
    {{0xb3ed410c}, CFSMManagerGOC::EActionBit(56)},
    {{0x4c5b5034}, CFSMManagerGOC::EActionBit(57)},
    {{0x8837bc81}, CFSMManagerGOC::EActionBit(58)},
    {{0x0836aab7}, CFSMManagerGOC::EActionBit(59)},
    {{0x5526931b}, CFSMManagerGOC::EActionBit(60)},
    {{0x0c0b3051}, CFSMManagerGOC::EActionBit(61)},
    {{0x8ee22a2c}, CFSMManagerGOC::EActionBit(62)},
    {{0x2d65ebc2}, CFSMManagerGOC::EActionBit(63)},
    {{0xda9d14d1}, CFSMManagerGOC::EActionBit(64)},
    {{0x6577df40}, CFSMManagerGOC::EActionBit(65)},
    {{0x094526f6}, CFSMManagerGOC::EActionBit(66)},
    {{0xbea071d1}, CFSMManagerGOC::EActionBit(67)},
    {{0x45646e13}, CFSMManagerGOC::EActionBit(68)},
    {{0x8e5ca456}, CFSMManagerGOC::EActionBit(69)},
    {{0x57bf8fee}, CFSMManagerGOC::EActionBit(70)},
    {{0x0586e560}, CFSMManagerGOC::EActionBit(71)},
    {{0xca334f8c}, CFSMManagerGOC::EActionBit(72)},
    {{0x972e358e}, CFSMManagerGOC::EActionBit(73)},
    {{0xb56e9a86}, CFSMManagerGOC::EActionBit(74)},
    {{0xec4c8bc6}, CFSMManagerGOC::EActionBit(75)},
    {{0xa228b13e}, CFSMManagerGOC::EActionBit(76)},
    {{0xb986eb6f}, CFSMManagerGOC::EActionBit(77)},
    {{0x0866a131}, CFSMManagerGOC::EActionBit(78)},
    {{0x3aa3f29a}, CFSMManagerGOC::EActionBit(79)},
};

COMPONENT_CASTS_SOURCE(CFSMManagerGOC, 0x8832ea4d)

// What the machine reaches through one of its links, or null. The name is a guess.
template < typename T >
static const T* find_linked(const CFSMManagerGOC& manager, const CStateManager& mgr, EScriptLink link, const TLinks& links,
                            uint type) {
  const EScriptLink* const other = links.find(link);
  const TUniqueId id =
      manager.FindLinkedComponent_if(mgr.GetObjectManager(), other != nullptr ? *other : link,
                                     EComponentInterfaceType(type), NGOCUtils::CIsActiveGOCPredicate());
  return T::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
}

template <>
const ITimerGOC* find_linked< ITimerGOC >(const CFSMManagerGOC& manager, const CStateManager& mgr, EScriptLink link,
                                          const TLinks& links, uint type) {
  const EScriptLink* const other = links.find(link);
  const EComponentInterfaceType timer = EComponentInterfaceType(type);
  const TUniqueId id = manager.FindLinkedComponent_if(mgr.GetObjectManager(), other != nullptr ? *other : link, timer,
                                                      NGOCUtils::CIsActiveGOCPredicate());
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr && component->GetInterfaceType() == timer ? static_cast< const ITimerGOC* >(component)
                                                                       : nullptr;
}

// One for each kind; their names are guesses.
// Kept whole, as in the game, so that it can be compared on its own.
[[gnu::noinline, gnu::used]] static const CEntityGOC* linked_entity(const CFSMManagerGOC& manager, const CStateManager& mgr, uint link,
                                              const TLinks& links) {
  return find_linked< CEntityGOC >(manager, mgr, EScriptLink{link}, links, 0x749749f1);
}
[[gnu::noinline, gnu::used]] static const ITimerGOC* linked_timer(const CFSMManagerGOC& manager, const CStateManager& mgr, uint link,
                                            const TLinks& links) {
  return find_linked< ITimerGOC >(manager, mgr, EScriptLink{link}, links, 0x862d63f4);
}
[[gnu::noinline, gnu::used]] static const CCounterGOC* linked_counter(const CFSMManagerGOC& manager, const CStateManager& mgr, uint link,
                                                const TLinks& links) {
  return find_linked< CCounterGOC >(manager, mgr, EScriptLink{link}, links, 0xa7db53c1);
}
[[gnu::noinline, gnu::used]] static const CTimeKeyframeGOC* linked_keyframe(const CFSMManagerGOC& manager, const CStateManager& mgr, uint link,
                                                      const TLinks& links) {
  return find_linked< CTimeKeyframeGOC >(manager, mgr, EScriptLink{link}, links, 0xf442a668);
}
[[gnu::noinline, gnu::used]] static const CInventoryItemGOC* linked_item(const CFSMManagerGOC& manager, const CStateManager& mgr, uint link,
                                                   const TLinks& links) {
  return find_linked< CInventoryItemGOC >(manager, mgr, EScriptLink{link}, links, 0xf34edd1f);
}
[[gnu::noinline, gnu::used]] static const CColorModifierGOC* linked_color(const CFSMManagerGOC& manager, const CStateManager& mgr, uint link,
                                                    const TLinks& links) {
  return find_linked< CColorModifierGOC >(manager, mgr, EScriptLink{link}, links, 0xb85d6790);
}
[[gnu::noinline, gnu::used]] static const CGenericSplineControlGOC* linked_spline(const CFSMManagerGOC& manager, const CStateManager& mgr,
                                                            uint link, const TLinks& links) {
  return find_linked< CGenericSplineControlGOC >(manager, mgr, EScriptLink{link}, links, 0x25d40ac3);
}
[[gnu::noinline, gnu::used]] static const CEnvironmentVarModifierGOC* linked_variable(const CFSMManagerGOC& manager, const CStateManager& mgr,
                                                                uint link, const TLinks& links) {
  return find_linked< CEnvironmentVarModifierGOC >(manager, mgr, EScriptLink{link}, links, 0xf05bc9c3);
}
[[gnu::noinline, gnu::used]] static const CBooleanGOC* linked_boolean(const CFSMManagerGOC& manager, const CStateManager& mgr, uint link,
                                                const TLinks& links) {
  return find_linked< CBooleanGOC >(manager, mgr, EScriptLink{link}, links, 0x05dd288e);
}

// The machine's numbers are all floats.
static inline int to_int(float value) { return int(value + FLT_EPSILON); }

void CFSMManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xfaf50b86:
    OnAction_Reset(mgr, msg);
    break;
  case 0xad80f1ad:
    OnAction_InternalAction0(mgr, msg);
    break;
  case 0x83ae25d3:
    OnAction_InternalAction1(mgr, msg);
    break;
  case 0xc87fd53d:
    OnAction_InternalAction2(mgr, msg);
    break;
  case 0x33692150:
    OnAction_InternalAction3(mgr, msg);
    break;
  case 0xbf672228:
    OnAction_InternalAction4(mgr, msg);
    break;
  case 0x2ca015b3:
    OnAction_InternalAction5(mgr, msg);
    break;
  case 0x046beacf:
    OnAction_InternalAction6(mgr, msg);
    break;
  case 0xd182d786:
    OnAction_InternalAction7(mgr, msg);
    break;
  case 0x109c5602:
    OnAction_InternalAction8(mgr, msg);
    break;
  case 0x13aca659:
    OnAction_InternalAction9(mgr, msg);
    break;
  case 0x8867b540:
    OnAction_InternalAction10(mgr, msg);
    break;
  case 0x0d5b6279:
    OnAction_InternalAction11(mgr, msg);
    break;
  case 0xfae46ccc:
    OnAction_InternalAction12(mgr, msg);
    break;
  case 0x41df5aec:
    OnAction_InternalAction13(mgr, msg);
    break;
  case 0xdf198996:
    OnAction_InternalAction14(mgr, msg);
    break;
  case 0xb19376e4:
    OnAction_InternalAction15(mgr, msg);
    break;
  case 0x0d4454bc:
    OnAction_InternalAction16(mgr, msg);
    break;
  case 0xebbd53a3:
    OnAction_InternalAction17(mgr, msg);
    break;
  case 0x5cec0eed:
    OnAction_InternalAction18(mgr, msg);
    break;
  case 0xd9a913a9:
    OnAction_InternalAction19(mgr, msg);
    break;
  case 0x894e8f77:
    OnAction_InternalAction20(mgr, msg);
    break;
  case 0x6de78039:
    OnAction_InternalAction21(mgr, msg);
    break;
  case 0xd9cd9238:
    OnAction_InternalAction22(mgr, msg);
    break;
  case 0x8a65a38c:
    OnAction_InternalAction23(mgr, msg);
    break;
  case 0x3699d329:
    OnAction_InternalAction24(mgr, msg);
    break;
  case 0x11dac449:
    OnAction_InternalAction25(mgr, msg);
    break;
  case 0x42b53b97:
    OnAction_InternalAction26(mgr, msg);
    break;
  case 0x7ba7fced:
    OnAction_InternalAction27(mgr, msg);
    break;
  case 0xabb0a3e3:
    OnAction_InternalAction28(mgr, msg);
    break;
  case 0x53f8f9ff:
    OnAction_InternalAction29(mgr, msg);
    break;
  case 0x9c99bad8:
    OnAction_InternalAction30(mgr, msg);
    break;
  case 0x8ce4d704:
    OnAction_InternalAction31(mgr, msg);
    break;
  case 0x5ccae50d:
    OnAction_InternalAction32(mgr, msg);
    break;
  case 0x84af6ee5:
    OnAction_InternalAction33(mgr, msg);
    break;
  case 0x8a56e1d1:
    OnAction_InternalAction34(mgr, msg);
    break;
  case 0xfa8d74fb:
    OnAction_InternalAction35(mgr, msg);
    break;
  case 0xfe236cb2:
    OnAction_InternalAction36(mgr, msg);
    break;
  case 0xd041097f:
    OnAction_InternalAction37(mgr, msg);
    break;
  case 0xec51e99d:
    OnAction_InternalAction38(mgr, msg);
    break;
  case 0xf760609f:
    OnAction_InternalAction39(mgr, msg);
    break;
  case 0x6f67d937:
    OnAction_InternalAction40(mgr, msg);
    break;
  case 0x1bae7b05:
    OnAction_InternalAction41(mgr, msg);
    break;
  case 0xb4e45061:
    OnAction_InternalAction42(mgr, msg);
    break;
  case 0x1a9935e1:
    OnAction_InternalAction43(mgr, msg);
    break;
  case 0xad056c5b:
    OnAction_InternalAction44(mgr, msg);
    break;
  case 0x9f5c2a71:
    OnAction_InternalAction45(mgr, msg);
    break;
  case 0x5f48f147:
    OnAction_InternalAction46(mgr, msg);
    break;
  case 0xcbdda1e5:
    OnAction_InternalAction47(mgr, msg);
    break;
  case 0xf5bc8859:
    OnAction_InternalAction48(mgr, msg);
    break;
  case 0x1733b98c:
    OnAction_InternalAction49(mgr, msg);
    break;
  case 0x69c3286b:
    OnAction_InternalAction50(mgr, msg);
    break;
  case 0x17284d6f:
    OnAction_InternalAction51(mgr, msg);
    break;
  case 0x7acbf384:
    OnAction_InternalAction52(mgr, msg);
    break;
  case 0xbfd97135:
    OnAction_InternalAction53(mgr, msg);
    break;
  case 0xff3fd307:
    OnAction_InternalAction54(mgr, msg);
    break;
  case 0x216826f1:
    OnAction_InternalAction55(mgr, msg);
    break;
  case 0xb3ed410c:
    OnAction_InternalAction56(mgr, msg);
    break;
  case 0x4c5b5034:
    OnAction_InternalAction57(mgr, msg);
    break;
  case 0x8837bc81:
    OnAction_InternalAction58(mgr, msg);
    break;
  case 0x0836aab7:
    OnAction_InternalAction59(mgr, msg);
    break;
  case 0x5526931b:
    OnAction_InternalAction60(mgr, msg);
    break;
  case 0x0c0b3051:
    OnAction_InternalAction61(mgr, msg);
    break;
  case 0x8ee22a2c:
    OnAction_InternalAction62(mgr, msg);
    break;
  case 0x2d65ebc2:
    OnAction_InternalAction63(mgr, msg);
    break;
  case 0xda9d14d1:
    OnAction_InternalAction64(mgr, msg);
    break;
  case 0x6577df40:
    OnAction_InternalAction65(mgr, msg);
    break;
  case 0x094526f6:
    OnAction_InternalAction66(mgr, msg);
    break;
  case 0xbea071d1:
    OnAction_InternalAction67(mgr, msg);
    break;
  case 0x45646e13:
    OnAction_InternalAction68(mgr, msg);
    break;
  case 0x8e5ca456:
    OnAction_InternalAction69(mgr, msg);
    break;
  case 0x57bf8fee:
    OnAction_InternalAction70(mgr, msg);
    break;
  case 0x0586e560:
    OnAction_InternalAction71(mgr, msg);
    break;
  case 0xca334f8c:
    OnAction_InternalAction72(mgr, msg);
    break;
  case 0x972e358e:
    OnAction_InternalAction73(mgr, msg);
    break;
  case 0xb56e9a86:
    OnAction_InternalAction74(mgr, msg);
    break;
  case 0xec4c8bc6:
    OnAction_InternalAction75(mgr, msg);
    break;
  case 0xa228b13e:
    OnAction_InternalAction76(mgr, msg);
    break;
  case 0xb986eb6f:
    OnAction_InternalAction77(mgr, msg);
    break;
  case 0x0866a131:
    OnAction_InternalAction78(mgr, msg);
    break;
  case 0x3aa3f29a:
    OnAction_InternalAction79(mgr, msg);
    break;
  }
}

void CFSMManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  if (mController.get() != nullptr) {
    mController->StateMachine().ShutdownFSM(mgr);
  }
  mThinkSlot.Disconnect();
}

void CFSMManagerGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg&) {
  if (mController.get() != nullptr) {
    CFSMController::VariableOverrides overrides;
    NScriptData::VectorCopyHelper(Properties< SLdrFSMManager >().x18_, overrides);
    mController->ResetAndStartStateMachine(
        mgr, rstl::optional_object< CFSMController::VariableOverrides >(rstl::move(overrides)));
  }
}

void CFSMManagerGOC::OnAction_InternalAction0(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(0));
}

void CFSMManagerGOC::OnAction_InternalAction1(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(1));
}

void CFSMManagerGOC::OnAction_InternalAction2(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(2));
}

void CFSMManagerGOC::OnAction_InternalAction3(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(3));
}

void CFSMManagerGOC::OnAction_InternalAction4(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(4));
}

void CFSMManagerGOC::OnAction_InternalAction5(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(5));
}

void CFSMManagerGOC::OnAction_InternalAction6(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(6));
}

void CFSMManagerGOC::OnAction_InternalAction7(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(7));
}

void CFSMManagerGOC::OnAction_InternalAction8(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(8));
}

void CFSMManagerGOC::OnAction_InternalAction9(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(9));
}

void CFSMManagerGOC::OnAction_InternalAction10(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(10));
}

void CFSMManagerGOC::OnAction_InternalAction11(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(11));
}

void CFSMManagerGOC::OnAction_InternalAction12(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(12));
}

void CFSMManagerGOC::OnAction_InternalAction13(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(13));
}

void CFSMManagerGOC::OnAction_InternalAction14(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(14));
}

void CFSMManagerGOC::OnAction_InternalAction15(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(15));
}

void CFSMManagerGOC::OnAction_InternalAction16(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(16));
}

void CFSMManagerGOC::OnAction_InternalAction17(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(17));
}

void CFSMManagerGOC::OnAction_InternalAction18(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(18));
}

void CFSMManagerGOC::OnAction_InternalAction19(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(19));
}

void CFSMManagerGOC::OnAction_InternalAction20(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(20));
}

void CFSMManagerGOC::OnAction_InternalAction21(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(21));
}

void CFSMManagerGOC::OnAction_InternalAction22(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(22));
}

void CFSMManagerGOC::OnAction_InternalAction23(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(23));
}

void CFSMManagerGOC::OnAction_InternalAction24(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(24));
}

void CFSMManagerGOC::OnAction_InternalAction25(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(25));
}

void CFSMManagerGOC::OnAction_InternalAction26(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(26));
}

void CFSMManagerGOC::OnAction_InternalAction27(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(27));
}

void CFSMManagerGOC::OnAction_InternalAction28(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(28));
}

void CFSMManagerGOC::OnAction_InternalAction29(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(29));
}

void CFSMManagerGOC::OnAction_InternalAction30(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(30));
}

void CFSMManagerGOC::OnAction_InternalAction31(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(31));
}

void CFSMManagerGOC::OnAction_InternalAction32(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(32));
}

void CFSMManagerGOC::OnAction_InternalAction33(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(33));
}

void CFSMManagerGOC::OnAction_InternalAction34(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(34));
}

void CFSMManagerGOC::OnAction_InternalAction35(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(35));
}

void CFSMManagerGOC::OnAction_InternalAction36(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(36));
}

void CFSMManagerGOC::OnAction_InternalAction37(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(37));
}

void CFSMManagerGOC::OnAction_InternalAction38(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(38));
}

void CFSMManagerGOC::OnAction_InternalAction39(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(39));
}

void CFSMManagerGOC::OnAction_InternalAction40(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(40));
}

void CFSMManagerGOC::OnAction_InternalAction41(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(41));
}

void CFSMManagerGOC::OnAction_InternalAction42(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(42));
}

void CFSMManagerGOC::OnAction_InternalAction43(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(43));
}

void CFSMManagerGOC::OnAction_InternalAction44(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(44));
}

void CFSMManagerGOC::OnAction_InternalAction45(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(45));
}

void CFSMManagerGOC::OnAction_InternalAction46(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(46));
}

void CFSMManagerGOC::OnAction_InternalAction47(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(47));
}

void CFSMManagerGOC::OnAction_InternalAction48(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(48));
}

void CFSMManagerGOC::OnAction_InternalAction49(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(49));
}

void CFSMManagerGOC::OnAction_InternalAction50(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(50));
}

void CFSMManagerGOC::OnAction_InternalAction51(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(51));
}

void CFSMManagerGOC::OnAction_InternalAction52(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(52));
}

void CFSMManagerGOC::OnAction_InternalAction53(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(53));
}

void CFSMManagerGOC::OnAction_InternalAction54(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(54));
}

void CFSMManagerGOC::OnAction_InternalAction55(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(55));
}

void CFSMManagerGOC::OnAction_InternalAction56(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(56));
}

void CFSMManagerGOC::OnAction_InternalAction57(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(57));
}

void CFSMManagerGOC::OnAction_InternalAction58(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(58));
}

void CFSMManagerGOC::OnAction_InternalAction59(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(59));
}

void CFSMManagerGOC::OnAction_InternalAction60(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(60));
}

void CFSMManagerGOC::OnAction_InternalAction61(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(61));
}

void CFSMManagerGOC::OnAction_InternalAction62(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(62));
}

void CFSMManagerGOC::OnAction_InternalAction63(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(63));
}

void CFSMManagerGOC::OnAction_InternalAction64(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(64));
}

void CFSMManagerGOC::OnAction_InternalAction65(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(65));
}

void CFSMManagerGOC::OnAction_InternalAction66(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(66));
}

void CFSMManagerGOC::OnAction_InternalAction67(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(67));
}

void CFSMManagerGOC::OnAction_InternalAction68(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(68));
}

void CFSMManagerGOC::OnAction_InternalAction69(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(69));
}

void CFSMManagerGOC::OnAction_InternalAction70(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(70));
}

void CFSMManagerGOC::OnAction_InternalAction71(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(71));
}

void CFSMManagerGOC::OnAction_InternalAction72(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(72));
}

void CFSMManagerGOC::OnAction_InternalAction73(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(73));
}

void CFSMManagerGOC::OnAction_InternalAction74(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(74));
}

void CFSMManagerGOC::OnAction_InternalAction75(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(75));
}

void CFSMManagerGOC::OnAction_InternalAction76(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(76));
}

void CFSMManagerGOC::OnAction_InternalAction77(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(77));
}

void CFSMManagerGOC::OnAction_InternalAction78(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(78));
}

void CFSMManagerGOC::OnAction_InternalAction79(CStateManager&, const CScriptMsg& msg) {
  QueueActionForProcessing(msg, EActionBit(79));
}

CFSMManagerGOC::CFSMManagerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CFSMManagerGOC::Think)
, mOriginator(kInvalidUniqueId)
, mLastEvent(NScriptMsg::skNoEvent)
, mCurrentAction(NScriptMsg::skNoAction)
, mAnimRate(1.f)
, mSleeping(false)
, mLists() {
  if (!skActionBitsSorted) {
    rstl::sort(skActionBits, skActionBits + kAB_Count, rstl::pair_sorter_finder< TActionBit, rstl::less< EScriptAction > >());
    skActionBitsSorted = true;
  }
}

void CFSMManagerGOC::Think(CStateManager& mgr, float dt) {
  if (mAnimation.get() != nullptr) {
    mAnimation->Update(mgr, dt, mgr.PhysicsWorld()->GetScaledTimeStep(), mAnimRate);
  } else if (mController.get() != nullptr) {
    if (!Properties< SLdrFSMManager >().x40_) {
      mController->Think(mgr, dt);
    } else if (!mActions.empty()) {
      for (int i = 0; i < mActions.size(); ++i) {
        mCurrentAction = mActions[i];
        mController->Think(mgr, dt);
      }
      mCurrentAction = NScriptMsg::skNoAction;
      mActions.clear();
    }
  }
  mActions.clear();
}

CFSMManagerGOC::~CFSMManagerGOC() {}

CPhaseDriverUtil* CFSMManagerGOC::FindPhaseDriverUtil(EScriptLink link) {
  for (SLinkedPhaseResponderObjects& objects : mPhaseDrivers) {
    if (objects.mLink == link) {
      return &objects.mDriver;
    }
  }
  return nullptr;
}

CFSMManagerGOC::SLinkedPhaseResponderObjects::SLinkedPhaseResponderObjects(EScriptLink link) : mLink(link) {}

CPhaseDriverUtil* CFSMManagerGOC::FindOrCreatePhaseDriverUtil(CStateManager& mgr, EScriptLink link) {
  if (CPhaseDriverUtil* driver = FindPhaseDriverUtil(link)) {
    return driver;
  }
  if (!HasLinkedObject(mgr.GetObjectManager(), link)) {
    return nullptr;
  }
  rstl::reserve_by_doubling(mPhaseDrivers, ulong(long(mPhaseDrivers.size()) + 1), 1);
  mPhaseDrivers.emplace_back(link);
  CPhaseDriverUtil& driver = mPhaseDrivers.back().mDriver;
  driver.AddCacheEntriesByLink(mgr, *this, link);
  return &driver;
}

CChar* CFSMManagerGOC::CharacterForComponent(TUniqueId id, CStateManager& mgr) const {
  if (CRenderGOC* render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
    return render->Character();
  }
  if (CGameObjectComponent* component = mgr.ObjectManager().ComponentById(id)) {
    if (CEntityGOC* entity = component->EntityGOC()) {
      if (IRenderMethod* method = entity->FirstRenderMethod(mgr)) {
        return method->Character();
      }
    }
  }
  return nullptr;
}

CChar* CFSMManagerGOC::CharacterForFSM(CStateManager& mgr) {
  const TUniqueId id = FindLinkedObject(mgr.GetObjectManager(), skCharacterLink);
  if (id != kInvalidUniqueId) {
    return CharacterForComponent(id, mgr);
  }
  const TUniqueId renderId = FindLinkedObject(mgr.GetObjectManager(), skRenderLink);
  if (CRenderGOC* render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(renderId))) {
    return render->Character();
  }
  return nullptr;
}

void CFSMManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (Properties< SLdrFSMManager >().x8_ == CObjectId::Invalid()) {
    mgr.ObjectManager().DeleteComponentRequest(mUniqueId);
    return;
  }
  CChar* const character = CharacterForFSM(mgr);
  mController.reset(NEW CFSMController(Properties< SLdrFSMManager >().x8_, EntityGOC()->GetArea()->Random(),
                                       EntityGOC()->GetAreaAssetId(), 0));
  if (character != nullptr) {
    mAnimation.reset(NEW CAnimationControllerProxy(*EntityGOC(), *character, nullptr, mController.get(),
                                                   rstl::ncrc_ptr< IActorAnimFSMAccessors >(),
                                                   CAnimationController::EAnimationChannel(0), 1200.f, 1.f));
  }
  EntityGOC()->GetArea()->ConnectAreaLoadedCallback(
      TFunctorR< void, CStateManager& >(this, &CFSMManagerGOC::AreaLoadedCallback));
}

COMPONENT_TYPE_SOURCE(CFSMManagerGOC, 0x8832ea4d)

COMPONENT_INTERFACE_SOURCE(CFSMManagerGOC, 0x8832ea4d)

void CFSMManagerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CFSMManagerGOC::AreaLoadedCallback(CStateManager& mgr) {
  if (mController.get() != nullptr) {
    CFiniteStateMachineInstance& machine = mController->StateMachine();
    mController->Variables().ConnectToStateMachine(machine);
    mController->ApplyVariableOverrides(Properties< SLdrFSMManager >().x18_);
    SetupAnimStateMachine(machine);
    if (mAnimation.get() != nullptr) {
      mAnimation->SetupAnimStateMachine(machine);
    }
    for (const TSetupCallback& callback : mSetupCallbacks) {
      callback(machine);
    }
    if (IsReallyActive()) {
      mController->InitializeStateMachine(mgr, CFSMController::kSF_Yes);
    }
  }
}

void CFSMManagerGOC::SetupAnimStateMachine(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("OnAction"), SFSMTriggerConnection::TCallback(this, &CFSMManagerGOC::OnAction)},
      {FSM_NAME("HasActions"), SFSMTriggerConnection::TCallback(this, &CFSMManagerGOC::HasActions)},
      {FSM_NAME("OnTopAction"), SFSMTriggerConnection::TCallback(this, &CFSMManagerGOC::OnTopAction)},
      {FSM_NAME("OnTopActionPop"), SFSMTriggerConnection::TCallback(this, &CFSMManagerGOC::OnTopActionPop)},
      {FSM_NAME("TriggerIsEmpty"), SFSMTriggerConnection::TCallback(this, &CFSMManagerGOC::TriggerIsEmpty)},
      {FSM_NAME("IsObjectActive"), SFSMTriggerConnection::TCallback(this, &CFSMManagerGOC::IsObjectActive)},
      {FSM_NAME("IsObjectLinked"), SFSMTriggerConnection::TCallback(this, &CFSMManagerGOC::IsObjectLinked)},
      {FSM_NAME("CanThinkSleep"), SFSMTriggerConnection::TCallback(this, &CFSMManagerGOC::CanThinkSleep)},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));

  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("DoEvent"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::DoEvent)},
      {FSM_NAME("DoUniqueEvent"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::DoUniqueEvent)},
      {FSM_NAME("ClearEventHistory"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ClearEventHistory)},
      {FSM_NAME("PopTopAction"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::PopTopAction)},
      {FSM_NAME("ImportValue"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ImportValue)},
      {FSM_NAME("ExportValue"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ExportValue)},
      {FSM_NAME("SetPhase"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::SetPhase)},
      {FSM_NAME("GetPhase"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::GetPhase)},
      {FSM_NAME("RefreshPhaseResponders"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::RefreshPhaseResponders)},
      {FSM_NAME("ResetPhase"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ResetPhase)},
      {FSM_NAME("SetUseExternalTimeOnPhaseResponder"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::SetUseExternalTimeOnPhaseResponder)},
      {FSM_NAME("UpdateAnimationScale"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::UpdateAnimationRate)},
      {FSM_NAME("UpdateAnimationRate"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::UpdateAnimationRate)},
      {FSM_NAME("ResetValueToDefault"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ResetValueToDefault)},
      {FSM_NAME("DistFromPlayer"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::DistFromPlayer)},
      {FSM_NAME("DistBetween"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::DistBetween)},
      {FSM_NAME("AssignLink"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::AssignLink)},
      {FSM_NAME("ResetLinkToDefault"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ResetLinkToDefault)},
      {FSM_NAME("AssignEvent"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::AssignEvent)},
      {FSM_NAME("ResetEventToDefault"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ResetEventToDefault)},
      {FSM_NAME("ThinkSleep"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ThinkSleep)},
      {FSM_NAME("WakeThinkOnAction"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::WakeThinkOnAction)},
      {FSM_NAME("WakeThinkOnAnyAction"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::WakeThinkOnAnyAction)},
      {FSM_NAME("CreateList"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::CreateList)},
      {FSM_NAME("ListAddElement"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ListAddElement)},
      {FSM_NAME("ListElementAt"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ListElementAt)},
      {FSM_NAME("ListSize"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ListSize)},
      {FSM_NAME("ListClear"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::ListClear)},
      {FSM_NAME("BroadcastGlobal"), SFSMFunctionConnection::TCallback(this, &CFSMManagerGOC::BroadcastGlobal)},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));

  const SFSMStateConnection states[] = {
      {nullptr, FSM_CRC("MusicState"), SFSMStateConnection::TCallback(this, &CFSMManagerGOC::MusicState)},
  };
  machine.ConnectStates(states, sizeof(states) / sizeof(states[0]));
}

void CFSMManagerGOC::WakeUpFromThinkSleep() {
  if (mSleeping) {
    mSleeping = false;
    mThinkSlot.SetActive(true);
  }
}

bool CFSMManagerGOC::OnAction(CStateManager&, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerWithIntegerData* data = SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties)) {
    const EScriptAction action = {uint(data->mValue)};
    if (Properties< SLdrFSMManager >().x40_ && !(mCurrentAction == NScriptMsg::skNoAction)) {
      return mCurrentAction == action;
    }
    for (int i = 0; i < mActions.size(); ++i) {
      if (mActions[i] == action) {
        return true;
      }
    }
  }
  return false;
}

bool CFSMManagerGOC::HasActions(CStateManager&, const CFSMProperties&) const { return !mActions.empty(); }

bool CFSMManagerGOC::OnTopAction(CStateManager&, const CFSMProperties& properties) const {
  if (!mActions.empty()) {
    if (const SLdrFSMEditorTriggerWithIntegerData* data =
            SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties)) {
      return mActions[0].mValue == uint(data->mValue);
    }
  }
  return false;
}

bool CFSMManagerGOC::OnTopActionPop(CStateManager&, const CFSMProperties& properties) const {
  if (!mActions.empty()) {
    if (const SLdrFSMEditorTriggerWithIntegerData* data =
            SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties)) {
      if (mActions[0].mValue == uint(data->mValue)) {
        mActions.erase(mActions.begin(), mActions.begin() + 1);
        return true;
      }
    }
  }
  return false;
}

bool CFSMManagerGOC::TriggerIsEmpty(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerForLinkedObject* data = SLdrFSMEditorTriggerForLinkedObject::GetProperties(properties)) {
    if (const CTouchableTriggerGOC* trigger =
            find_linked< CTouchableTriggerGOC >(*this, mgr, EScriptLink{data->xc_}, mLinks, 0x3f069be4)) {
      return trigger->HasNoInhabitants();
    }
  }
  return true;
}

bool CFSMManagerGOC::IsObjectActive(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerForLinkedObject* data = SLdrFSMEditorTriggerForLinkedObject::GetProperties(properties)) {
    if (const CEntityGOC* entity = linked_entity(*this, mgr, data->xc_, mLinks)) {
      return entity->IsReallyActive();
    }
  }
  return false;
}

bool CFSMManagerGOC::IsObjectLinked(CStateManager& mgr, const CFSMProperties& properties) const {
  if (const SLdrFSMEditorTriggerForLinkedObject* data = SLdrFSMEditorTriggerForLinkedObject::GetProperties(properties)) {
    return linked_entity(*this, mgr, data->xc_, mLinks) != nullptr;
  }
  return false;
}

bool CFSMManagerGOC::CanThinkSleep(CStateManager&, const CFSMProperties&) const {
  return Properties< SLdrFSMManager >().x41_;
}

inline void CFSMManagerGOC::SendEvent(CStateManager& mgr, EScriptEvent event) {
  mLastEvent = event;
  const rstl::rc_ptr< const SLdrActionPayload > payload;
  for (const SConnection& connection : GetConnections()) {
    if (connection.mEvent == event) {
      QueueScriptMessagesForConnection(mgr, connection, payload, mOriginator);
    }
  }
}

void CFSMManagerGOC::DoEvent(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionWithIntegerData* data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    const EScriptEvent event = {uint(data->xc_)};
    const EScriptEvent* const other = mEvents.find(event);
    SendEvent(mgr, other != nullptr ? *other : event);
  }
}

void CFSMManagerGOC::DoUniqueEvent(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionWithIntegerData* data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    const EScriptEvent event = {uint(data->xc_)};
    if (!(event == mLastEvent)) {
      SendEvent(mgr, event);
    }
  }
}

void CFSMManagerGOC::ClearEventHistory(CStateManager&, const CFSMProperties&, float) { mLastEvent = NScriptMsg::skNoEvent; }

void CFSMManagerGOC::PopTopAction(CStateManager&, const CFSMProperties&, float) {
  if (!mActions.empty()) {
    mActions.erase(mActions.begin(), mActions.begin() + 1);
  }
}

void CFSMManagerGOC::ImportValue(CStateManager& mgr, const CFSMProperties& properties, float) {
  const SLdrFSMEditorImportValue_Cooked* const data = SLdrFSMEditorImportValue_Cooked::GetProperties(properties);
  if (data == nullptr) {
    return;
  }
  const uint link = data->x10_;
  if (const ITimerGOC* timer = linked_timer(*this, mgr, link, mLinks)) {
    mController->Variables().SetVar(data->xc_, timer->GetTime());
  } else if (const CCounterGOC* counter = linked_counter(*this, mgr, link, mLinks)) {
    mController->Variables().SetVar(data->xc_, float(counter->GetValue()));
  } else if (const CTimeKeyframeGOC* keyframe = linked_keyframe(*this, mgr, link, mLinks)) {
    mController->Variables().SetVar(data->xc_, keyframe->GetTime());
  } else if (const CInventoryItemGOC* item = linked_item(*this, mgr, link, mLinks)) {
    mController->Variables().SetVar(data->xc_, float(item->GetCurrentInventoryCount(mgr)));
  } else if (const CColorModifierGOC* color = linked_color(*this, mgr, link, mLinks)) {
    mController->Variables().SetVar(data->xc_, color->GetSplineValueAtCurrentTime());
  } else if (const CGenericSplineControlGOC* spline = linked_spline(*this, mgr, link, mLinks)) {
    mController->Variables().SetVar(data->xc_, spline->GetSplineValueAtCurrentTime());
  } else if (const CEnvironmentVarModifierGOC* variable = linked_variable(*this, mgr, link, mLinks)) {
    const rstl::optional_object< int > value = variable->GetValue(mgr);
    if (value.valid()) {
      mController->Variables().SetVar(data->xc_, float(*value));
    }
  } else if (const CEnvironmentVarQueryGOC* query =
                 find_linked< CEnvironmentVarQueryGOC >(*this, mgr, EScriptLink{link}, mLinks, 0x4c183ebb)) {
    const rstl::optional_object< int > value = query->GetEnvironmentVarValue(mgr);
    if (value.valid()) {
      mController->Variables().SetVar(data->xc_, float(*value));
    }
  } else if (const CBooleanGOC* boolean = linked_boolean(*this, mgr, link, mLinks)) {
    mController->Variables().SetVar(data->xc_, boolean->GetValue() ? 1.f : 0.f);
  }
}

void CFSMManagerGOC::ExportValue(CStateManager& mgr, const CFSMProperties& properties, float) {
  const SLdrFSMEditorExportValue_Cooked* const data = SLdrFSMEditorExportValue_Cooked::GetProperties(properties);
  if (data == nullptr) {
    return;
  }
  const uint link = data->x10_;
  if (const ITimerGOC* timer = linked_timer(*this, mgr, link, mLinks)) {
    const rstl::optional_object< float > value = mController->Variables().GetReal32FromVar(data->xc_);
    if (value.valid()) {
      const_cast< ITimerGOC* >(timer)->SetTime(*value, mgr);
    }
  } else if (const CCounterGOC* counter = linked_counter(*this, mgr, link, mLinks)) {
    const rstl::optional_object< float > value = mController->Variables().GetReal32FromVar(data->xc_);
    if (value.valid()) {
      const_cast< CCounterGOC* >(counter)->SetCount(mgr, to_int(*value), mOriginator, CCounterGOC::kQVOC_No);
    }
  } else if (const CTimeKeyframeGOC* keyframe = linked_keyframe(*this, mgr, link, mLinks)) {
    const rstl::optional_object< float > value = mController->Variables().GetReal32FromVar(data->xc_);
    if (value.valid()) {
      const_cast< CTimeKeyframeGOC* >(keyframe)->SetTime(*value);
    }
  } else if (const CInventoryItemGOC* item = linked_item(*this, mgr, link, mLinks)) {
    const rstl::optional_object< float > value = mController->Variables().GetReal32FromVar(data->xc_);
    if (value.valid()) {
      const_cast< CInventoryItemGOC* >(item)->SetCurrentInventoryCount(mgr, int(*value));
    }
  } else if (const CEnvironmentVarModifierGOC* variable = linked_variable(*this, mgr, link, mLinks)) {
    const rstl::optional_object< float > value = mController->Variables().GetReal32FromVar(data->xc_);
    if (value.valid()) {
      const_cast< CEnvironmentVarModifierGOC* >(variable)->SetValue(mgr, to_int(*value));
    }
  } else if (const CBooleanGOC* boolean = linked_boolean(*this, mgr, link, mLinks)) {
    const rstl::optional_object< float > value = mController->Variables().GetReal32FromVar(data->xc_);
    if (value.valid()) {
      const_cast< CBooleanGOC* >(boolean)->SetState(mgr, to_int(*value) != 0);
    }
  }
}

void CFSMManagerGOC::SetPhase(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorExportValue_Cooked* data = SLdrFSMEditorExportValue_Cooked::GetProperties(properties)) {
    if (CPhaseDriverUtil* driver = FindOrCreatePhaseDriverUtil(mgr, EScriptLink{data->x10_})) {
      const rstl::optional_object< float > phase = mController->Variables().GetReal32FromVar(data->xc_);
      if (phase.valid()) {
        driver->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
        driver->SetPhaseOnCachedEntries(mgr, *this, *phase, mOriginator, -1, CPhaseDriverUtil::TTags());
      }
    }
  }
}

void CFSMManagerGOC::GetPhase(CStateManager& mgr, const CFSMProperties& properties, float) {
  const SLdrFSMEditorImportValue_Cooked* const data = SLdrFSMEditorImportValue_Cooked::GetProperties(properties);
  if (data == nullptr) {
    return;
  }
  const uint link = data->x10_;
  if (const CGenericSplineControlGOC* spline = linked_spline(*this, mgr, link, mLinks)) {
    mController->Variables().SetVar(data->xc_, spline->GetSplineValueAtCurrentTime());
  } else if (const CColorModifierGOC* color = linked_color(*this, mgr, link, mLinks)) {
    mController->Variables().SetVar(data->xc_, color->GetSplineValueAtCurrentTime());
  } else if (const CSplineMotionGOC* motion =
                 find_linked< CSplineMotionGOC >(*this, mgr, EScriptLink{link}, mLinks, 0x2c4f2d31)) {
    const float duration = motion->GetDuration();
    if (!(__builtin_fabsf(duration) < 1e-5f)) {
      mController->Variables().SetVar(data->xc_, motion->GetTime() / duration);
    }
  }
}

void CFSMManagerGOC::RefreshPhaseResponders(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionForLinkedObject* data =
          SLdrFSMEditorFunctionForLinkedObject::GetProperties(properties)) {
    const EScriptLink link = {data->xc_};
    if (CPhaseDriverUtil* driver = FindOrCreatePhaseDriverUtil(mgr, link)) {
      driver->ClearCachedEntries();
      driver->AddCacheEntriesByLink(mgr, *this, link);
    }
  }
}

void CFSMManagerGOC::ResetPhase(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionForLinkedObject* data =
          SLdrFSMEditorFunctionForLinkedObject::GetProperties(properties)) {
    if (CPhaseDriverUtil* driver = FindOrCreatePhaseDriverUtil(mgr, EScriptLink{data->xc_})) {
      driver->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
    }
  }
}

void CFSMManagerGOC::SetUseExternalTimeOnPhaseResponder(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorExportValue_Cooked* data = SLdrFSMEditorExportValue_Cooked::GetProperties(properties)) {
    if (CPhaseDriverUtil* driver = FindOrCreatePhaseDriverUtil(mgr, EScriptLink{data->x10_})) {
      const rstl::optional_object< float > use = mController->Variables().GetReal32FromVar(data->xc_);
      if (use.valid()) {
        driver->SetUseExternalTimeOnCachedEntries(mgr, *this, *use != 0.f, -1, CPhaseDriverUtil::TTags());
      }
    }
  }
}

void CFSMManagerGOC::UpdateAnimationRate(CStateManager& mgr, const CFSMProperties& properties, float) {
  const SLdrFSMEditorExportValue_Cooked* const data = SLdrFSMEditorExportValue_Cooked::GetProperties(properties);
  if (data == nullptr) {
    return;
  }
  const rstl::optional_object< float > rate = mController->Variables().GetReal32FromVar(data->xc_);
  if (!rate.valid()) {
    return;
  }
  CChar* character = nullptr;
  if (const CEntityGOC* entity = linked_entity(*this, mgr, data->x10_, mLinks)) {
    if (CAnimationControllerGOC* animation =
            FindComponent< CAnimationControllerGOC >(mgr, *entity, kAnimationControllerType)) {
      animation->AnimationController().MultiplyPlaybackRateForPrototyping(*rate);
      return;
    }
    character = CharacterForComponent(entity->GetUniqueId(), mgr);
  }
  if (character == nullptr) {
    character = CharacterForFSM(mgr);
  }
  if (character != nullptr) {
    SetAnimRate(character, *rate);
  }
}

void CFSMManagerGOC::ResetValueToDefault(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorResetValueToDefault* data = SLdrFSMEditorResetValueToDefault::GetProperties(properties)) {
    mController->Variables().ResetVariable(data->xc_, mController->StateMachine());
    for (const SLdrFSMVariableOverride& override : Properties< SLdrFSMManager >().x18_) {
      if (override.mVariable.GetValue() == data->xc_) {
        if (mController->Variables().GetReal32FromVar(data->xc_).valid()) {
          mController->Variables().OverrideVar(data->xc_, override.mValue, mController->StateMachine());
        }
        return;
      }
    }
  }
}

// Who stands for it, if that one is active. The name is a guess.
static inline const CEntityGOC* representative_of(const CEntityGOC& entity, const CStateManager& mgr) {
  const CEntityGOC* const other = NGOCUtils::GetRepresentativeEntity(entity.GetUniqueId(), mgr);
  return other != nullptr && other->IsReallyActive() ? other : &entity;
}

static inline float length_of(const CVector3f& v, bool ignoreHeight) {
  return ignoreHeight ? CVector2f(v.GetX(), v.GetZ()).Magnitude() : v.Magnitude();
}

void CFSMManagerGOC::DistFromPlayer(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorDistFromPlayer* data = SLdrFSMEditorDistFromPlayer::GetProperties(properties)) {
    const CEntityGOC* const entity = linked_entity(*this, mgr, data->x10_, mLinks);
    const CEntityGOC* const player = entity != nullptr ? mgr.GameData()->GetPlayer() : nullptr;
    if (player == nullptr) {
      mController->Variables().SetVar(data->xc_, FLT_MAX);
      return;
    }
    const CEntityGOC* const other = representative_of(*entity, mgr);
    const CVector3f delta = player->Placement().mTranslation - other->Placement().mTranslation;
    mController->Variables().SetVar(data->xc_, length_of(delta, data->x14_));
  }
}

void CFSMManagerGOC::DistBetween(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorDistBetween* data = SLdrFSMEditorDistBetween::GetProperties(properties)) {
    const uint otherLink = data->x14_;
    const CEntityGOC* const first = linked_entity(*this, mgr, data->x10_, mLinks);
    const CEntityGOC* const second = first != nullptr ? linked_entity(*this, mgr, otherLink, mLinks) : nullptr;
    if (second == nullptr) {
      mController->Variables().SetVar(data->xc_, FLT_MAX);
      return;
    }
    const CVector3f from = representative_of(*first, mgr)->Placement().mTranslation;
    const CVector3f delta = from - representative_of(*second, mgr)->Placement().mTranslation;
    mController->Variables().SetVar(data->xc_, length_of(delta, data->x18_));
  }
}

void CFSMManagerGOC::AssignLink(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorAssignLink* data = SLdrFSMEditorAssignLink::GetProperties(properties)) {
    mLinks.assign(EScriptLink{data->xc_}, EScriptLink{data->x10_});
  }
}

void CFSMManagerGOC::ResetLinkToDefault(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorResetLinkToDefault* data = SLdrFSMEditorResetLinkToDefault::GetProperties(properties)) {
    mLinks.erase(EScriptLink{data->xc_});
  }
}

void CFSMManagerGOC::AssignEvent(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorAssignEvent* data = SLdrFSMEditorAssignEvent::GetProperties(properties)) {
    mEvents.assign(EScriptEvent{data->xc_}, EScriptEvent{data->x10_});
  }
}

void CFSMManagerGOC::ResetEventToDefault(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorResetEventToDefault* data = SLdrFSMEditorResetEventToDefault::GetProperties(properties)) {
    mEvents.erase(EScriptEvent{data->xc_});
  }
}

void CFSMManagerGOC::ThinkSleep(CStateManager&, const CFSMProperties&, float) {
  if (Properties< SLdrFSMManager >().x41_ && !mSleeping) {
    mSleeping = true;
    mThinkSlot.SetActive(false);
  }
}

void CFSMManagerGOC::WakeThinkOnAction(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorTriggerWithIntegerData* data = SLdrFSMEditorTriggerWithIntegerData::GetProperties(properties)) {
    // Every action the editor offers is one of them.
    const TActionBit* const at =
        rstl::binary_find(static_cast< const TActionBit* >(skActionBits), static_cast< const TActionBit* >(skActionBits + kAB_Count),
                          EScriptAction{uint(data->mValue)}, rstl::pair_sorter_finder< TActionBit, rstl::less< EScriptAction > >());
    mWakeActions.set(at->second);
  }
}

void CFSMManagerGOC::WakeThinkOnAnyAction(CStateManager&, const CFSMProperties&, float) { mWakeActions.set_all(); }

void CFSMManagerGOC::CreateList(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionWithIntegerPairData* data =
          SLdrFSMEditorFunctionWithIntegerPairData::GetProperties(properties)) {
    const uint list = uint(data->xc_);
    const uint capacity = uint(data->x10_);
    if (mLists.find_sorted(list) == nullptr) {
      mLists.insert_sorted(list, rstl::vector< float >());
      mLists.find_sorted(list)->reserve(capacity);
    }
  }
}

void CFSMManagerGOC::ListAddElement(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionInt1Variable1* data = SLdrFSMEditorFunctionInt1Variable1::GetProperties(properties)) {
    const uint list = data->xc_;
    const rstl::optional_object< float > value = mController->Variables().GetReal32FromVar(data->x10_);
    if (value.valid()) {
      rstl::vector< float >* const items = mLists.find_sorted(list);
      if (items != nullptr && items->size() < items->capacity()) {
        items->push_back(*value);
      }
    }
  }
}

void CFSMManagerGOC::ListElementAt(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionInt1Variable1Variable2* data =
          SLdrFSMEditorFunctionInt1Variable1Variable2::GetProperties(properties)) {
    const uint list = data->xc_;
    const uint to = data->x14_;
    const rstl::optional_object< float > index = mController->Variables().GetReal32FromVar(data->x10_);
    if (index.valid()) {
      if (const rstl::vector< float >* items = mLists.find_sorted(list)) {
        mController->Variables().SetVar(to, (*items)[to_int(*index)]);
      }
    }
  }
}

void CFSMManagerGOC::ListSize(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionInt1Variable1* data = SLdrFSMEditorFunctionInt1Variable1::GetProperties(properties)) {
    if (const rstl::vector< float >* items = mLists.find_sorted(data->xc_)) {
      mController->Variables().SetVar(data->x10_, float(uint(items->size())));
    }
  }
}

void CFSMManagerGOC::ListClear(CStateManager&, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionWithIntegerData* data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    if (rstl::vector< float >* items = mLists.find_sorted(uint(data->xc_))) {
      items->clear();
    }
  }
}

void CFSMManagerGOC::BroadcastGlobal(CStateManager& mgr, const CFSMProperties& properties, float) {
  if (const SLdrFSMEditorFunctionWithDataEnumValue* data =
          SLdrFSMEditorFunctionWithDataEnumValue::GetProperties(properties)) {
    EntityGOC()->GetArea()->PingDataEnum(mgr, data->xc_, NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
  }
}

void CFSMManagerGOC::MusicState(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float) {
  const SLdrFSMEditorMusicState* const data = SLdrFSMEditorMusicState::GetProperties(properties);
  if (msg != kFSM_Activate || data == nullptr) {
    return;
  }
  typedef TSLdrVector< SLdrMixStateTransitionData > TTransitions;
  const TTransitions* transitions = nullptr;
  if (data->x20_ != 0) {
    if (const CMusicStateTransitionDataGOC* component =
            find_linked< CMusicStateTransitionDataGOC >(*this, mgr, EScriptLink{data->x20_}, mLinks, 0xa86001c4)) {
      transitions = &component->GetTransitions();
    }
  }
  const TTransitions none;
  mgr.MusicManager()->RequestTransition(mgr, mUniqueId, NMusicManager::EMixState(data->xc_.GetValue()),
                                        transitions != nullptr ? *transitions : none,
                                        NMusicManager::ESynchronization(data->x14_.GetValue()), data->x1c_,
                                        CMusicManager::kSP_No);
}

void CFSMManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  if (active && mController.get() != nullptr) {
    if (!mController->IsInitialized() || !mController->StateMachine().IsInitialized()) {
      mController->InitializeStateMachine(mgr, CFSMController::kSF_Yes);
    }
  }
}

void CFSMManagerGOC::QueueActionForProcessing(const CScriptMsg& msg, EActionBit bit) {
  if (mSleeping && mWakeActions.test(bit)) {
    WakeUpFromThinkSleep();
  }
  if (IsReallyActive() && !mSleeping) {
    mOriginator = msg.GetOriginator();
    if (mActions.size() < 32) {
      mActions.push_back(msg.GetAction());
    }
  }
}

void CFSMManagerGOC::SetAnimRate(CChar* character, float rate) {
  const bool paused = character->GetPauseAnimation();
  const bool stop = __builtin_fabsf(rate) < skSmallestRate;
  if (!paused && stop) {
    character->SetPauseAnimation(true);
  } else if (paused && !stop) {
    character->SetPauseAnimation(false);
  }
  mAnimRate = rate;
  if (rate > 0.f) {
    character->SetPlaybackRate(rate);
  }
}

void CFSMManagerGOC::ConnectSetupAnimStateMachine(const TSetupCallback& callback) {
  rstl::reserve_by_doubling(mSetupCallbacks, ulong(long(mSetupCallbacks.size()) + 1), 1);
  mSetupCallbacks.push_back(callback);
}

void CFSMManagerGOC::SetParameterDataRemapFunctor(const CAnimationController::TParameterDataRemapFunctor& functor) {
  if (mAnimation.get() != nullptr) {
    mAnimation->GetController().SetParameterDataRemapFunctor(functor);
  }
}

void CFSMManagerGOC::OnAction_Reserved3(CStateManager& mgr, const CScriptMsg& msg) {}

void CFSMManagerGOC::OnAction_Reserved7(CStateManager& mgr, const CScriptMsg& msg) {}

void CFSMManagerGOC::OnAction_Reserved6(CStateManager& mgr, const CScriptMsg& msg) {}

void CFSMManagerGOC::OnAction_Reserved2(CStateManager& mgr, const CScriptMsg& msg) {}

void CFSMManagerGOC::OnAction_Reserved5(CStateManager& mgr, const CScriptMsg& msg) {}

void CFSMManagerGOC::OnAction_Reserved1(CStateManager& mgr, const CScriptMsg& msg) {}

void CFSMManagerGOC::OnAction_Reserved9(CStateManager& mgr, const CScriptMsg& msg) {}

void CFSMManagerGOC::OnAction_Reserved8(CStateManager& mgr, const CScriptMsg& msg) {}

void CFSMManagerGOC::OnAction_Reserved4(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CFSMManagerGOC)
COMPONENT_SIZE(CFSMManagerGOC)
