#include "MetroidPrime/Components/CControllerAnalogInputDriverGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CCommandFrame.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControllerAnalogInputDriver.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Origin = {0x8e8c22c5};
static const NScriptMsg::EScriptLink skSL_Target = {0x75dd0ed7};
static const NScriptMsg::EScriptLink skSL_PhaseX = {0x215f9cd5};
static const NScriptMsg::EScriptLink skSL_PhaseY = {0xc6a44e0a};
static const NScriptMsg::EScriptLink skSL_PhaseMagnitude = {0x82e9ce7f};
enum EAnalogControlType { kACT_PhaseOnly, kACT_Position, kACT_Velocity, kACT_Acceleration };

static inline bool Differs(float a, float b) {
  return !(__builtin_fabsf(a - b) < 1e-5f);
}

static inline void Limit(CVector3f& v, float max) {
  if (v.MagSquared() > max * max) {
    v.Normalize();
    v *= max;
  }
}

// What of it is in the plane.
static inline CVector3f InPlane(const CVector3f& normal, const CVector3f& v) {
  CVector3f flat = v - normal * CVector3f::Dot(normal, v);
  flat.NormalizeOrZero();
  return flat;
}

inline bool CControllerAnalogInputDriverGOC::SetPhases(float x, float y, float magnitude) {
  if (Differs(mPhaseX, x) || Differs(mPhaseY, y) || Differs(mPhaseMagnitude, magnitude)) {
    mPhaseX = x;
    mPhaseY = y;
    mPhaseMagnitude = magnitude;
    return true;
  }
  return false;
}

COMPONENT_CASTS_SOURCE(CControllerAnalogInputDriverGOC, 0xb7332353)

COMPONENT_TYPE_SOURCE(CControllerAnalogInputDriverGOC, 0xb7332353)

COMPONENT_INTERFACE_SOURCE(CControllerAnalogInputDriverGOC, 0xb7332353)

void CControllerAnalogInputDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x33518621:
    OnAction_EnableControllerInput(mgr, msg);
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
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x69203e3c:
    OnAction_DisableControllerInput(mgr, msg);
    break;
  }
}

void CControllerAnalogInputDriverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterPhysics().Connect(mAfterPhysicsSlot);
  mAfterPhysicsSlot.SetActive(IsReallyActive());
}

CControllerAnalogInputDriverGOC::CControllerAnalogInputDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAfterPhysicsSlot(*this, &CControllerAnalogInputDriverGOC::AfterPhysics)
, mOriginId(kInvalidUniqueId)
, mTargetId(kInvalidUniqueId)
, mPosition(0.f, 0.f, 0.f)
, mVelocity(0.f, 0.f, 0.f)
, mReleasePosition(0.f, 0.f, 0.f)
, mReleaseVelocity(0.f, 0.f, 0.f)
, mPhaseX(0.5f)
, mPhaseY(0.5f)
, mPhaseMagnitude(0.5f)
, mTimeSinceInput(0.f)
, mInputEnabled(true) {}

CControllerAnalogInputDriverGOC::~CControllerAnalogInputDriverGOC() {}

void CControllerAnalogInputDriverGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildScriptDataCache(mgr);
}

void CControllerAnalogInputDriverGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RebuildPhaseUtils(mgr);
}

void CControllerAnalogInputDriverGOC::RebuildScriptDataCache(CStateManager& mgr) {
  mOriginId = FindLinkedObject(mgr.GetObjectManager(), skSL_Origin);
  mTargetId = FindLinkedObject(mgr.GetObjectManager(), skSL_Target);
}

void CControllerAnalogInputDriverGOC::RebuildPhaseUtils(CStateManager& mgr) {
  RebuildPhaseUtil(mgr, mUtilX, skSL_PhaseX, mPhaseX);
  RebuildPhaseUtil(mgr, mUtilY, skSL_PhaseY, mPhaseY);
  RebuildPhaseUtil(mgr, mUtilMagnitude, skSL_PhaseMagnitude, mPhaseMagnitude);
}

void CControllerAnalogInputDriverGOC::RebuildPhaseUtil(CStateManager& mgr, rstl::single_ptr< CPhaseDriverUtil >& util,
                                                       NScriptMsg::EScriptLink link, float phase) {
  if (HasLinkedObject(mgr.GetObjectManager(), link)) {
    if (util.get() == nullptr) {
      util.reset(NEW CPhaseDriverUtil());
    }
    util->ClearCachedEntries();
    util->AddCacheEntriesByLink(mgr, *this, link);
    if (IsReallyActive()) {
      util->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      util->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
      util->SetPhaseOnCachedEntries(mgr, *this, phase,
                                    NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform), -1,
                                    CPhaseDriverUtil::TTags());
    }
  } else if (util.get() != nullptr) {
    util->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
  }
}

void CControllerAnalogInputDriverGOC::UpdatePhase(CStateManager& mgr) {
  if (mUtilX.get() != nullptr) {
    mUtilX->SetPhaseOnCachedEntries(mgr, *this, mPhaseX,
                                    NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform), -1,
                                    CPhaseDriverUtil::TTags());
  }
  if (mUtilY.get() != nullptr) {
    mUtilY->SetPhaseOnCachedEntries(mgr, *this, mPhaseY,
                                    NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform), -1,
                                    CPhaseDriverUtil::TTags());
  }
  if (mUtilMagnitude.get() != nullptr) {
    mUtilMagnitude->SetPhaseOnCachedEntries(mgr, *this, mPhaseMagnitude,
                                            NScriptMsg::SOriginator(GetUniqueId(), EntityGOC()->Placement().mTransform),
                                            -1, CPhaseDriverUtil::TTags());
  }
}

void CControllerAnalogInputDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->AfterPhysics().Connect(mAfterPhysicsSlot);
  mAfterPhysicsSlot.SetActive(IsReallyActive());
  rstl::single_ptr< CPhaseDriverUtil >* const utils[] = {&mUtilX, &mUtilY, &mUtilMagnitude};
  const bool active = IsReallyActive();
  for (rstl::single_ptr< CPhaseDriverUtil >* util : utils) {
    if (util->get() != nullptr) {
      (*util)->SetUseExternalTimeOnCachedEntries(mgr, *this, active, -1, CPhaseDriverUtil::TTags());
      if (active) { // the game gives the same phase to all
        (*util)->SetPhaseOnCachedEntries(mgr, *this, mPhaseX, msg.GetOriginator(), -1, CPhaseDriverUtil::TTags());
      }
    }
  }
}

void CControllerAnalogInputDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterPhysicsSlot.Disconnect();
  if (mUtilX.get() != nullptr) {
    mUtilX->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mUtilX.reset();
  }
  if (mUtilY.get() != nullptr) {
    mUtilY->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mUtilY.reset();
  }
  if (mUtilMagnitude.get() != nullptr) {
    mUtilMagnitude->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mUtilMagnitude.reset();
  }
}

void CControllerAnalogInputDriverGOC::OnAction_EnableControllerInput(CStateManager& mgr, const CScriptMsg& msg) {
  mInputEnabled = true;
}

void CControllerAnalogInputDriverGOC::OnAction_DisableControllerInput(CStateManager& mgr, const CScriptMsg& msg) {
  mInputEnabled = false;
}

void CControllerAnalogInputDriverGOC::AfterPhysics(CStateManager& mgr, float dt) {
  const SLdrControllerAnalogInputDriver& properties = Properties< SLdrControllerAnalogInputDriver >();
  const SLdrAnalogControlTranslation& control = properties.mAnalogControlTranslation;
  float x = 0.f;
  float y = 0.f;
  bool changed = false;
  if (mInputEnabled) {
    const CCommandFrame& commands = mgr.GetCommandFrame();
    const CFinalInput& input = mgr.GetFinalInput();
    x = commands.GetAnalogInput(properties.xc_, input, CCommandFrame::EFilterMode(0)) -
        commands.GetAnalogInput(properties.x8_, input, CCommandFrame::EFilterMode(0));
    y = commands.GetAnalogInput(properties.x10_, input, CCommandFrame::EFilterMode(0)) -
        commands.GetAnalogInput(properties.x14_, input, CCommandFrame::EFilterMode(0));
    if (int(control.mAnalogControlType) == kACT_PhaseOnly) {
      changed = SetPhases((x + 1.f) * 0.5f, (y + 1.f) * 0.5f, CVector2f(x, y).Magnitude());
    }
  }

  CEntityGOC* target = nullptr;
  if (mTargetId != kInvalidUniqueId) {
    if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mTargetId)) {
      target = component->EntityGOC();
    }
  }
  const CTransform4f& camera = mgr.DisplayManager()->GetCurrentCameraTransform(mgr);
  CVector3f right(camera.Get(0, 0), camera.Get(1, 0), camera.Get(2, 0));
  CVector3f forward(camera.Get(0, 2), camera.Get(1, 2), camera.Get(2, 2));
  if (target != nullptr) {
    const CGameObjectComponent* const origin = mgr.GetObjectManager().GetComponentById(mOriginId);
    if (origin != nullptr && origin->EntityGOC() != nullptr) {
      const CEntityGOC::SPlacement& from = origin->EntityGOC()->Placement();
      const CVector3f up(from.mTransform.Get(0, 1), from.mTransform.Get(1, 1), from.mTransform.Get(2, 1));
      const CTransform4f view =
          CTransform4f::LookAt(from.mTranslation, target->Placement().mTranslation, up, 1.9073486e-06f);
      right = CVector3f(view.Get(0, 0), view.Get(1, 0), view.Get(2, 0));
      forward = CVector3f(view.Get(0, 2), view.Get(1, 2), view.Get(2, 2));
    }
  }

  if (int(control.mAnalogControlType) != kACT_PhaseOnly) {
    const float inverseDt = ReciprocalEstimateF(dt);
    const CVector3f oldPosition = mPosition;
    const CVector3f oldVelocity = mVelocity;
    const CVector3f normal = control.x0_.AsNormalized();
    const CVector3f axisY = InPlane(normal, forward);
    const CVector3f axisX = InPlane(normal, -right);
    if (control.xca_ || !(y * y + x * x < properties.xe8_ * properties.xe8_)) {
      mTimeSinceInput = 0.f;
      const float amountX = control.xc8_ ? 0.f : control.x10_.EvaluateAt(x, nullptr);
      const float amountY = control.xc9_ ? 0.f : control.x48_.EvaluateAt(y, nullptr);
      CVector3f move = axisX * amountX + axisY * amountY;
      if (int(control.mAnalogControlType) == kACT_Position) {
        mPosition = move;
      } else {
        if (int(control.mAnalogControlType) == kACT_Velocity) {
          mVelocity = move;
        } else {
          Limit(move, control.xc4_);
          mVelocity = move * dt + mVelocity;
        }
        Limit(mVelocity, control.xc0_);
        mPosition = mVelocity * dt + mPosition;
      }
    } else if (!control.xcc_) {
      if (mTimeSinceInput == 0.f) {
        mReleaseVelocity = mVelocity;
      }
      mVelocity = mReleaseVelocity * control.x80_.EvaluateAt(mTimeSinceInput, nullptr);
      mTimeSinceInput += dt;
      mPosition = mVelocity * dt + mPosition;
    } else {
      if (mTimeSinceInput == 0.f) {
        mReleasePosition = mPosition;
      }
      mPosition = mReleasePosition * control.x80_.EvaluateAt(mTimeSinceInput, nullptr);
      mTimeSinceInput += dt;
      mVelocity = (mPosition - oldPosition) * inverseDt;
    }
    if (mTimeSinceInput == 0.f || !control.xcb_ || control.xca_) {
      Limit(mPosition, control.xbc_);
      mVelocity = (mPosition - oldPosition) * inverseDt;
      Limit(mVelocity, control.xc0_);
      CVector3f acceleration = (mVelocity - oldVelocity) * inverseDt;
      Limit(acceleration, control.xc4_);
      mVelocity = oldVelocity + acceleration * dt;
    }
    mPosition = oldPosition + mVelocity * dt;
    const float phaseX = CMath::Clamp(0.f, (CVector3f::Dot(mPosition, axisX) + control.xbc_) * 0.5f, 1.f);
    const float phaseY = CMath::Clamp(0.f, (control.xbc_ + CVector3f::Dot(mPosition, axisY)) * 0.5f, 1.f);
    changed = SetPhases(phaseX, phaseY, CVector2f(phaseX * 2.f - 1.f, phaseY * 2.f - 1.f).Magnitude());
    if (target != nullptr) {
      target->SetTranslation(mVelocity * dt + target->Placement().mTranslation);
    }
  }
  if (changed) {
    UpdatePhase(mgr);
  }
}

COMPONENT_CONSTRUCT(CControllerAnalogInputDriverGOC)
COMPONENT_SIZE(CControllerAnalogInputDriverGOC)
