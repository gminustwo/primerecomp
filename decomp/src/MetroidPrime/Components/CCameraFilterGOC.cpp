#include "MetroidPrime/Components/CCameraFilterGOC.hpp"

#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCameraFilter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraFilter.hpp"

static const CColor4f kBlack(0.f, 0.f, 0.f, 1.f); // the name is a guess

COMPONENT_CASTS_SOURCE(CCameraFilterGOC, 0xb0c9b2f9)

CCameraFilterGOC::CCameraFilterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mEnabled(false) {}

CCameraFilterGOC::~CCameraFilterGOC() {}

COMPONENT_TYPE_SOURCE(CCameraFilterGOC, 0xb0c9b2f9)

COMPONENT_INTERFACE_SOURCE(CCameraFilterGOC, 0xb0c9b2f9)

void CCameraFilterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x8aefbbce:
    OnAction_Decrement(mgr, msg);
    break;
  case 0xc6936570:
    OnAction_Increment(mgr, msg);
    break;
  }
}

void CCameraFilterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mEnabled && Properties< SLdrCameraFilter >().x35_) {
    DisableFilter(mgr);
  }
}

void CCameraFilterGOC::OnAction_Increment(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !mEnabled) {
    EnableFilter(mgr);
  }
}

void CCameraFilterGOC::OnAction_Decrement(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mEnabled) {
    DisableFilter(mgr);
  }
}

NScriptMsg::EScriptEvent CCameraFilterGOC::GetFullyEnabledEvent() { return {0x7a860fd2}; }

NScriptMsg::EScriptEvent CCameraFilterGOC::GetFullyDisabledEvent() { return {0x5aa4619a}; }

void CCameraFilterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive() && mEnabled && Properties< SLdrCameraFilter >().x34_) {
    DisableFilter(mgr);
  }
}

void CCameraFilterGOC::DisableFilter(CStateManager& mgr) {
  mEnabled = false;
  mgr.DisplayManager()->CameraFilter()->Set(mgr, GetUniqueId(), NCameraFilter::kFT_None, CObjectTag::Invalid(),
                                            kBlack, Properties< SLdrCameraFilter >().mDisableFilterTime);
}

void CCameraFilterGOC::EnableFilter(CStateManager& mgr) {
  mEnabled = true;
  const CObjectTag texture(__builtin_bswap32(NTextureFormat::k4CC_TextureAsset.GetValue()),
                           Properties< SLdrCameraFilter >().x18_, EntityGOC()->GetAreaAssetId(), nullptr);
  mgr.DisplayManager()->CameraFilter()->Set(
      mgr, GetUniqueId(), NCameraFilter::EFilterType(Properties< SLdrCameraFilter >().mCameraFilterType), texture,
      Properties< SLdrCameraFilter >().x8_, Properties< SLdrCameraFilter >().mEnableFilterTime);
}

COMPONENT_CONSTRUCT(CCameraFilterGOC)
COMPONENT_SIZE(CCameraFilterGOC)
