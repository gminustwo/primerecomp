#include "MetroidPrime/HUD/CReticleCrosshair.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"
#include "rstl/string.hpp"

using namespace NGuiReticlesMP1;

static const float kDistance = 0.0f;

CReticleCrosshair::CReticleCrosshair()
: CReticle(TFlags(0), TReticleStates(1 << kRS_Combat | 1 << kRS_XRay | 1 << kRS_Thermal))
, mModel(gpResourceStore->GetObj("CMDL_Crosshairs")) {}

CReticleCrosshair::~CReticleCrosshair() {}

void CReticleCrosshair::Touch(IObjectStore& store, const CObjectId& area,
                              const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mModel.mProxy.get() == nullptr) {
    mModel.InitializeProxy(store, area, scene, rstl::string_l("ReticleOffScreen").data());
  }
}

void CReticleCrosshair::Update(float dt, const CStateManager& mgr, SUpdateData& data) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mModel.IsValid()) {
    if (logic.GetPlayer()->IsShowingCrosshairs() &&
        logic.GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Scan) {
      mModel.mAlpha =
          data.mAlpha *
          __builtin_fminf(mModel.mAlpha + dt / gpTweakTargeting->mCrosshairsScaleDur, 1.0f);
    } else {
      mModel.mAlpha =
          data.mAlpha *
          __builtin_fmaxf(mModel.mAlpha - dt / gpTweakTargeting->mCrosshairsScaleDur, 0.0f);
    }
    if (mModel.mAlpha > 0.0f) {
      const CStateManagerGameLogicMP1& game = GameLogicMP1(mgr);
      const CTransform4f xf = game.GetCameraManager()->GetCurrentCameraTransform(mgr);
      const CVector3f origin = xf.GetColumn(3);
      const CVector3f direction =
          (game.GetPlayer()->GetAimingCursor().GetCursorOnPlane() - origin).AsNormalized();
      mModel.mPosition = origin + direction * kDistance;
      const CColor4f& color = gpTweakTargeting->mCrosshairsColor;
      mModel.mFlags =
          CModelFlagsMPT::Additive(with_alpha(color, color.GetAlpha() * mModel.mAlpha))
              .DepthCompareUpdate(false, false)
              .CullModeOff();
      SetShouldRender(true);
      return;
    }
  }
  SetShouldRender(false);
}

void CReticleCrosshair::Draw(const CMatrix3f& rotation, const CStateManager& mgr,
                             const SUpdateData& data) const {
  CGuiRenderCommandState& state = *GameLogicMP1(mgr).GuiRenderCommandState();
  const CTransform4f scale = CTransform4f::Scale(mModel.mAlpha);
  mModel.RenderPreHUD(state, CTransform4f(rotation, mModel.mPosition) * scale);
}
