#include "MetroidPrime/BodyState/CABSIdleMP1.hpp"

#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "MetroidPrime/BodyState/CBodyControllerMP1.hpp"
#include "MetroidPrime/BodyState/CBodyStateCmdMgrMP1.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/TCastTo.hpp"

pas::EAnimationState CABSIdleMP1::UpdateBody(float dt, CBodyControllerMP1& bc, CStateManager& mgr) {
  return GetBodyStateTransition(dt, bc);
}

pas::EAnimationState CABSIdleMP1::GetBodyStateTransition(float dt, CBodyControllerMP1& bc) const {
  CBodyStateCmdMgrMP1& commandMgr = bc.CommandMgr();
  if (commandMgr.GetCmd(kBSC_AdditiveReaction))
    return pas::kAS_AdditiveReaction;
  if (commandMgr.GetCmd(kBSC_AdditiveFlinch))
    return pas::kAS_AdditiveFlinch;
  if (commandMgr.GetCmd(kBSC_AdditiveAim))
    return pas::kAS_AdditiveAim;
  return pas::kAS_Invalid;
}

void CABSIdleMP1::Start(CBodyControllerMP1& p1, CStateManager& mgr) {}

void CABSIdleMP1::Shutdown(CBodyControllerMP1& p1) {}
