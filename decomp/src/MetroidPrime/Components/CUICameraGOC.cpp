#include "MetroidPrime/Components/CUICameraGOC.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "MetroidPrime/ScriptLoader/SLdrUICamera.hpp"

COMPONENT_CASTS_SOURCE(CUICameraGOC, 0xb35b0375)

CUICameraGOC::CUICameraGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CUICameraGOC::~CUICameraGOC() {}

COMPONENT_TYPE_SOURCE(CUICameraGOC, 0xb35b0375)

COMPONENT_INTERFACE_SOURCE(CUICameraGOC, 0xb35b0375)

void CUICameraGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CUICameraGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg&) {
  CUIDisplayManager* const display = mgr.UIDisplayManager();
  if (display != nullptr) {
    display->DeregisterUICamera();
  }
  mInstanceStateSlot.reset();
}

void CUICameraGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  const SLdrUICamera& data = Properties< SLdrUICamera >();
  mProjectionState =
      SProjectionState::BuildOrthographic(data.x8_, data.xc_, data.x14_, data.x10_, data.x18_, data.x1c_);
  CUIDisplayManager* const display = mgr.UIDisplayManager();
  if (display != nullptr) {
    display->RegisterUICamera(*this);
  }
}

inline void CUICameraGOC::ConnectInstanceState(CStateManager& mgr) {
  if (IsReallyActive() && mgr.GetType() == NStateManager::kSMT_Unknown0) {
    mInstanceStateSlot =
        mgr.Signals().mEndFrame.Connect(TFunctorR< void, CStateManager&, CGameInstanceState& >(
            this, &CUICameraGOC::UpdateGameInstanceState));
  } else {
    mInstanceStateSlot.reset();
  }
}

void CUICameraGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) { ConnectInstanceState(mgr); }

void CUICameraGOC::UpdateGameInstanceState(CStateManager& mgr, CGameInstanceState& state) {
  NGameInstanceState::CHUDState& hud = state.HUDState(mgr);
  const CTransform4f& xf = EntityGOC()->GetAreaTransform();
  hud.SetCameraTransform(xf);
  hud.SetCameraVerticalFov(mgr.DisplayManager()->GetProjectionState().mFovY.AsDegrees());
  const CMatrix4f projection = CGraphicsMath::BuildProjectionMatrix(mProjectionState);
  CTransform4f toWorld =
      CTransform4f::Scale(1.f / projection.Get(0, 0), 1.f / projection.Get(1, 1), 1.f / projection.Get(2, 2));
  toWorld.SetTranslation(xf.GetColumn(3));
  const CTransform4f flipped(toWorld.Get(0, 0), toWorld.Get(0, 1), toWorld.Get(0, 2), toWorld.Get(0, 3),
                             toWorld.Get(1, 0), -toWorld.Get(1, 1), toWorld.Get(1, 2), toWorld.Get(1, 3),
                             toWorld.Get(2, 0), toWorld.Get(2, 1), toWorld.Get(2, 2), toWorld.Get(2, 3));
  hud.SetNormalizedToWorld(toWorld, flipped);
}

void CUICameraGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg&) { ConnectInstanceState(mgr); }

COMPONENT_CONSTRUCT(CUICameraGOC)
COMPONENT_SIZE(CUICameraGOC)
