#include "MetroidPrime/Components/CControllerAnalogShapeActionGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControllerAnalogShapeAction.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skDeactivate = {0x49435456}; // 'ICTV'
static const NScriptMsg::EScriptEvent skPressed = {0x04235715};
static const NScriptMsg::EScriptEvent skReleased = {0x8e412dee};
static const NScriptMsg::EScriptEvent skIsPressed = {0x9b91fb0c};
static const NScriptMsg::EScriptEvent skIsReleased = {0x4e89e865};

static constexpr float kRadiansPerDegree = 0.017453292f;

COMPONENT_CASTS_SOURCE(CControllerAnalogShapeActionGOC, 0x998ffc9)

CControllerAnalogShapeActionGOC::CControllerAnalogShapeActionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CControllerAnalogShapeActionGOC::Think)
, mTimeLeft(0.f)
, mPressed(false) {}

CControllerAnalogShapeActionGOC::~CControllerAnalogShapeActionGOC() {}

COMPONENT_TYPE_SOURCE(CControllerAnalogShapeActionGOC, 0x998ffc9)

COMPONENT_INTERFACE_SOURCE(CControllerAnalogShapeActionGOC, 0x998ffc9)

void CControllerAnalogShapeActionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CControllerAnalogShapeActionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x91a2e796:
    OnAction_QueryPressed(mgr, msg);
    break;
  case 0xac5d363a:
    OnAction_QueryReleased(mgr, msg);
    break;
  }
}

void CControllerAnalogShapeActionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CControllerAnalogShapeActionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CControllerAnalogShapeActionGOC::OnAction_QueryPressed(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && IsInShape(mgr)) {
    QueueScriptMsgs(skIsPressed, mgr);
  }
}

void CControllerAnalogShapeActionGOC::OnAction_QueryReleased(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !IsInShape(mgr)) {
    QueueScriptMsgs(skIsReleased, mgr);
  }
}

void CControllerAnalogShapeActionGOC::Think(CStateManager& mgr, float dt) {
  if (mgr.DisplayManager()->CameraManager()->IsInCinematicCamera() &&
      Properties< SLdrControllerAnalogShapeAction >().x31_) {
    return;
  }
  const bool wasPressed = mPressed;
  const bool inShape = IsInShape(mgr);
  if (!wasPressed && inShape) {
    mPressed = true;
    mTimeLeft = AsReal(Properties< SLdrControllerAnalogShapeAction >().x1c_);
  } else if (!inShape) {
    if (mTimeLeft <= 0.f) {
      mPressed = false;
    }
    const float left = mTimeLeft - dt;
    mTimeLeft = CMath::FastFSel(left, left, 0.f);
  }
  if (mPressed != wasPressed) {
    if (mPressed) {
      QueueScriptMsgs(skPressed, mgr);
    } else {
      QueueScriptMsgs(skReleased, mgr);
      if (Properties< SLdrControllerAnalogShapeAction >().x30_) {
        QueueScriptMsgToGameObject(skDeactivate, rstl::rc_ptr< const SLdrActionPayload >());
      }
    }
  }
}

void CControllerAnalogShapeActionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (Properties< SLdrControllerAnalogShapeAction >().x32_ && IsReallyActive() && IsInShape(mgr)) {
    QueueScriptMsgs(skIsPressed, mgr);
  }
  if (Properties< SLdrControllerAnalogShapeAction >().x33_ && IsReallyActive() && !IsInShape(mgr)) {
    QueueScriptMsgs(skIsReleased, mgr);
  }
  mThinkSlot.SetActive(IsReallyActive());
}

// The stick has to be so far out, in the right direction.
bool CControllerAnalogShapeActionGOC::IsInShape(const CStateManager& mgr) const {
  const SLdrControllerAnalogShapeAction& properties = Properties< SLdrControllerAnalogShapeAction >();
  const CCommandFrame& commands = mgr.GetCommandFrame();
  const CFinalInput& input = mgr.GetFinalInput();
  const float right = commands.GetAnalogInput(properties.x14_, input, CCommandFrame::EFilterMode(0));
  const float left = commands.GetAnalogInput(properties.x10_, input, CCommandFrame::EFilterMode(0));
  const float up = commands.GetAnalogInput(properties.x8_, input, CCommandFrame::EFilterMode(0));
  const float down = commands.GetAnalogInput(properties.xc_, input, CCommandFrame::EFilterMode(0));
  const CVector2f stick(right - left, up - down);
  const float magnitudeSquared = CMath::FastMin(stick.GetX() * stick.GetX() + stick.GetY() * stick.GetY(), 1.f);
  if (!(magnitudeSquared <= Properties< SLdrControllerAnalogShapeAction >().x24_ *
                                Properties< SLdrControllerAnalogShapeAction >().x24_) ||
      !(magnitudeSquared >= Properties< SLdrControllerAnalogShapeAction >().x20_ *
                                Properties< SLdrControllerAnalogShapeAction >().x20_)) {
    return false;
  }
  const float x = CMath::FastCosR(Properties< SLdrControllerAnalogShapeAction >().x28_ * kRadiansPerDegree);
  const float y = CMath::FastSinR(Properties< SLdrControllerAnalogShapeAction >().x28_ * kRadiansPerDegree);
  const CVector2f middle = CVector2f(x, y).AsNormalized();
  const CVector2f direction = stick.AsNormalizedOrZero();
  const float angle = CMath::FastArcCosR(CMath::Clamp(-1.f, CVector2f::Dot(middle, direction), 1.f));
  return angle <= Properties< SLdrControllerAnalogShapeAction >().x2c_ * kRadiansPerDegree * 0.5f;
}

COMPONENT_CONSTRUCT(CControllerAnalogShapeActionGOC)
COMPONENT_SIZE(CControllerAnalogShapeActionGOC)
