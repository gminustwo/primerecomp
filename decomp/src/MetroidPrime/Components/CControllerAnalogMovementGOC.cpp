#include "MetroidPrime/Components/CControllerAnalogMovementGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CCommandFrame.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControllerAnalogMovement.hpp"

static NScriptMsg::EScriptLink skSL_Viewpoint = {0x4dc50b67}; // the name is a guess

static inline CVector3f AcrossUp(const CVector3f& v, const CVector3f& up) {
  return v - up * CVector3f::Dot(up, v);
}

static inline CVector3f Mix(const CVector3f& a, const CVector3f& b, float part) {
  return a * part + b * (1.f - part);
}

COMPONENT_CASTS_SOURCE(CControllerAnalogMovementGOC, 0xc6f6f28c)

CControllerAnalogMovementGOC::~CControllerAnalogMovementGOC() {}

COMPONENT_TYPE_SOURCE(CControllerAnalogMovementGOC, 0xc6f6f28c)

COMPONENT_INTERFACE_SOURCE(CControllerAnalogMovementGOC, 0xc6f6f28c)

void CControllerAnalogMovementGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x9fcc782:
    OnAction_UseOverrideCurves6(mgr, msg);
    break;
  case 0xe4b50eb:
    OnAction_UseOverrideCurves4(mgr, msg);
    break;
  case 0x338022c5:
    OnAction_UseOverrideCurves9(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x42e6f947:
    OnAction_UseOverrideCurves3(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x49c3baa3:
    OnAction_UseOverrideCurves1(mgr, msg);
    break;
  case 0x4a84350f:
    OnAction_DisableLeftCommand(mgr, msg);
    break;
  case 0x50c729e6:
    OnAction_UseDefaultCurves(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x61569342:
    OnAction_EnableDownCommand(mgr, msg);
    break;
  case 0x7a876355:
    OnAction_DisableRightCommand(mgr, msg);
    break;
  case 0x85d8facc:
    OnAction_DisableUpCommand(mgr, msg);
    break;
  case 0x9b37b033:
    OnAction_UseOverrideCurves0(mgr, msg);
    break;
  case 0xb0901257:
    OnAction_UseOverrideCurves7(mgr, msg);
    break;
  case 0xb5766e26:
    OnAction_EnableUpCommand(mgr, msg);
    break;
  case 0xd502af7f:
    OnAction_UseOverrideCurves8(mgr, msg);
    break;
  case 0xd68dc47b:
    OnAction_UseOverrideCurves5(mgr, msg);
    break;
  case 0xd864ff39:
    OnAction_DisableDownCommand(mgr, msg);
    break;
  case 0xe40be92d:
    OnAction_EnableRightCommand(mgr, msg);
    break;
  case 0xe8033ce7:
    OnAction_UseOverrideCurves2(mgr, msg);
    break;
  case 0xffc38e4f:
    OnAction_EnableLeftCommand(mgr, msg);
    break;
  }
}

void CControllerAnalogMovementGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CControllerAnalogMovementGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CControllerAnalogMovementGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CControllerAnalogMovementGOC::CControllerAnalogMovementGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CControllerAnalogMovementGOC::Think)
, mViewpointId(kInvalidUniqueId)
, mVelocity(CVector3f::skZeroVector)
, mRightDisabled(false)
, mLeftDisabled(false)
, mUpDisabled(false)
, mDownDisabled(false)
, mOverrideCurvesIndex(-1) {}

void CControllerAnalogMovementGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildScriptDataCache(mgr);
}

void CControllerAnalogMovementGOC::RebuildScriptDataCache(CStateManager& mgr) {
  mViewpointId = FindLinkedObject(mgr.GetObjectManager(), skSL_Viewpoint);
  if (mOverrideCurvesIndex >= Properties< SLdrControllerAnalogMovement >().xf8_.size()) {
    mOverrideCurvesIndex = -1;
  }
}

void CControllerAnalogMovementGOC::SetOverrideCurvesIndex(int index) {
  if (IsReallyActive()) {
    mOverrideCurvesIndex = index;
    if (mOverrideCurvesIndex >= Properties< SLdrControllerAnalogMovement >().xf8_.size()) {
      mOverrideCurvesIndex = -1;
    }
  }
}

void CControllerAnalogMovementGOC::OnAction_DisableRightCommand(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRightDisabled = true;
  }
}
void CControllerAnalogMovementGOC::OnAction_EnableRightCommand(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mRightDisabled = false;
  }
}
void CControllerAnalogMovementGOC::OnAction_DisableLeftCommand(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mLeftDisabled = true;
  }
}
void CControllerAnalogMovementGOC::OnAction_EnableLeftCommand(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mLeftDisabled = false;
  }
}
void CControllerAnalogMovementGOC::OnAction_DisableUpCommand(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mUpDisabled = true;
  }
}
void CControllerAnalogMovementGOC::OnAction_EnableUpCommand(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mUpDisabled = false;
  }
}
void CControllerAnalogMovementGOC::OnAction_DisableDownCommand(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mDownDisabled = true;
  }
}
void CControllerAnalogMovementGOC::OnAction_EnableDownCommand(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mDownDisabled = false;
  }
}
void CControllerAnalogMovementGOC::OnAction_UseDefaultCurves(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(-1);
}
void CControllerAnalogMovementGOC::OnAction_UseOverrideCurves0(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(0);
}
void CControllerAnalogMovementGOC::OnAction_UseOverrideCurves1(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(1);
}
void CControllerAnalogMovementGOC::OnAction_UseOverrideCurves2(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(2);
}
void CControllerAnalogMovementGOC::OnAction_UseOverrideCurves3(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(3);
}
void CControllerAnalogMovementGOC::OnAction_UseOverrideCurves4(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(4);
}
void CControllerAnalogMovementGOC::OnAction_UseOverrideCurves5(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(5);
}
void CControllerAnalogMovementGOC::OnAction_UseOverrideCurves6(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(6);
}
void CControllerAnalogMovementGOC::OnAction_UseOverrideCurves7(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(7);
}
void CControllerAnalogMovementGOC::OnAction_UseOverrideCurves8(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(8);
}
void CControllerAnalogMovementGOC::OnAction_UseOverrideCurves9(CStateManager& mgr, const CScriptMsg& msg) {
  SetOverrideCurvesIndex(9);
}

void CControllerAnalogMovementGOC::Think(CStateManager& mgr, float dt) {
  const SLdrControllerAnalogMovement& properties = Properties< SLdrControllerAnalogMovement >();
  CEntityGOC& entity = *EntityGOC();
  const CTransform4f& xf = entity.Placement().mTransform;
  CTransform4f view = mgr.DisplayManager()->GetCurrentCameraTransform(mgr);
  const CGameObjectComponent* const viewpoint = mgr.GetObjectManager().GetComponentById(mViewpointId);
  if (viewpoint != nullptr && viewpoint->EntityGOC() != nullptr) {
    const CEntityGOC::SPlacement& from = viewpoint->EntityGOC()->Placement();
    view = CTransform4f::LookAt(from.mTranslation, entity.Placement().mTranslation, from.mTransform.GetColumn(1),
                                1.9073486e-06f);
  }
  CVector3f forward = CVector3f::skZeroVector;
  CVector3f right = CVector3f::skZeroVector;
  const CVector3f up = entity.Placement().mTransform.GetColumn(1).AsNormalized();
  const CVector3f first = properties.x120_ ? view.GetColumn(1) : view.GetColumn(2);
  const CVector3f second = properties.x120_ ? view.GetColumn(2) : view.GetColumn(1);
  forward = AcrossUp(first, up);
  if (close_enough(forward, CVector3f::skZeroVector, 0.0001f)) {
    forward = AcrossUp(second, up);
  }
  right = AcrossUp(-view.GetColumn(0), up);
  if (close_enough(right, CVector3f::skZeroVector, 0.0001f)) {
    right = AcrossUp(second, up);
  }
  forward.NormalizeOrZero();
  right.NormalizeOrZero();

  const CCommandFrame& commands = mgr.GetCommandFrame();
  const CFinalInput& input = mgr.GetFinalInput();
  const float toRight =
      mRightDisabled ? 0.f : commands.GetAnalogInput(properties.xec_, input, CCommandFrame::kFM_Filtered);
  const float toLeft =
      mLeftDisabled ? 0.f : commands.GetAnalogInput(properties.xe8_, input, CCommandFrame::kFM_Filtered);
  const float toFront =
      mUpDisabled ? 0.f : commands.GetAnalogInput(properties.xf0_, input, CCommandFrame::kFM_Filtered);
  const float toBack =
      mDownDisabled ? 0.f : commands.GetAnalogInput(properties.xf4_, input, CCommandFrame::kFM_Filtered);
  CVector2f stick(toRight - toLeft, toFront - toBack);

  const CMayaSpline* speedCurve = &properties.x8_;
  const CMayaSpline* accelerationCurve = &properties.x40_;
  const CMayaSpline* steeringCurve = &properties.x78_;
  const CMayaSpline* turnCurve = &properties.xb0_;
  if (mOverrideCurvesIndex != -1) {
    const SLdrAnalogMovementCurves& curves = properties.xf8_[mOverrideCurvesIndex];
    speedCurve = &curves.x0_;
    accelerationCurve = &curves.x38_;
    steeringCurve = &curves.x70_;
    turnCurve = &curves.xa8_;
  }
  const float tilt = stick.Magnitude();
  stick = stick.AsNormalizedOrZero();
  const float speed = speedCurve->EvaluateAt(tilt, nullptr);
  const CVector3f wanted = speed * (stick.GetY() * forward + stick.GetX() * right);
  const CVector3f wantedDirection = wanted.AsNormalizedOrZero();
  const CVector3f direction = mVelocity.AsNormalizedOrZero();
  const float alignment = CVector3f::Dot(wantedDirection, direction);
  const float acceleration = accelerationCurve->EvaluateAt(alignment, nullptr);
  const float steering = steeringCurve->EvaluateAt(alignment, nullptr);
  const float oldSpeed = mVelocity.Magnitude();
  const float newSpeed = oldSpeed + acceleration * (wanted.Magnitude() - oldSpeed);
  const CVector3f velocity = newSpeed * Mix(wantedDirection, direction, steering).AsNormalizedOrZero();
  const CVector3f position = xf.GetTranslation() + velocity * dt;

  const CVector3f oldFacing = xf.GetColumn(2);
  const float turn = turnCurve->EvaluateAt(alignment, nullptr);
  CVector3f facing = Mix(wantedDirection, oldFacing, turn).AsNormalizedOrZero();
  if (facing.GetZ() == 0.f && facing.GetX() == 0.f && facing.GetY() == 0.f) {
    facing = oldFacing;
  }
  const CVector3f upright = xf.GetColumn(1);
  const CVector3f side = CVector3f::Cross(facing, upright).AsNormalizedOrZero();
  facing = CVector3f::Cross(upright, side);
  entity.SetTransform(CTransform4f::FromColumns(-side, upright, facing, position));
  mVelocity = velocity;
}

COMPONENT_CONSTRUCT(CControllerAnalogMovementGOC)
COMPONENT_SIZE(CControllerAnalogMovementGOC)
