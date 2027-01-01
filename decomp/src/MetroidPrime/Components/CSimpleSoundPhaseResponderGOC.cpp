#include "MetroidPrime/Components/CSimpleSoundPhaseResponderGOC.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSimpleSoundGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"

static const EComponentInterfaceType kSoundType = EComponentInterfaceType(0xb6ec1a51); // CSimpleSoundGOC

// The names are guesses.
static const NScriptMsg::EScriptLink skSoundLink = {0xc8b31733};

COMPONENT_CASTS_SOURCE(CSimpleSoundPhaseResponderGOC, 0xf3bc4ee8)

CSimpleSoundPhaseResponderGOC::CSimpleSoundPhaseResponderGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mThinkSlot(*this, &CSimpleSoundPhaseResponderGOC::Think)
, mTransformChangedCallbackSlot(*this, &CSimpleSoundPhaseResponderGOC::TransformChangedCallback)
, mSoundId(kInvalidUniqueId)
, mExternallyDriven(false)
, mPlaying(false)
, mLastTranslation(CVector3f::skZeroVector) {}

COMPONENT_TYPE_SOURCE(CSimpleSoundPhaseResponderGOC, 0xf3bc4ee8)

void CSimpleSoundPhaseResponderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CSimpleSoundPhaseResponderGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CSimpleSoundPhaseResponderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mTransformChangedCallbackSlot.Disconnect();
}

CSimpleSoundPhaseResponderGOC::~CSimpleSoundPhaseResponderGOC() {}

void CSimpleSoundPhaseResponderGOC::Think(CStateManager& mgr, float dt) {
  const CVector3f translation = EntityGOC()->Placement().mTranslation;
  if (close_enough(translation, mLastTranslation, 0.01f)) {
    mThinkSlot.SetActive(false);
    return;
  }
  if (CSimpleSoundGOC* sound = CSimpleSoundGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSoundId))) {
    sound->SetTranslationAndFrameDelta(translation, translation - mLastTranslation, dt);
  }
  mLastTranslation = translation;
}

void CSimpleSoundPhaseResponderGOC::TransformChangedCallback(const CEntityGOC& entity) {
  if (mThinkSlot.GetSignal() != nullptr &&
      !close_enough(CVector3f(EntityGOC()->Placement().mTranslation), mLastTranslation, 0.01f)) {
    mThinkSlot.SetActive(true);
  }
}

void CSimpleSoundPhaseResponderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mSoundId = FindLinkedComponent(mgr.GetObjectManager(), skSoundLink, kSoundType);
  mLastTranslation = EntityGOC()->Placement().mTranslation;
  EntityGOC()->TransformSignal().Connect(mTransformChangedCallbackSlot);
}

void CSimpleSoundPhaseResponderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    if (mExternallyDriven) {
      PlaySound(mgr);
    }
  } else if (mPlaying) {
    StopSound(mgr);
  }
}

void CSimpleSoundPhaseResponderGOC::PlaySound(CStateManager& mgr) {
  if (CSimpleSoundGOC* sound = CSimpleSoundGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSoundId))) {
    sound->Play(EntityGOC()->Placement().mTranslation);
    mPlaying = true;
    mLastTranslation = EntityGOC()->Placement().mTranslation;
  }
}

void CSimpleSoundPhaseResponderGOC::StopSound(CStateManager& mgr) {
  if (CSimpleSoundGOC* sound = CSimpleSoundGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSoundId))) {
    sound->Stop();
  }
  mPlaying = false;
}

void CSimpleSoundPhaseResponderGOC::SetExternallyDriven(CStateManager& mgr,
                                                        IPhaseResponderGOC::EExternallyDriven driven,
                                                        const CDataEnumValue& type, int index,
                                                        const rstl::vector< CDataEnumValue, SLdrAllocator >& types) {
  const bool wasDriven = mExternallyDriven;
  mExternallyDriven = driven == IPhaseResponderGOC::kED_Yes;
  if (!IsReallyActive()) {
    return;
  }
  if (!wasDriven && mExternallyDriven) {
    if (!mPlaying) {
      PlaySound(mgr);
    }
  } else if (!mExternallyDriven && mPlaying) {
    StopSound(mgr);
  }
}

void CSimpleSoundPhaseResponderGOC::SetPhase(CStateManager& mgr, float phase,
                                             const NScriptMsg::SOriginator& originator, const CDataEnumValue& type,
                                             int index, const rstl::vector< CDataEnumValue, SLdrAllocator >& types) {
  if (IsReallyActive() && mPlaying) {
    if (CSimpleSoundGOC* sound = CSimpleSoundGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSoundId))) {
      sound->SetSplineTime(phase);
    }
  }
}

void CSimpleSoundPhaseResponderGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& type,
                                               const rstl::vector< CDataEnumValue, SLdrAllocator >& types) {
  if (IsReallyActive()) {
    CSimpleSoundPhaseResponderGOC::SetPhase(mgr, 0.f, OriginatorOf(*this), CDataEnumValue::Invalid(), -1, types);
  }
}

COMPONENT_CONSTRUCT(CSimpleSoundPhaseResponderGOC)
COMPONENT_SIZE(CSimpleSoundPhaseResponderGOC)
