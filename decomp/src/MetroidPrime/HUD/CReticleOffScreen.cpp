#include "MetroidPrime/HUD/CReticleOffScreen.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Player/CAimingCursorMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"
#include "rstl/string.hpp"

using namespace NGuiReticlesMP1;

CReticleOffScreen::CReticleOffScreen()
: CReticle(TFlags(0),
           TReticleStates(1 << kRS_Combat | 1 << kRS_Scan | 1 << kRS_XRay | 1 << kRS_Thermal))
, mModel(gpResourceStore->GetObj("CMDL_Offscreen")) {
  mModel.mFlags = CModelFlagsMPT::AlphaBlended(gpTweakTargeting->mReticule.x1dc_)
                      .DepthCompareUpdate(false, false)
                      .CullModeOff();
}

CReticleOffScreen::~CReticleOffScreen() {}

void CReticleOffScreen::Touch(IObjectStore& store, const CObjectId& area,
                              const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mModel.mProxy.get() == nullptr) {
    mModel.InitializeProxy(store, area, scene, rstl::string_l("ReticleOffScreen").data());
  }
}

void CReticleOffScreen::Update(float dt, const CStateManager& mgr, SUpdateData& data) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (!data.IsOffScreen()) {
    SetShouldRender(false);
    return;
  }
  const bool valid = mModel.IsValid();
  SetShouldRender(valid);
  if (valid) {
    const CTransform4f xf = logic.GetCameraManager()->GetCurrentCameraTransform(mgr);
    mModel.mPosition = xf.GetColumn(3);
    const float distance = CAimingCursorMP1::GetCursorPlaneDistance();
    mModel.mPosition = xf.GetColumn(2) * distance + mModel.mPosition;
    const CColor4f& color = mModel.mFlags.GetColor();
    // The game forgets to keep the result.
    mModel.mFlags.WithNewColor(with_alpha(color, data.mAlpha * color.GetAlpha()));
  }
}

void CReticleOffScreen::Draw(const CMatrix3f& rotation, const CStateManager& mgr,
                             const SUpdateData& data) const {
  CGuiRenderCommandState& state = *GameLogicMP1(mgr).GuiRenderCommandState();
  const CTransform4f scale(build_scale(gpTweakTargeting->mReticule.x258_),
                           CVector3f::skZeroVector);
  mModel.RenderPreHUD(state, CTransform4f(rotation, mModel.mPosition) * scale);
}
