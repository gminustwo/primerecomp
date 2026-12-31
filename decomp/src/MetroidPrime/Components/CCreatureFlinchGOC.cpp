#include "MetroidPrime/Components/CCreatureFlinchGOC.hpp"

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/Animation/CPASAnimState.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASAnimation.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureFlinch.hpp"

// The name is a guess.
static inline CDamageDescriptor NoDamage() {
  return CDamageDescriptor(CDamageDescriptor::kDS_Invalid, NDamageType::TDamageTypes(), 0, CDataEnumValue::Invalid(),
                           CDataEnumValue::Invalid(), -1, -1);
}

COMPONENT_CASTS_SOURCE(CCreatureFlinchGOC, 0x874aa246)

COMPONENT_TYPE_SOURCE(CCreatureFlinchGOC, 0x874aa246)

void CCreatureFlinchGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CCreatureFlinchGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureFlinchGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CCreatureFlinchGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CCreatureFlinchGOC::CCreatureFlinchGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(this, &CCreatureFlinchGOC::Think)
, mAnimationControllerId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mBaseId(kInvalidUniqueId)
, mFlinchType(1)
, mAnim(-1)
, mDistanceMoved(0.f)
, mImpactPosition(CVector3f::skZeroVector)
, mMovesBack(false)
, mAttackerId(kInvalidUniqueId)
, mDamage(NoDamage()) {
  const SLdrCreatureFlinch& properties = Properties< SLdrCreatureFlinch >();
  if (properties.x88_ && properties.x89_) {
    mMovementVulnerability.emplace(properties.mDamageVulnerability);
  }
}

void CCreatureFlinchGOC::Think(CStateManager& mgr, float dt) {
  if (mAnim == -1) {
    return;
  }
  if (!AnimControllerGOC(mgr)->GetAnimationController().GetChar().IsSecondaryAnimationActive(mAnim)) {
    mAnim = -1;
    return;
  }
  if (mMovesBack) {
    const SLdrCreatureFlinch& properties = Properties< SLdrCreatureFlinch >();
    if (mDistanceMoved < properties.x80_) {
      const float step = CMath::FastMin(AsReal(properties.x84_) * dt, properties.x80_ - mDistanceMoved);
      MovementGOC(mgr)->MoveOR(mgr, step * CVector3f::skBackVector);
      mDistanceMoved += step;
    }
  }
}

void CCreatureFlinchGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (CacheComponentIds()) {
    ConnectCreatureFunctors(mgr);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

bool CCreatureFlinchGOC::CacheComponentIds() {
  mAnimationControllerId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_AnimationController));
  if (mAnimationControllerId == kInvalidUniqueId) {
    return false;
  }
  mMovementId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureMovement));
  if (mMovementId == kInvalidUniqueId) {
    return false;
  }
  mBaseId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreatureBase));
  return mBaseId != kInvalidUniqueId;
}

void CCreatureFlinchGOC::ConnectCreatureFunctors(CStateManager& mgr) {
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, *EntityGOC(), kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureFlinchGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, *EntityGOC(), kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureFlinchGOC::ConnectFSM}, CFSMControllerGOC::EConnectFSMPriority(13));
  }
  if (CCreatureRulesGOC* const rules = FindComponent< CCreatureRulesGOC >(mgr, *EntityGOC(), kGOC_CreatureRules)) {
    rules->ConnectKnockbackReaction({this, &CCreatureFlinchGOC::CacheKnockbackInfo});
  }
}

NGeneration::EResetResult CCreatureFlinchGOC::ResetForGeneration(CStateManager& mgr,
                                                                 const NGeneration::SGenerateOptions& options) {
  if (CacheComponentIds()) {
    ResetState();
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  return NGeneration::EResetResult(0);
}

void CCreatureFlinchGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  ResetState();
}

void CCreatureFlinchGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("StartFlinch"), {this, &CCreatureFlinchGOC::StartFlinch}},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCreatureFlinchGOC::CacheKnockbackInfo(const CStateManager& mgr, const CVector3f& position, TUniqueId attacker,
                                            NContactUtils::EContactZone zone, const CDamageInfo& damage) {
  mImpactPosition = position;
  mAttackerId = attacker;
  mDamage = damage;
}

CCreatureMovementGOC* CCreatureFlinchGOC::MovementGOC(CStateManager& mgr) const {
  return CCreatureMovementGOC::CastToPtr(mgr.ObjectManager().ComponentById(mMovementId));
}

void CCreatureFlinchGOC::SetFlinchType(NCreaturePasDefs::EFlinchType type) {
  mFlinchType = type;
}

void CCreatureFlinchGOC::StartFlinch(CStateManager& mgr, const CFSMProperties& properties, const float dt) {
  if (const SLdrFSMEditorFunctionWithPASAnimation* const data =
          SLdrFSMEditorFunctionWithPASAnimation::GetProperties(properties)) {
    CAnimationController& controller = AnimControllerGOC(mgr)->AnimationController();
    const rstl::optional_object< CFSMParameterData > remapped = controller.ParameterRemap(mgr, data->mParameters);
    if (remapped.valid()) {
      StartFlinch(mgr, controller.GetChar().FindBestPASAnimation(
                           CPASAnimParmData(data->mParameters.GetStateId(), remapped->GetParms()),
                           EntityGOC()->GetArea()->Random(), -1));
    }
  }
}

void CCreatureFlinchGOC::StartFlinch(CStateManager& mgr, const CPASSearchResult& found) {
  if (found.second == -1) {
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  AnimControllerGOC(mgr)->AnimationController().GetChar().PlayAnim(CAnimPlaybackParms(found.second, false));
  mAnim = found.second;
  mDistanceMoved = 0.f;
  mMovesBack = Properties< SLdrCreatureFlinch >().x88_;
  if (Properties< SLdrCreatureFlinch >().x89_ && mMovementVulnerability.valid()) {
    mMovesBack &= mMovementVulnerability->IsHurtBy(mDamage);
  }
  if (Properties< SLdrCreatureFlinch >().x8b_ && mAttackerId != kInvalidUniqueId && mImpactPosition.IsNormalizable()) {
    const CVector3f position = entity.Placement().mTransform.GetTranslation();
    MovementGOC(mgr)->Teleport(
        mgr, CTransform4f::LookAt(position, position - mImpactPosition, CVector3f::skUpVector, 1.9073486e-06f),
        CPhysicsObject::ERetainPrevious(1));
    mAttackerId = kInvalidUniqueId;
  }
}

CAnimationControllerGOC* CCreatureFlinchGOC::AnimControllerGOC(CStateManager& mgr) const {
  return CAnimationControllerGOC::CastToPtr(mgr.ObjectManager().ComponentById(mAnimationControllerId));
}

bool CCreatureFlinchGOC::ShouldClipMovementToLedges() const {
  return mAnim != -1 && mMovesBack && Properties< SLdrCreatureFlinch >().x8a_;
}

CCreatureBaseGOC* CCreatureFlinchGOC::CreatureBaseGOC(CStateManager& mgr) const {
  return CCreatureBaseGOC::CastToPtr(mgr.ObjectManager().ComponentById(mBaseId));
}

CCreatureFlinchGOC::~CCreatureFlinchGOC() {}

inline void CCreatureFlinchGOC::ResetState() {
  mFlinchType = 1;
  mAnim = -1;
  mDistanceMoved = 0.f;
  mImpactPosition = CVector3f::skZeroVector;
  mAttackerId = kInvalidUniqueId;
  mDamage = NoDamage();
}

COMPONENT_CONSTRUCT(CCreatureFlinchGOC)
COMPONENT_SIZE(CCreatureFlinchGOC)
