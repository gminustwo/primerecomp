#include "MetroidPrime/Components/CControllerMotionDriverGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Simd.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrControllerMotionDriver.hpp"

COMPONENT_CASTS_SOURCE(CControllerMotionDriverGOC, 0xae579212)

CControllerMotionDriverGOC::~CControllerMotionDriverGOC() {}

COMPONENT_TYPE_SOURCE(CControllerMotionDriverGOC, 0xae579212)

COMPONENT_INTERFACE_SOURCE(CControllerMotionDriverGOC, 0xae579212)

void CControllerMotionDriverGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CControllerMotionDriverGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterPhysicsSlot.Disconnect();
  EntityGOC()->GetArea()->AfterPhysics().Connect(mAfterPhysicsSlot);
  mAfterPhysicsSlot.SetActive(IsReallyActive());
}

void CControllerMotionDriverGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterPhysics().Connect(mAfterPhysicsSlot);
  mAfterPhysicsSlot.SetActive(IsReallyActive());
}

void CControllerMotionDriverGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterPhysicsSlot.Disconnect();
}

CControllerMotionDriverGOC::CControllerMotionDriverGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAfterPhysicsSlot(*this, &CControllerMotionDriverGOC::AfterPhysics)
, mCenter(0.f, 0.f, 0.f)
, mLastTranslation(0.f, 0.f, 0.f)
, mOffset(0.f, 0.f, 0.f)
, mVelocity(0.f, 0.f, 0.f)
, mReturnFrom(0.f, 0.f, 0.f)
, mReturnTime(0.f) {}

void CControllerMotionDriverGOC::AfterPhysics(CStateManager& mgr, float dt) {
  const CCommandFrame& commands = mgr.GetCommandFrame();
  const CFinalInput& input = mgr.GetFinalInput();
  const SLdrControllerMotionDriver& properties = Properties< SLdrControllerMotionDriver >();
  const float positionX = commands.GetAnalogInput(properties.x80_, input, CCommandFrame::EFilterMode(0));
  const float positionY = commands.GetAnalogInput(properties.x84_, input, CCommandFrame::EFilterMode(0));
  const float velocityX = commands.GetAnalogInput(properties.x88_, input, CCommandFrame::EFilterMode(0));
  const float velocityY = commands.GetAnalogInput(properties.x8c_, input, CCommandFrame::EFilterMode(0));
  const float accelerationX = commands.GetAnalogInput(properties.x90_, input, CCommandFrame::EFilterMode(0));
  const float accelerationY = commands.GetAnalogInput(properties.x94_, input, CCommandFrame::EFilterMode(0));

  if (properties.mSpline.GetKnotCount() != 0 &&
      accelerationX * accelerationX + accelerationY * accelerationY < properties.xa0_ * properties.xa0_ &&
      velocityX * velocityX + velocityY * velocityY < properties.x9c_ * properties.x9c_) {
    // Let go: back to the center.
    const CVector3f last = mOffset;
    const float phase = properties.mSpline.EvaluateAt(mReturnTime, nullptr);
    mOffset = CVector3f(phase * mReturnFrom.GetX(), phase * mReturnFrom.GetY(), phase * mReturnFrom.GetZ());
    mReturnTime = CMath::FastMin(mReturnTime + dt, properties.mSpline.GetMaxTime());
    const float perSecond = vget_lane_f32(vrecpe_f32(vset_lane_f32(dt, vdup_n_f32(1.f), 0)), 0);
    mVelocity = CVector3f((mOffset.GetX() - last.GetX()) * perSecond, (mOffset.GetY() - last.GetY()) * perSecond,
                          (mOffset.GetZ() - last.GetZ()) * perSecond);
  } else {
    mVelocity = CVector3f(properties.x98_ * mVelocity.GetX(), properties.x98_ * mVelocity.GetY(),
                          properties.x98_ * mVelocity.GetZ());
    mVelocity.SetY(mVelocity.GetY() + accelerationY * properties.x14_.GetY() * dt);
    const float speed = accelerationX * -properties.x14_.GetX() * dt - mVelocity.GetX();
    mVelocity.SetX(-speed);
    mOffset.SetY(mOffset.GetY() + (mVelocity.GetY() + velocityY * properties.x8_.GetY()) * dt);
    mOffset.SetX(-((speed - velocityX * properties.x8_.GetX()) * dt - mOffset.GetX()));
    mReturnFrom = mOffset;
    mReturnTime = 0.f;
  }

  mOffset.SetY(mOffset.GetY() + ((positionY - mOffset.GetY()) * properties.x2c_.GetY()));
  const float x = (positionX + mOffset.GetX()) * properties.x2c_.GetX() - mOffset.GetX();
  const float limitX = __builtin_fabsf(properties.x38_.GetX());
  const float limitY = __builtin_fabsf(properties.x38_.GetY());
  mOffset.SetY(CMath::Clamp(-limitY, mOffset.GetY(), limitY));
  const float right = CMath::Clamp(-limitX, x, limitX);
  mOffset.SetX(-right);

  const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
  mCenter.SetZ(mCenter.GetZ() + (placement.mTranslation.GetZ() - mLastTranslation.GetZ()));
  mCenter.SetX(mCenter.GetX() + (placement.mTranslation.GetX() - mLastTranslation.GetX()));
  mCenter.SetY(mCenter.GetY() + (placement.mTranslation.GetY() - mLastTranslation.GetY()));
  const CTransform4f& xf = placement.mTransform;
  const CVector3f translation(mCenter.GetX() + mOffset.GetY() * xf.Get(0, 1) - right * xf.Get(0, 0),
                              mCenter.GetY() + mOffset.GetY() * xf.Get(1, 1) - right * xf.Get(1, 0),
                              mCenter.GetZ() + mOffset.GetY() * xf.Get(2, 1) - right * xf.Get(2, 0));
  EntityGOC()->SetTranslation(translation);
  mLastTranslation = translation;
}

void CControllerMotionDriverGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mLastTranslation = EntityGOC()->Placement().mTranslation;
  mCenter = EntityGOC()->Placement().mTranslation;
}

COMPONENT_CONSTRUCT(CControllerMotionDriverGOC)
COMPONENT_SIZE(CControllerMotionDriverGOC)
