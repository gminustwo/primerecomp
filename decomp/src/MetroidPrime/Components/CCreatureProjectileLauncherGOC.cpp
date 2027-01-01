#include "MetroidPrime/Components/CCreatureProjectileLauncherGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureAimingGOC.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CLineOfSightGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureProjectileLauncher.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileLauncherTargetInaccuracyPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileTypeEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/STypedefInterfaceProperties.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector.hpp"

static const NScriptMsg::EScriptEvent skLaunchByType = {0xa607c6e7};
static const NScriptMsg::EScriptEvent skLaunchByAction = {0x8b60a4fb};

static const int skFirstLaunchEvent = 0x4e34; // of the animation, for the first type

COMPONENT_CASTS_SOURCE(CCreatureProjectileLauncherGOC, 0xde991e1e)

COMPONENT_TYPE_SOURCE(CCreatureProjectileLauncherGOC, 0xde991e1e)

void CCreatureProjectileLauncherGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureProjectileLauncherGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CCreatureProjectileLauncherGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreatureProjectileLauncherGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x0e91b819:
    OnAction_SetRangedTargetInaccuracyType(mgr, msg, PayloadOf< SLdrProjectileLauncherTargetInaccuracyPayload >(msg));
    break;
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
  }
}

void CCreatureProjectileLauncherGOC::OnAction_SetRangedTargetInaccuracyType(
    CStateManager& mgr, const CScriptMsg& msg, const SLdrProjectileLauncherTargetInaccuracyPayload& payload) {
  SetInaccuracyTargetType(
      NProjectileLauncher::EProjectileLauncherTargetInaccuracy(payload.mProjectileLauncherTargetInaccuracy));
}

CCreatureProjectileLauncherGOC::CCreatureProjectileLauncherGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mAnimationControllerId(kInvalidUniqueId)
, mTargetingId(kInvalidUniqueId)
, mLineOfSightId(kInvalidUniqueId)
, mAimingId(kInvalidUniqueId)
, mDeployActionBehaviorId(kInvalidUniqueId)
, mTargetInaccuracy(NProjectileLauncher::EProjectileLauncherTargetInaccuracy(
      Properties< SLdrCreatureProjectileLauncher >().mProjectileLauncherTargetInaccuracy))
, mOverrideProjectileType() {
  rstl::auto_ptr< IProjectileInaccuracy > made = IProjectileInaccuracy::BuildFromScriptData(
      InterfaceOf< SLdrIProjectileInaccuracy >(Properties< SLdrCreatureProjectileLauncher >().x8_));
  if (made.owns()) {
    mInaccuracy = rstl::ncrc_ptr< IProjectileInaccuracy >(made.release());
  }
}

CCreatureProjectileLauncherGOC::~CCreatureProjectileLauncherGOC() {}

// It goes on when the creature can't target anything.
void CCreatureProjectileLauncherGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IProjectileInaccuracy* const inaccuracy = mInaccuracy.get()) {
    inaccuracy->Initialize(mgr, GetUniqueId());
  }
  if (!SetupRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  const CEntityGOC& entity = *EntityGOC();
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureProjectileLauncherGOC::ConnectFSM},
                                  CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureProjectileLauncherGOC::Reset});
  }
  AddAnimationUserEventHandlers(mgr);
}

bool CCreatureProjectileLauncherGOC::SetupRequiredComponents(const CStateManager& mgr) {
  mTargetingId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureTargeting));
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  mDeployActionBehaviorId =
      EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureDeployActionBehavior));
  mLineOfSightId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_LineOfSight));
  return mTargetingId != kInvalidUniqueId;
}

void CCreatureProjectileLauncherGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("LaunchProjectileType"), {this, &CCreatureProjectileLauncherGOC::LaunchProjectileType}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreatureProjectileLauncherGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mTargetInaccuracy = NProjectileLauncher::EProjectileLauncherTargetInaccuracy(
      Properties< SLdrCreatureProjectileLauncher >().mProjectileLauncherTargetInaccuracy);
  mOverrideProjectileType = TFunctorR< const int, const CStateManager& >();
  if (IProjectileInaccuracy* const inaccuracy = mInaccuracy.get()) {
    inaccuracy->Reset(mgr);
  }
}

void CCreatureProjectileLauncherGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  if (CAnimationControllerGOC* const animation =
          const_cast< CAnimationControllerGOC* >(GetAnimationControllerComponent(mgr))) {
    CAnimationUserEventRouter& router = animation->UserEventRouter();
    router.AddHandler(0x4e34, {this, &CCreatureProjectileLauncherGOC::HandleLaunchProjectileType});
    router.AddHandler(0x4e35, {this, &CCreatureProjectileLauncherGOC::HandleLaunchProjectileType});
    router.AddHandler(0x4e36, {this, &CCreatureProjectileLauncherGOC::HandleLaunchProjectileType});
    router.AddHandler(0x4e37, {this, &CCreatureProjectileLauncherGOC::HandleLaunchProjectileType});
    router.AddHandler(0x4e38, {this, &CCreatureProjectileLauncherGOC::HandleLaunchProjectileType});
    router.AddHandler(0x4e3b, {this, &CCreatureProjectileLauncherGOC::HandleLaunchProjectileForActionId});
  }
}

NGeneration::EResetResult
CCreatureProjectileLauncherGOC::ResetForGeneration(CStateManager& mgr, const NGeneration::SGenerateOptions& options) {
  if (!SetupRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  } else {
    if (IProjectileInaccuracy* const inaccuracy = mInaccuracy.get()) {
      inaccuracy->Initialize(mgr, GetUniqueId());
    }
    Reset(mgr, NResetObject::SResetContext(0));
  }
  return NGeneration::EResetResult(0);
}

void CCreatureProjectileLauncherGOC::ResetAccuracyBoost() {
  if (IProjectileInaccuracy* const inaccuracy = mInaccuracy.get()) {
    inaccuracy->ResetAccuracyBoost();
  }
}

void CCreatureProjectileLauncherGOC::LaunchProjectileType(CStateManager& mgr, const CFSMProperties& properties,
                                                          const float dt) {
  if (const SLdrFSMEditorFunctionWithIntegerData* const data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    CTransform4f xf = EntityGOC()->Placement().mTransform;
    if (const CCreatureAimingGOC* const aiming = GetCreatureAimingGOC(mgr)) {
      xf = aiming->GetCurrentAimTransformWR(mgr);
    }
    LaunchProjectile(mgr, xf, data->xc_);
  }
}

const CCreatureAimingGOC* CCreatureProjectileLauncherGOC::GetCreatureAimingGOC(const CStateManager& mgr) const {
  return CCreatureAimingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAimingId));
}

void CCreatureProjectileLauncherGOC::LaunchProjectile(CStateManager& mgr, const CTransform4f& xf, const int type) {
  const SConnectionRange connections = GetConnectionRange(skLaunchByType, ETypedefInterfaceType(0x90c7584d));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (static_cast< const SLdrProjectileTypeEventCriteria& >(*it->mCriteria).x8_ == type) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                       NScriptMsg::SOriginator(GetUniqueId(), xf));
    }
  }
}

void CCreatureProjectileLauncherGOC::LaunchProjectile(CStateManager& mgr, const int node, const int type) {
  if (const CAnimationControllerGOC* const animation = GetAnimationControllerComponent(mgr)) {
    LaunchProjectile(mgr, animation->GetAnimationController().GetChar().GetTransform(node).AsOrthonormalized(), type);
  }
}

void CCreatureProjectileLauncherGOC::HandleLaunchProjectileType(CStateManager& mgr, const CAnimUserNotify& notify) {
  const int type = mOverrideProjectileType ? mOverrideProjectileType(mgr) : notify.GetType() - (skFirstLaunchEvent - 1);
  const int node = notify.GetNode();
  SetAimBias(notify.GetNameCRC());
  LaunchProjectile(mgr, node, type);
}

void CCreatureProjectileLauncherGOC::HandleLaunchProjectileForActionId(CStateManager& mgr,
                                                                       const CAnimUserNotify& notify) {
  if (const CCreatureDeployActionBehaviorGOC* const deploy = GetCreatureDeployActionBehaviorGOC(mgr)) {
    const CDataEnumValue& action = deploy->GetCurrentAction()->GetCommonActionData().mAction;
    const int node = notify.GetNode();
    SetAimBias(notify.GetNameCRC());
    LaunchProjectileForActionId(mgr, node, action);
  }
}

void CCreatureProjectileLauncherGOC::SetAimBias(const uint bias) {
  if (IProjectileInaccuracy* const inaccuracy = mInaccuracy.get()) {
    inaccuracy->SetAimBias(bias);
  }
}

const CCreatureDeployActionBehaviorGOC*
CCreatureProjectileLauncherGOC::GetCreatureDeployActionBehaviorGOC(const CStateManager& mgr) const {
  return CCreatureDeployActionBehaviorGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mDeployActionBehaviorId));
}

void CCreatureProjectileLauncherGOC::LaunchProjectileForActionId(CStateManager& mgr, const int node,
                                                                 const CDataEnumValue& action) {
  if (const CAnimationControllerGOC* const animation = GetAnimationControllerComponent(mgr)) {
    LaunchProjectileForActionId(
        mgr, animation->GetAnimationController().GetChar().GetTransform(node).AsOrthonormalized(), action);
  }
}

void CCreatureProjectileLauncherGOC::LaunchProjectileForActionId(CStateManager& mgr, const CTransform4f& xf,
                                                                 const CDataEnumValue& action) {
  const SConnectionRange connections = GetConnectionRange(skLaunchByAction, ETypedefInterfaceType(0xa62a133d));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_ == action) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                       NScriptMsg::SOriginator(GetUniqueId(), xf));
    }
  }
}

const CAnimationControllerGOC*
CCreatureProjectileLauncherGOC::GetAnimationControllerComponent(const CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId));
}

bool CCreatureProjectileLauncherGOC::CanUseInaccuracyForTarget(const CStateManager& mgr, const TUniqueId id) const {
  switch (mTargetInaccuracy) {
  case NProjectileLauncher::kPLT_NotLinked:
    return !TargetIsLinked(mgr, id);
  case NProjectileLauncher::kPLT_Linked:
    return TargetIsLinked(mgr, id);
  case NProjectileLauncher::kPLT_None:
    return false;
  default:
    return true;
  }
}

bool CCreatureProjectileLauncherGOC::TargetIsLinked(const CStateManager& mgr, const TUniqueId id) const {
  const rstl::vector< TUniqueId >& linked = GetCreatureTargetingGOC(mgr)->GetLinkedTargets();
  return rstl::find(linked.begin(), linked.end(), id) != linked.end();
}

const CCreatureTargetingGOC* CCreatureProjectileLauncherGOC::GetCreatureTargetingGOC(const CStateManager& mgr) const {
  return CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId));
}

bool CCreatureProjectileLauncherGOC::AdjustArcProjectileUsingInaccuracy(CStateManager& mgr, const CVector3f& up,
                                                                        const CVector3f& origin, const float gravity,
                                                                        CVector3f& velocity, CVector3f& target) {
  if (Properties< SLdrCreatureProjectileLauncher >().x98_ &&
      CanUseInaccuracyForTarget(mgr, GetCreatureTargetingGOC(mgr)->GetTargetId())) {
    if (IProjectileInaccuracy* const inaccuracy = mInaccuracy.get()) {
      return inaccuracy->AdjustProjectile(mgr, up, origin, gravity, velocity, target);
    }
  }
  return false;
}

void CCreatureProjectileLauncherGOC::SetInaccuracyTargetType(
    const NProjectileLauncher::EProjectileLauncherTargetInaccuracy type) {
  mTargetInaccuracy = type;
  ResetAccuracyBoost();
}

void CCreatureProjectileLauncherGOC::ConnectOverrideProjectileTypeFunctor(
    const TFunctorR< const int, const CStateManager& >& callback) {
  mOverrideProjectileType = callback;
}

const CLineOfSightGOC* CCreatureProjectileLauncherGOC::GetLineOfSightGOC(const CStateManager& mgr) const {
  return CLineOfSightGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mLineOfSightId));
}

COMPONENT_CONSTRUCT(CCreatureProjectileLauncherGOC)
COMPONENT_SIZE(CCreatureProjectileLauncherGOC)
