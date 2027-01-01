#include "MetroidPrime/Components/CScreenShotGOC.hpp"

#include "Kyoto/Graphics/CSimpleGeomSceneNodeProxy.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScreenShot.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderTexture.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skRenderLink = {0x17b6f5be};
static const NScriptMsg::EScriptEvent skSE_Captured = {0xde2e737e};

COMPONENT_CASTS_SOURCE(CScreenShotGOC, 0xd3e0d14)

CScreenShotGOC::CScreenShotGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CScreenShotGOC::Think)
, mRenderId(kInvalidUniqueId) {}

CScreenShotGOC::~CScreenShotGOC() {}

COMPONENT_TYPE_SOURCE(CScreenShotGOC, 0xd3e0d14)

COMPONENT_INTERFACE_SOURCE(CScreenShotGOC, 0xd3e0d14)

void CScreenShotGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x719926d9:
    OnAction_Release(mgr, msg);
    break;
  case 0xec54eb78:
    OnAction_Capture(mgr, msg);
    break;
  }
}

void CScreenShotGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CScreenShotGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CScreenShotGOC::OnAction_Capture(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    CRenderGOC* render = RenderGOC(mgr);
    if (render != nullptr && render->RenderMethod() != nullptr) {
      if (CRenderTexture* texture = render->RenderMethod()->AsRenderTexture()) {
        const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >& data = texture->BuildCreateDataForInGameTexture(
            mgr, *render, CVector2i(Properties< SLdrScreenShot >().xc_, Properties< SLdrScreenShot >().x10_));
        if (data.get() != nullptr && Properties< SLdrScreenShot >().mScreenShotType == 0) {
          if (mgr.GameInstanceState()->HUDState(mgr).RequestPreUIScreenShotCapture(mgr, data)) {
            mThinkSlot.SetActive(true);
          }
        }
      }
    }
  }
}

void CScreenShotGOC::OnAction_Release(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mgr.GetGameInstanceState()->GetHUDState().IsScreenShotReady()) {
    CRenderGOC* render = RenderGOC(mgr);
    if (render != nullptr && render->RenderMethod() != nullptr) {
      if (CRenderTexture* texture = render->RenderMethod()->AsRenderTexture()) {
        texture->DestroySceneNode();
        mgr.GameInstanceState()->HUDState(mgr).RequestScreenShotRelease(mgr);
      }
    }
  }
}

void CScreenShotGOC::Think(CStateManager& mgr, float dt) {
  const NGameInstanceState::CHUDState& state = mgr.GetGameInstanceState()->GetHUDState();
  if (state.IsScreenShotReady()) {
    CRenderGOC* render = RenderGOC(mgr);
    if (render == nullptr || render->RenderMethod() == nullptr) {
      return;
    }
    CRenderTexture* texture = render->RenderMethod()->AsRenderTexture();
    if (texture == nullptr) {
      return;
    }
    texture->BuildSceneNodeFromInGameTexture(*render);
    QueueScriptMsgs(skSE_Captured, mgr);
    mThinkSlot.SetActive(false);
  } else if (state.IsScreenShotError()) {
    mThinkSlot.SetActive(false);
  }
}

void CScreenShotGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mRenderId = FindLinkedComponent(mgr.GetObjectManager(), skRenderLink, EComponentInterfaceType(0xdf31ec16));
}

void CScreenShotGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mThinkSlot.SetActive(mgr.GetGameInstanceState()->GetHUDState().IsScreenShotWaiting());
  } else {
    mThinkSlot.SetActive(false);
  }
}

CRenderGOC* CScreenShotGOC::RenderGOC(CStateManager& mgr) const {
  return CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRenderId));
}

COMPONENT_CONSTRUCT(CScreenShotGOC)
COMPONENT_SIZE(CScreenShotGOC)
