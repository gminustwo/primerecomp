#include "MetroidPrime/CExplosionMP1.hpp"

#include "Kyoto/Threads/CThread.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Particles/CElectricDescription.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CGenDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "Reprimed.hpp"

void* CExplosionMP1::TypesMatch(int type) const {
  if (type == kTI_CExplosionMP1) {
    return const_cast< CExplosionMP1* >(this);
  }
  return CEffectMP1::TypesMatch(type);
}

CExplosionMP1::CExplosionMP1(CStateManager& mgr, const TLockedToken< CGenDescription >& particle,
                             CGameArea& area, const CEntityInfoMP1& info, const CTransform4f& xf,
                             uint flags, const CVector3f& scale, const CColor4f& color)
: CEffectMP1(mgr, info, xf)
, mParticle(NParticleUtilsMP1::elementgen_build(
      area.GetSceneProxy(), particle,
      NParticleUtilsMP1::build_params(mgr, area, info, mParticleData.mData,
                                      (flags & kF_Unknown1) != 0
                                          ? NParticleUtilsMP1::kOSF_Unknown2
                                          : NParticleUtilsMP1::kOSF_Unknown1)))
, mUpdating(false)
, mParticleId(TToken< CGenDescription >(particle).GetObjectTag().GetId())
, mDrawApartInThermal((flags & kF_DrawApartInThermal) != 0)
, mHasBounds(true)
, mDrawApartInXRay((flags & kF_DrawApartInXRay) != 0)
, mFixedTimeStep((flags & kF_FixedTimeStep) != 0)
, mHideInXRay((flags & kF_HideInXRay) != 0)
, mAge(0.f) {
  SetThermalFlags((flags & kF_Cold) != 0 ? kTF_Cold : kTF_Hot);
  NParticleUtilsMP1::particlegen_set_global_translation(*mParticle, xf.GetTranslation());
  NParticleUtilsMP1::particlegen_set_orientation(*mParticle, xf.GetRotation().AsOrthonormalized());
  NParticleUtilsMP1::particlegen_set_global_scale(*mParticle, scale);
  NParticleUtilsMP1::particlegen_set_modulation_color(*mParticle, CColor4i::FromColor4f(color));
}

// Leaves two fields as they are; the game never makes one of these.
CExplosionMP1::CExplosionMP1(CStateManager& mgr,
                             const TLockedToken< CElectricDescription >& electric, CGameArea& area,
                             const CEntityInfoMP1& info, const CTransform4f& xf, uint flags,
                             const CVector3f& scale, const CColor4f& color)
: CEffectMP1(mgr, info, xf)
, mParticle(NParticleUtilsMP1::electric_build(
      area.GetSceneProxy(), electric,
      NParticleUtilsMP1::build_params(mgr, area, &info, mParticleData.mData)))
, mParticleId(TToken< CElectricDescription >(electric).GetObjectTag().GetId())
, mDrawApartInThermal((flags & kF_DrawApartInThermal) != 0)
, mHasBounds(true)
, mDrawApartInXRay((flags & kF_DrawApartInXRay) != 0)
, mFixedTimeStep((flags & kF_FixedTimeStep) != 0)
, mHideInXRay((flags & kF_HideInXRay) != 0) {
  SetThermalFlags((flags & kF_Cold) != 0 ? kTF_Cold : kTF_Hot);
  NParticleUtilsMP1::particlegen_set_global_translation(*mParticle, xf.GetTranslation());
  NParticleUtilsMP1::particlegen_set_orientation(*mParticle, xf.GetRotation());
  NParticleUtilsMP1::particlegen_set_global_scale(*mParticle, scale);
  NParticleUtilsMP1::particlegen_set_modulation_color(*mParticle, CColor4i::FromColor4f(color));
}

CExplosionMP1::~CExplosionMP1() { WaitForParticleUpdateJobComplete(); }

void CExplosionMP1::WaitForParticleUpdateJobComplete() {
  while (__atomic_load_n(&mUpdating, __ATOMIC_ACQUIRE)) {
    CThread::YieldCurrentThread();
  }
}

void CExplosionMP1::AddToRenderer(const CFrustumPlanes& planes, const CStateManager& mgr) const {
  if (GetPreRenderClipped()) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mHideInXRay &&
      logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay) {
    return;
  }
  if ((mDrawApartInThermal && logic.GetThermalFlag() == 0) ||
      (mDrawApartInXRay &&
       logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_XRay)) {
    EnsureRendered(mgr);
  } else {
    logic.AddParticleGen(*mParticle, 0.f);
  }
}

void CExplosionMP1::PreRender(CStateManager& mgr, const CFrustumPlanes& planes) {
  CActorMP1::PreRender(mgr, planes);
  SetPreRenderClipped(!mHasBounds || !planes.BoxInFrustumPlanes(GetRenderBoundsCached()));
}

void CExplosionMP1::Think(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mParticle->IsSystemDeletable()) {
    logic.DeleteObjectRequest(GetUniqueId());
    return;
  }
  if (GetTransformDirty()) {
    NParticleUtilsMP1::particlegen_set_global_translation(*mParticle, GetTranslation());
    NParticleUtilsMP1::particlegen_set_orientation(*mParticle,
                                                   GetTransform().GetRotation().AsOrthonormalized());
    ClearTransformDirty();
  }
  mAge += dt;
  if (mAge > 15.f) {
    logic.DeleteObjectRequest(GetUniqueId());
  } else {
    QueueParticleUpdateJob(mFixedTimeStep ? PORT_TIME_STEP : dt);
  }
}

void CExplosionMP1::QueueParticleUpdateJob(float dt) {
  if (__atomic_load_n(&mUpdating, __ATOMIC_ACQUIRE)) {
    return;
  }
  mUpdatedParticle = mParticle;
  __atomic_store_n(&mUpdating, true, __ATOMIC_RELEASE);
  if (mUpdatedParticle) {
    CParticleResourceRef::QueueParticleUpdateJobData(
        mUpdatedParticle.get(), double(dt), NParticle::DefaultUpdateFlags(),
        TFunctorR< void, const CParticleGenUpdateJobData& >(
            this, &CExplosionMP1::OnParticleGenUpdateJobComplete));
  }
}

void CExplosionMP1::CalculateRenderBounds() {
  const rstl::optional_object< CAABox > bounds =
      NParticleUtilsMP1::particlegen_get_bounds(*mParticle);
  if (bounds.valid()) {
    SetRenderBounds(*bounds);
    mHasBounds = true;
  } else {
    mHasBounds = false;
    SetRenderBounds(CAABox(GetTranslation(), GetTranslation()));
  }
}

void CExplosionMP1::Render(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetThermalFlag() == 0 && mDrawApartInThermal) {
    NParticleUtilsMP1::set_particle_use_subtractive_blend(true);
    NParticleUtilsMP1::render_particle(mgr, *logic.RenderCommandState(), *mParticle, 1.f);
    NParticleUtilsMP1::set_particle_use_subtractive_blend(false);
  } else {
    NParticleUtilsMP1::render_particle(mgr, *logic.RenderCommandState(), *mParticle, 1.f);
  }
}

uchar CExplosionMP1::GetFaceReflectMode() const {
  return mParticle ? mParticle->GetDescription()->GetFaceReflectMode() : uchar(0);
}

// How bright its light is on the face in the visor, and how long it has been.
bool CExplosionMP1::GetFaceReflectParams(CColor4f& color, float& time) const {
  if (mParticle && mParticle->GetRenderBounds().valid()) {
    time = mAge;
    color = mParticle->GetModulationColor().AsColor4f();
    return true;
  }
  return false;
}

void CExplosionMP1::OnParticleGenUpdateJobComplete(const CParticleGenUpdateJobData& data) {
  mUpdatedParticle.reset();
  __atomic_store_n(&mUpdating, false, __ATOMIC_RELEASE);
}
