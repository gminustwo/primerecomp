#include "MetroidPrime/Components/CVolumetricFogGOC.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/NVolumetricFog.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVolumetricFog.hpp"

COMPONENT_CASTS_SOURCE(CVolumetricFogGOC, 0x1b9cd84f)

CVolumetricFogGOC::CVolumetricFogGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CVolumetricFogGOC::~CVolumetricFogGOC() {}

COMPONENT_TYPE_SOURCE(CVolumetricFogGOC, 0x1b9cd84f)

COMPONENT_INTERFACE_SOURCE(CVolumetricFogGOC, 0x1b9cd84f)

void CVolumetricFogGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CVolumetricFogGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CVolumetricFogGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

SVolumetricFogDynamicData CVolumetricFogGOC::BuildDynamicData(const SLdrVolumetricFog& fog) {
  SVolumetricFogDynamicData data;
  NVolumetricFog::init_dyn_data(
      data, fog.x94_, fog.x98_, fog.x9c_, __builtin_fabsf(fog.x84_) < 1e-5f ? 1.f : FastReciprocalF(fog.x84_),
      fog.x88_, fog.mVolumetricFogWind.x0_, fog.x18_, CColor4f::ScaleRGB(fog.x8_, fog.x8c_), fog.x90_, fog.xa0_,
      fog.x7c_, fog.x80_, fog.mSpline, fog.mVolumetricFogAttenuation.x8_, fog.mVolumetricFogAttenuation.x0_,
      fog.mVolumetricFogAttenuation.x4_);
  return data;
}

COMPONENT_CONSTRUCT(CVolumetricFogGOC)
COMPONENT_SIZE(CVolumetricFogGOC)
