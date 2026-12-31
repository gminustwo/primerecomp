#include "MetroidPrime/CVisorFlareMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CRayCastResultMP1.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CIncludeExcludeCollisionFilterMP1.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "libm.h"

static const CIncludeExcludeCollisionFilterMP1 skRayFilter(CMaterialFilterMP1::MakeIncludeExclude(
    CMaterialListMP1(kMT_Solid), CMaterialListMP1(kMT_SeeThrough)));

static inline CStateManagerGameLogicMP1* GameLogic(const CStateManager& mgr) {
  return static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic());
}

static inline bool IsZero(float v) { return __builtin_fabsf(v) < 1e-5f; }

CVisorFlareMP1::CFlareDefMP1::CFlareDefMP1(const CObjectId& owner, const CObjectId& texture,
                                           float pos, float scale, CColor4f color)
: mPosition(pos), mScale(scale), mColor(color) {
  if (gpResourceStore != nullptr) {
    mTexture = gpResourceStore->GetObj(NTextureFormat::build_texture_tag(texture, owner));
    mTexture->Lock();
  }
}

CVisorFlareMP1::CVisorFlareMP1(const CObjectId& area, EBlendMode blendMode, bool distanceScaled,
                               float fadeTime, float angularFalloff, float rotationScale,
                               EThermalMode thermalMode, ECombatMode combatMode,
                               const rstl::vector< CFlareDefMP1 >& flares)
: mBlendMode(blendMode)
, mFlareDefs(flares)
, mDistanceScaled(distanceScaled)
, mFadeTime(CMath::NeonMax(fadeTime, 1e-4f))
, mAngularFalloff(angularFalloff)
, mRotationScale(rotationScale)
, mIntensity(0.f)
, mOcclusionTime(0.f)
, mThermalMode(thermalMode)
, mCombatMode(combatMode)
, mAreaId(area) {}

void CVisorFlareMP1::Update(float dt, const CVector3f& pos, const CActorMP1* actor,
                            CStateManager& mgr) {
  CStateManagerGameLogicMP1* const logic = GameLogic(mgr);
  const CPlayerStateMP1::EPlayerVisorMP1 visor = logic->GetPlayerState()->GetCurrentVisor();
  if ((visor == CPlayerStateMP1::kPV_Combat ||
       (mThermalMode != kTM_Never && visor == CPlayerStateMP1::kPV_Thermal)) &&
      logic->GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed) {
    {
      const CVector3f camera =
          logic->GetCameraManager()->GetCurrentCameraTransform(mgr).GetColumn(3);
      CVector3f dir = pos - camera;
      const float distance = dir.Magnitude();
      dir = dir * (1.f / distance);

      TEntityList nearList;
      logic->BuildNearList(nearList, camera, dir, distance,
                           CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Occluder)), actor);
      TUniqueId id = kInvalidUniqueId;
      const CRayCastResultMP1 hit =
          logic->RayWorldIntersection(id, camera, dir, distance, skRayFilter, nearList);
      const float time = CMath::NeonMax((hit.IsValid() ? dt : -dt) + mOcclusionTime, 0.f);
      mOcclusionTime = mFadeTime < time ? mFadeTime : time;
    }

    const CTransform4f camera = logic->GetCameraManager()->GetCurrentCameraTransform(mgr);
    const CVector3f toFlare = pos - camera.GetColumn(3);
    mIntensity = 1.f - mOcclusionTime / mFadeTime;
    const float dot = CVector3f::Dot(camera.GetColumn(2), toFlare.AsNormalized());
    mIntensity *= CMath::NeonMax(1.f - mAngularFalloff * 4.f * (1.f - dot), 0.f);
    if (mThermalMode == kTM_ColdScale) {
      logic->mThermalColdScale2 += mIntensity;
    }
    logic->SetXc08(1.f - mIntensity);
  }

  if (mProxy.get() == nullptr) {
    if (const rstl::ncrc_ptr< const CGameArea > area =
            mgr.AreaManager()->GetLoadedAreaByAssetId(mAreaId)) {
      mProxy.reset(CStreamedGeometrySceneNodeMPTProxy::Build(
          area->GetSceneProxy(), "CVisorFlareMP1_StreamedGeoProxy", CTransform4f::skIdentity, true,
          CStreamedGeometrySceneNodeMPTProxy::kST_ThermalFlare));
    }
  }
}

void CVisorFlareMP1::Render(const CVector3f& pos, const CStateManager& mgr) const {
  if (IsZero(mOcclusionTime - mFadeTime)) {
    return;
  }
  const CStateManagerGameLogicMP1* const logic = GameLogic(mgr);
  if (logic->GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed) {
    return;
  }

  switch (logic->GetPlayerState()->GetActiveVisor(mgr)) {
  case CPlayerStateMP1::kPV_Combat:
    if (mCombatMode != kCM_Draw) {
      return;
    }
    break;
  case CPlayerStateMP1::kPV_Thermal:
    if (mThermalMode != kTM_Draw) {
      return;
    }
    break;
  default:
    return;
  }

  const CTransform4f camera = logic->GetCameraManager()->GetCurrentCameraTransform(mgr);
  const CVector3f cameraPos = camera.GetColumn(3);
  CVector3f toCamera = cameraPos - pos;
  const float distance = toCamera.NormalizeWithMagnitude();
  if (IsZero(mIntensity)) {
    return;
  }

  const CVector3f forward = camera.GetColumn(2);
  float angle = 0.f;
  if (!IsZero(mRotationScale)) {
    const CVector3f a =
        CVector3f(pos.GetX() - cameraPos.GetX(), 0.f, pos.GetZ() - cameraPos.GetZ()).AsNormalized();
    const CVector3f b = CVector3f(forward.GetX(), 0.f, forward.GetZ()).AsNormalized();
    float between = acos(CVector3f::Dot(a, b));
    if (a.GetZ() * b.GetX() - a.GetX() * b.GetZ() < 0.f) {
      between = -between;
    }
    angle = mRotationScale * between;
  }

  const int thermalFlag = logic->GetThermalFlag();
  mProxy->SetSortType(thermalFlag != 0 ? CStreamedGeometrySceneNodeMPTProxy::kST_ThermalFlare
                                       : CStreamedGeometrySceneNodeMPTProxy::kST_Flare);
  // As far behind the camera, mirrored.
  const CVector3f mirrored =
      cameraPos + (toCamera - forward * 2.f * CVector3f::Dot(toCamera, forward)) * distance;
  for (int i = 0; i < mFlareDefs.size(); ++i) {
    const CFlareDefMP1& flare = mFlareDefs[i];
    const CVector3f origin =
        mirrored * flare.GetPosition() + pos * (1.f - flare.GetPosition());
    const CTransform4f xf =
        CTransform4f::LookAt(origin, cameraPos, CVector3f::skUpVector, 1.9073486e-6f);
    if (BeginRenderFlare(flare, CTransform4f::skIdentity)) {
      float scale = mIntensity * 0.5f * flare.GetScale();
      if (mDistanceScaled) {
        const CVector3f offset = origin - cameraPos;
        if (offset.IsNormalizable()) {
          scale *= offset.Magnitude();
        }
      }
      float sin;
      float cos;
      if (IsZero(angle)) {
        sin = 0.f;
        cos = scale;
      } else {
        sin = scale * sinf(angle);
        cos = scale * cosf(angle);
      }
      if (thermalFlag != 0) {
        RenderFlareNormal(sin, cos, flare.GetColor(), xf, mgr);
      } else {
        RenderFlareInThermal(sin, cos, flare.GetColor(), xf, mgr);
      }
      EndRenderFlare(*logic->RenderCommandState());
    }
  }
}

bool CVisorFlareMP1::BeginRenderFlare(const CFlareDefMP1& flare, const CTransform4f& xf) const {
  if (mProxy.get() == nullptr) {
    return false;
  }
  const SBlendModeState blend(mBlendMode == kBM_Additive ? ::kBM_Additive : ::kBM_Alpha);
  const SDepthModeState depth(kDM_Always);
  mProxy->BeginDrawRequest(kPrim_TriangleStrip, 4, kCM_None, blend, depth, xf, flare.GetTexture());
  mProxy->SetViewProjectionType(SStreamedGeometryDrawRequest::kVPT_Normalized);
  return true;
}

// Where a corner of the flare is on the screen.
static inline CVector3f Project(const CTransform4f& xf, const CVector3f& corner,
                                const CTransform4f& camera, const CMatrix4f& projection) {
  const CVector3f offset = xf * corner - camera.GetColumn(3);
  return NDisplayManager::convert_camera_relative_point_to_unclipped_normalized_space(
      camera.TransposeRotate(offset), projection);
}

void CVisorFlareMP1::RenderFlareInThermal(float sin, float cos, CColor4f color,
                                          const CTransform4f& xf, const CStateManager& mgr) const {
  const CDisplayManager* const display = mgr.DisplayManager();
  const CMatrix4f projection = display->BuildProjectionMatrix(mgr);
  const CTransform4f& camera = display->GetCurrentCameraToWorldTransform(mgr);
  // The brighter the red, the hotter.
  color = CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetRed() * mIntensity);
  const float exposure = mgr.SceneManager()->GetPostFXManager()->GetInverseExposure(kEU_Auto);
  color = CColor4f::ScaleRGB(CGraphicsMath::SRGB_To_Linear(color), exposure);
  mProxy->SetTextureModColor(color);

  mProxy->AddVertex(Project(xf, CVector3f(sin - cos, sin + cos, 0.f), camera, projection),
                    CVector2f(0.f, 1.f), color);
  mProxy->AddVertex(Project(xf, CVector3f(sin + cos, cos - sin, 0.f), camera, projection),
                    CVector2f(1.f, 1.f), color);
  mProxy->AddVertex(Project(xf, CVector3f(-(sin + cos), -(cos - sin), 0.f), camera, projection),
                    CVector2f(0.f, 0.f), color);
  mProxy->AddVertex(Project(xf, CVector3f(cos - sin, -cos - sin, 0.f), camera, projection),
                    CVector2f(1.f, 0.f), color);
}

void CVisorFlareMP1::RenderFlareNormal(float sin, float cos, CColor4f color, const CTransform4f& xf,
                                       const CStateManager& mgr) const {
  const CDisplayManager* const display = mgr.DisplayManager();
  const CMatrix4f projection = display->BuildProjectionMatrix(mgr);
  const CTransform4f& camera = display->GetCurrentCameraToWorldTransform(mgr);
  color =
      CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha() * mIntensity);
  mProxy->SetTextureModColor(color);

  mProxy->AddVertex(Project(xf, CVector3f(sin - cos, sin + cos, 0.f), camera, projection),
                    CVector2f(0.f, 1.f), color);
  mProxy->AddVertex(Project(xf, CVector3f(sin + cos, cos - sin, 0.f), camera, projection),
                    CVector2f(1.f, 1.f), color);
  mProxy->AddVertex(Project(xf, CVector3f(-(sin + cos), -(cos - sin), 0.f), camera, projection),
                    CVector2f(0.f, 0.f), color);
  mProxy->AddVertex(Project(xf, CVector3f(cos - sin, -cos - sin, 0.f), camera, projection),
                    CVector2f(1.f, 0.f), color);
}

void CVisorFlareMP1::EndRenderFlare(CGameRenderCommandState& state) const {
  mProxy->EndDrawRequest(state, 2, CStreamedGeometrySceneNodeMPTProxy::kUFBTO_No,
                         CStreamedGeometrySceneNodeMPTProxy::kUDTM_No);
}
