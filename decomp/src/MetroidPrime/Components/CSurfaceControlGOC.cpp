#include "MetroidPrime/Components/CSurfaceControlGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSurfaceControl.hpp"

COMPONENT_CASTS_SOURCE(CSurfaceControlGOC, 0xbe7fc29)

COMPONENT_TYPE_SOURCE(CSurfaceControlGOC, 0xbe7fc29)

COMPONENT_INTERFACE_SOURCE(CSurfaceControlGOC, 0xbe7fc29)

void CSurfaceControlGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CSurfaceControlGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CSurfaceControlGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CSurfaceControlGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CSurfaceControlGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CSurfaceControlGOC::CSurfaceControlGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mSurface(IGameSurface::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrIGameSurface >& >(
          Properties< SLdrSurfaceControl >().mSurface))) {}

CSurfaceControlGOC::~CSurfaceControlGOC() {}

CVector3f CSurfaceControlGOC::GetClosestPoint(const CVector3f& point) const {
  if (mSurface.get() == nullptr) {
    return CVector3f(0.f, 0.f, 0.f);
  }
  UpdateSurfacePosition();
  return mSurface->GetClosestPoint(point);
}

void CSurfaceControlGOC::UpdateSurfacePosition() const {
  if (mSurface.get() != nullptr) {
    const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
    mSurface->SetupFromTransform(placement.mTransform, placement.mScale);
  }
}

CVector3f CSurfaceControlGOC::GetClosestPointWithNormalizedOffset(const CVector3f& point,
                                                                  const CVector2f& offset) const {
  if (mSurface.get() == nullptr) {
    return CVector3f(0.f, 0.f, 0.f);
  }
  UpdateSurfacePosition();
  return mSurface->GetClosestPointWithNormalizedOffset(point, offset);
}

bool CSurfaceControlGOC::IsFacing(const CVector3f& point) const {
  if (mSurface.get() == nullptr) {
    return false;
  }
  UpdateSurfacePosition();
  return mSurface->IsFacing(point);
}

CVector3f CSurfaceControlGOC::GetWorldSpacePoint(const CVector2f& at) const {
  if (mSurface.get() == nullptr) {
    return CVector3f(0.f, 0.f, 0.f);
  }
  UpdateSurfacePosition();
  return mSurface->GetWorldSpacePoint(at);
}

COMPONENT_CONSTRUCT(CSurfaceControlGOC)
COMPONENT_SIZE(CSurfaceControlGOC)
