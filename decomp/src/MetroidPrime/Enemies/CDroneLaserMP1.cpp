#include "MetroidPrime/Enemies/CDroneLaserMP1.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "Kyoto/Graphics/ExposureUsage.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleSystemParms.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "rstl/optional_object.hpp"

CDroneLaserMP1::CDroneLaserMP1(CStateManager& mgr, const CEntityInfoMP1& info,
                               const CTransform4f& xf, CObjectId particle)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic),
            CActorParametersMP1().HotInThermal(true), kInvalidUniqueId)
, mParticleData(mgr)
, mWallIntersection(CVector3f::skZeroVector)
, mBeamDesc(NParticleUtilsMP1::build_gen_description(
      particle, GetOwnerGOC()->EntityGOC()->GetAreaAssetId()))
, mBeamParticle(NParticleUtilsMP1::elementgen_build(
      GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), mBeamDesc,
      NParticleUtilsMP1::build_params(mgr, *GetOwnerGOC()->EntityGOC()->GetArea(), &info,
                                      mParticleData.mData))) {
  mGeometry.reset(CStreamedGeometrySceneNodeProxy::Build(
      GetOwnerGOC()->EntityGOC()->GetArea()->GetSceneProxy(), "CDroneLaserMP1_StreamedGeoProxy", xf,
      true, CStreamedGeometrySceneNodeProxy::kDS_Sort1));
}

CDroneLaserMP1::~CDroneLaserMP1() {}

void CDroneLaserMP1::SetWallIntersection(CStateManager& mgr, const CVector3f& pos,
                                         const CVector3f& direction) {
  mWallIntersection = pos;
  NParticleUtilsMP1::elementgen_set_orientation(
      *mBeamParticle, CTransform4f::LookAt(CVector3f::skZeroVector, direction,
                                           CVector3f::skUpVector, 1.9073486e-06f));
  NParticleUtilsMP1::elementgen_set_translation(*mBeamParticle, pos);
}

void CDroneLaserMP1::Think(float dt, CStateManager& mgr) {
  mBeamParticle->Update(dt, NParticle::TUpdateFlags(1));
}

void CDroneLaserMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                     CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  switch (msg) {
  case kSM_Activate:
    mBeamParticle->EnableSystem(true);
    break;
  case kSM_Deactivate:
    mBeamParticle->EnableSystem(false);
    mBeamParticle->DestroyParticles(CParticleGen::kR_Yes);
    break;
  case kSM_Registered:
    mParticleData.SetupProxy(mgr, *GetOwnerGOC());
    break;
  case kSM_Deleted:
    mGeometry.reset();
    break;
  default:
    break;
  }
}

void CDroneLaserMP1::CalculateRenderBounds() {
  CAABox bounds = CAABox::skInvertedBox;
  const CVector3f diff = mWallIntersection - GetTranslation();
  const float length = diff.Magnitude();
  bounds.AccumulateBounds(GetTranslation());
  bounds.AccumulateBounds(mWallIntersection + (0.1f * length) * GetTransform().GetColumn(1));
  bounds.AccumulateBounds(mWallIntersection - (0.1f * length) * GetTransform().GetColumn(1));
  SetRenderBounds(bounds);
}

void CDroneLaserMP1::AddToRenderer(const CFrustumPlanes& frustum, const CStateManager& mgr) const {
  GameLogicMP1(mgr).AddParticleGen(*mBeamParticle, 0.f);
  EnsureRendered(mgr);
}

void CDroneLaserMP1::Render(const CStateManager& mgr) const {
  const CPlayerStateMP1::EPlayerVisorMP1 visor =
      GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr);
  const float exposure = mgr.SceneManager()->GetPostFXManager()->GetInverseExposure(kEU_Auto);
  const float scale = (visor == CPlayerStateMP1::kPV_Thermal ? 0.75f : 1.f) * exposure;
  if (visor == CPlayerStateMP1::kPV_Thermal) {
    RenderBeam(4, 0.02f,
               CColor4f::ScaleRGB(
                   CGraphicsMath::SRGB_To_Linear(CColor4f(2.f, 0.4f, 0.4f, 1.f)), scale),
               true);
    RenderBeam(5, 0.05f,
               CColor4f::ScaleRGB(
                   CGraphicsMath::SRGB_To_Linear(CColor4f(0.4f, 0.f, 0.f, 0.5f)), scale),
               false);
  } else {
    RenderBeam(4, 0.02f,
               CGraphicsMath::SRGB_To_Linear(
                   CColor4f::ScaleRGB(CColor4f(2.f, 0.4f, 0.4f, 1.f), scale)),
               true);
    RenderBeam(5, 0.05f,
               CGraphicsMath::SRGB_To_Linear(
                   CColor4f::ScaleRGB(CColor4f(0.4f, 0.f, 0.f, 0.5f), scale)),
               false);
  }
}

void CDroneLaserMP1::RenderBeam(uint subdivisions, float radius, const CColor4f& color,
                                bool additive) const {
  if (GetActive()) {
    const CVector3f diff = mWallIntersection - GetTranslation();
    const float length = diff.Magnitude();
    const CTransform4f xf(CTransform4f::LookAt(GetTranslation(), mWallIntersection,
                                               CVector3f::skUpVector, 1.9073486e-06f));
    const uint count = subdivisions + 1;
    mGeometry->BeginDrawRequest(
        kPrim_TriangleStrip, count * 2, kCM_None, SBlendModeState(additive ? kBM_Add : kBM_Additive),
        SDepthModeState(additive ? kDM_TestAndWrite : kDM_Test), CTransform4f::skIdentity,
        rstl::optional_object< CToken >());
    const float step = 6.2831855f / subdivisions;
    float angle = 0.f;
    for (uint i = 0; i < count; ++i) {
      const float cosine = CMath::FastCosR(angle);
      const float sine = CMath::FastSinR(angle);
      const CVector3f offset(cosine * radius, sine * radius, 0.f);
      mGeometry->AddVertex(xf * offset, CVector2f(0.f, cosine), color);
      mGeometry->AddVertex(xf * (CVector3f(0.f, 0.f, length) + offset), CVector2f(length, cosine),
                           color);
      angle += step;
    }
    mGeometry->EndDrawRequest();
  }
}
