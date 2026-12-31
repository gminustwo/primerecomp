#include "MetroidPrime/Components/CTriggerProgressionVolumeGOC.hpp"

#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTriggerProgressionVolume.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skStartedMoving = {0x3e7edaae};
static const NScriptMsg::EScriptEvent skStoppedMoving = {0xc28cfe9f};
static const NScriptMsg::EScriptLink skPathControlLink = {0x175c1438};
static const NScriptMsg::EScriptLink skTriggerLink = {0x770debe8};
static const NScriptMsg::EScriptLink skPhaseLink = {0xdb056a5e};
static const ELdrTriggerProgressionType skAlongPath = ELdrTriggerProgressionType(0);
static const ELdrTriggerProgressionType skIntoSphere = ELdrTriggerProgressionType(1);
static const ELdrTriggerProgressionType skThroughBox = ELdrTriggerProgressionType(2);
static const float skMinDistance = 0.001f;

COMPONENT_CASTS_SOURCE(CTriggerProgressionVolumeGOC, 0x780e031e)

COMPONENT_TYPE_SOURCE(CTriggerProgressionVolumeGOC, 0x780e031e)

COMPONENT_INTERFACE_SOURCE(CTriggerProgressionVolumeGOC, 0x780e031e)

void CTriggerProgressionVolumeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CTriggerProgressionVolumeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CTriggerProgressionVolumeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CTriggerProgressionVolumeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CTriggerProgressionVolumeGOC::CTriggerProgressionVolumeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CTriggerProgressionVolumeGOC::Think)
, mPathControlId(kInvalidUniqueId)
, mTriggerId(kInvalidUniqueId)
, mPhase(AsReal(Properties< SLdrTriggerProgressionVolume >().mTriggerProgressionPhase.x68_))
, mTargetPhase(AsReal(Properties< SLdrTriggerProgressionVolume >().mTriggerProgressionPhase.x68_))
, mMoving(false) {}

CTriggerProgressionVolumeGOC::~CTriggerProgressionVolumeGOC() {}

void CTriggerProgressionVolumeGOC::Think(CStateManager& mgr, float dt) {
  bool inhabited = false;
  if (const CTouchableTriggerGOC* const trigger = GetTouchableTrigger(mgr)) {
    if (trigger->HasNoInhabitants()) {
      const SLdrTriggerProgressionPhase& phase =
          Properties< SLdrTriggerProgressionVolume >().mTriggerProgressionPhase;
      if (phase.x6e_) {
        mTargetPhase = AsReal(phase.x68_);
      }
    } else {
      const CGameObjectComponent* const inhabitant =
          mgr.GetObjectManager().GetComponentById(trigger->GetInhabitants().front().mEntityId);
      if (inhabitant != nullptr) {
        if (const CEntityGOC* const entity = inhabitant->EntityGOC()) {
          const float phase = GetProgressionPhase(mgr, *entity);
          if (Properties< SLdrTriggerProgressionVolume >().mTriggerProgressionPhase.x6d_) { // never back
            mTargetPhase = phase < mTargetPhase ? mTargetPhase : phase;
          } else {
            mTargetPhase = phase;
          }
        }
      }
      inhabited = true;
    }
  }
  const float before = mPhase;
  UpdatePhase(dt);
  const float now = mPhase;
  const bool moving = before != now;
  if (inhabited || moving) {
    ApplyProgressionPhase(mgr, now);
  }
  if (mMoving != moving) {
    mMoving = moving;
    QueueScriptMsgs(moving ? skStartedMoving : skStoppedMoving, mgr);
  }
}

void CTriggerProgressionVolumeGOC::UpdateThinkStatus() { mThinkSlot.SetActive(IsReallyActive()); }

void CTriggerProgressionVolumeGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RebuildFromScriptData(mgr);
}

void CTriggerProgressionVolumeGOC::RebuildFromScriptData(CStateManager& mgr) {
  mTriggerId =
      FindLinkedComponent(mgr.GetObjectManager(), skTriggerLink, EComponentInterfaceType(0x3f069be4));
  mPathControlId =
      FindLinkedComponent(mgr.GetObjectManager(), skPathControlLink, EComponentInterfaceType(0xf0240d23));
  SetupConvergenceIfNeeded(mgr);
  ValidateTriggerPrimitive(mgr);
  mPhaseUtil.ClearCachedEntries();
  mPhaseUtil.AddCacheEntriesByLink(mgr, *this, skPhaseLink);
  mPhaseUtil.SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
  mPhaseUtil.ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
}

const CTouchableTriggerGOC* CTriggerProgressionVolumeGOC::GetTouchableTrigger(const CStateManager& mgr) const {
  return static_cast< const CTouchableTriggerGOC* >(mgr.GetObjectManager().GetComponentById(mTriggerId));
}

float CTriggerProgressionVolumeGOC::GetProgressionPhase(const CStateManager& mgr, const CEntityGOC& entityGOC) const {
  float phase = 0.f;
  switch (Properties< SLdrTriggerProgressionVolume >().mTriggerProgressionType) {
  case skAlongPath:
    if (const CPathControlGOC* const path = GetPathControl(mgr)) {
      const float length = path->GetSpline().GetLength();
      if (length > 0.f) {
        phase = CMath::Clamp(
            0.f, path->GetSpline().FindClosestLengthOnSpline(0.f, entityGOC.Placement().mTranslation) *
                     FastReciprocalF(length),
            1.f);
      }
    }
    break;
  case skIntoSphere:
    if (const CSphereShapeData* const shape = GetSpherePrimitive(mgr)) {
      const float radius = shape->GetSphere().GetRadius();
      if (!(__builtin_fabsf(radius) < 0.00001f)) {
        const auto& placement = EntityGOC()->Placement();
        const CSphere sphere = NTouchableUtils::TransformedSphereFromSphereShapeData(
            *shape, NTouchableUtils::SShapeTransformData(placement.mTransform, placement.mScale,
                                                         CVector3f::skZeroVector));
        const float distance = (entityGOC.Placement().mTranslation - sphere.GetCenter()).Magnitude();
        const float inner =
            AsReal(Properties< SLdrTriggerProgressionVolume >().mTriggerProgressionRadialData.x0_) *
            (sphere.GetRadius() * FastReciprocalF(radius));
        const float range = CMath::NeonMax(sphere.GetRadius() - inner, skMinDistance);
        phase = 1.f - CMath::Clamp(0.f, (distance - inner) * FastReciprocalF(range), 1.f);
      }
    }
    break;
  case skThroughBox: {
    const CVector3f local = ScaledTransformOf(*EntityGOC()).GetInverse() * entityGOC.Placement().mTranslation;
    phase = CMath::Clamp(0.f, local.GetZ() + 0.5f, 1.f);
    break;
  }
  }
  return phase;
}

void CTriggerProgressionVolumeGOC::UpdatePhase(float dt) {
  if (Properties< SLdrTriggerProgressionVolume >().mTriggerProgressionPhase.x6c_) {
    mPhase = mTargetPhase;
  } else if (CConvergence* const convergence = mConvergence.get()) {
    convergence->SetTarget(mTargetPhase);
    convergence->Update(dt);
    mPhase = convergence->GetValue();
  }
}

void CTriggerProgressionVolumeGOC::ApplyProgressionPhase(CStateManager& mgr, float phase) {
  const float value =
      Properties< SLdrTriggerProgressionVolume >().mTriggerProgressionPhase.mSpline.EvaluateAt(phase, nullptr);
  mPhaseUtil.SetPhaseOnCachedEntries(mgr, *this, value, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
}

void CTriggerProgressionVolumeGOC::SetupConvergenceIfNeeded(CStateManager& mgr) {
  mConvergence.reset();
  const SLdrTriggerProgressionPhase& phase = Properties< SLdrTriggerProgressionVolume >().mTriggerProgressionPhase;
  if (!phase.x6c_) {
    mConvergence.reset(LdrToConvergence(phase.mConvergence));
    if (CConvergence* const convergence = mConvergence.get()) {
      convergence->SetValue(0.f);
      convergence->SetTarget(0.f);
    }
  }
}

void CTriggerProgressionVolumeGOC::ValidateTriggerPrimitive(const CStateManager& mgr) {
  const SLdrTriggerProgressionVolume& properties = Properties< SLdrTriggerProgressionVolume >();
  if (properties.mTriggerProgressionType == skIntoSphere) {
    const CSphereShapeData* const shape = GetSpherePrimitive(mgr);
    if (shape == nullptr || shape->GetSphere().GetRadius() <= AsReal(properties.mTriggerProgressionRadialData.x0_)) {
      mTriggerId = kInvalidUniqueId;
    }
  }
}

const CSphereShapeData* CTriggerProgressionVolumeGOC::GetSpherePrimitive(const CStateManager& mgr) const {
  if (const CTouchableTriggerGOC* const trigger = GetTouchableTrigger(mgr)) {
    const TPrimitiveShapeList& shapes = trigger->CTouchableTriggerGOC::GetPrimitiveShapeList();
    if (shapes.size() == 1) {
      const IPrimitiveShapeData* const shape = shapes[0].get();
      if (shape != nullptr && shape->GetTypedefInterfaceType() == ETypedefInterfaceType(0x6ede23e6)) {
        return static_cast< const CSphereShapeData* >(shape);
      }
    }
  }
  return nullptr;
}

const CPathControlGOC* CTriggerProgressionVolumeGOC::GetPathControl(const CStateManager& mgr) const {
  return CPathControlGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathControlId));
}

COMPONENT_CONSTRUCT(CTriggerProgressionVolumeGOC)
COMPONENT_SIZE(CTriggerProgressionVolumeGOC)
