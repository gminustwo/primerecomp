#include "MetroidPrime/HUD/CTargetingManagerMP1.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/HUD/CReticleCombatAiming.hpp"
#include "MetroidPrime/HUD/CReticleCrosshair.hpp"
#include "MetroidPrime/HUD/CReticleGrapple.hpp"
#include "MetroidPrime/HUD/CReticleOffScreen.hpp"
#include "MetroidPrime/HUD/CReticleOrbitIndicator.hpp"
#include "MetroidPrime/HUD/CReticleOrbitLock.hpp"
#include "MetroidPrime/HUD/CReticlePointerCenter.hpp"
#include "MetroidPrime/HUD/CReticleScanTarget.hpp"
#include "MetroidPrime/HUD/CHudDecoInterfaceMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"

using namespace NGuiReticlesMP1;

static const int kNumReticles = 8;

CTargetingManagerMP1::CTargetingManagerMP1(const CStateManager& mgr) {
  mReticles.reserve(kNumReticles);
  mReticles.push_back(rstl::single_ptr< CReticle >(NEW CReticleOffScreen()));
  mReticles.push_back(rstl::single_ptr< CReticle >(NEW CReticleCombatAiming()));
  mReticles.push_back(rstl::single_ptr< CReticle >(NEW CReticleScanTarget()));
  mReticles.push_back(rstl::single_ptr< CReticle >(NEW CReticleOrbitIndicator()));
  mReticles.push_back(rstl::single_ptr< CReticle >(NEW CReticleOrbitLock()));
  mReticles.push_back(rstl::single_ptr< CReticle >(NEW CReticleCrosshair()));
  mReticles.push_back(rstl::single_ptr< CReticle >(NEW CReticleGrapple()));
  mReticles.push_back(rstl::single_ptr< CReticle >(NEW CReticlePointerCenter()));
}

CTargetingManagerMP1::~CTargetingManagerMP1() {}

void CTargetingManagerMP1::Update(float dt, const CStateManager& mgr,
                                  const IHudDecoInterfaceMP1* deco) {
  mData.Update(dt, mgr);
  if (deco != nullptr) {
    deco->UpdateReticleData(mData);
  } else {
    mData.mScanState = 0;
  }
  for (rstl::single_ptr< CReticle >& reticle : mReticles) {
    reticle->Update(dt, mgr, mData);
  }
}

void CTargetingManagerMP1::Draw(const CStateManager& mgr, bool second) const {
  mData.mFlags.Set(kF_Second, second);
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed ||
      logic.GetCameraManager()->IsInCinematicCamera()) {
    return;
  }
  const CMatrix3f rotation =
      logic.GetCameraManager()->GetCurrentCameraTransform(mgr).BuildMatrix3f();
  for (const rstl::single_ptr< CReticle >& reticle : mReticles) {
    if (reticle->ShouldRender(mData.mFlags, mData.mState)) {
      reticle->Draw(rotation, mgr, mData);
    }
  }
}

void CTargetingManagerMP1::Touch(IObjectStore& store, const IFactory& factory,
                                 const CObjectId& area,
                                 const rstl::ncrc_ptr< CSceneProxy >& scene) {
  for (rstl::single_ptr< CReticle >& reticle : mReticles) {
    reticle->Touch(store, area, scene);
  }
}

bool CTargetingManagerMP1::CheckLoadComplete() { return true; }
