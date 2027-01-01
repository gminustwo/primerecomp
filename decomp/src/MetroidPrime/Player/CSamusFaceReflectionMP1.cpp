#include "MetroidPrime/Player/CSamusFaceReflectionMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CAnimDataMP1.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CExplosionMP1.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSamusFaceReflectionLooseData.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "libm.h"
#include "rstl/string.hpp"

#define NEW new ("NA", nullptr)

namespace {

const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

enum EFaceAnimation { kFA_Ready, kFA_EyesLeft, kFA_EyesRight };

const rstl::string skFaceAnimations[] = {
    rstl::string_l("B_ready_face"),
    rstl::string_l("B_eyesleft_face"),
    rstl::string_l("B_eyesright_face"),
};
const rstl::string skFaceCharacter(rstl::string_l("Node1"));
const CTransform4f skFaceModelViewAdjust =
    CTransform4f::Scale(0.3f) * CTransform4f::Translate(CVector3f(0.f, 0.f, -0.5f));
const CRelAngle skMaxExplosionAngle = CRelAngle::FromDegrees(55.f);

inline CModelDataMP1* NewFaceModel(const CStateManager& mgr) {
  const CAnimResMPT res(gpResourceFactory->GetResourceIdByName("ACS_SamusFace")->GetId(),
                        CScale3f(CVector3f::skOneVector), skFaceCharacter, skFaceAnimations[kFA_Ready], true);
  return NEW CModelDataMP1(mgr, mgr.SceneManager()->GetMasterScene(), res, CAnimDataMP1::kTM_Unknown1,
                           CModelLightingDataMP1::Default());
}

} // namespace

const int CSamusFaceReflectionMP1::sFaceReflectionMode = 1;

CSamusFaceReflectionMP1::CSamusFaceReflectionMP1(const CStateManager& mgr)
: mModelData(NewFaceModel(mgr))
, mColor(0.f, 0.f, 0.f, 0.f)
, mLookDir(CVector3f::skForwardVector.GetX(), CVector3f::skForwardVector.GetY(), CVector3f::skForwardVector.GetZ())
, x24_(1)
, mHidden(true) {}

void CSamusFaceReflectionMP1::Update(float dt, const CStateManager& mgr, CRandom16& random) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const CFirstPersonCameraMP1* const camera =
          TCastToPtr< CFirstPersonCameraMP1 >(logic.GetCameraManager()->GetCurrentCamera(mgr))) {
    camera->GetTransform();
    mModelData->AdvanceAnimation(dt, mgr, random);
    if (logic.GetPlayer()->GetAreaId() == kInvalidAreaUniqueId) {
      return;
    }

    const CMatrix3f matrix = camera->GetTransform().BuildMatrix3f();
    const CUnitVector3f lookDir(matrix.GetColumn(2));
    const CVector3f right = matrix.GetColumn(0);
    const float turn =
        (mLookDir.GetY() * -right.GetY() - right.GetX() * mLookDir.GetX()) - right.GetZ() * mLookDir.GetZ();
    const float limit = sinf(gpTweakPlayer->GetFreeLookSpeed() * gpTweakGui->GetFaceReflectionLookSpeedScale() * dt);
    mLookDir = lookDir;
    const EFaceAnimation animation =
        __builtin_fabsf(turn) < limit ? kFA_Ready : (turn < 0.f ? kFA_EyesLeft : kFA_EyesRight);
    const int id = mModelData->GetAnimationData()->GetAnimIdByName(CStringHashedCase(skFaceAnimations[animation]));
    if (mModelData->GetAnimationData()->GetCurrentAnimation() != id) {
      mModelData->AnimationData()->SetAnimation(CAnimPlaybackParmsMP1(id, CAnimPlaybackParmsMP1::kL_Yes, false));
    }
  }
}

void CSamusFaceReflectionMP1::PreRender(CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const SLdrSamusFaceReflectionLooseData* const data = logic.GetVisorEffectManager()->GetFaceReflectionData();
  const float alpha = logic.GetVisorEffectManager()->GetFaceReflectionAlphaModifier();
  const rstl::vector< TUniqueId >& explosions = logic.GetVisorEffectManager()->GetExplosionIds();
  if (alpha == 0.f || explosions.empty() ||
      TCastToPtr< CFirstPersonCameraMP1 >(logic.GetCameraManager()->GetCurrentCamera(mgr)) == nullptr) {
    mHidden = true;
    return;
  }

  CColor4f color(0.f, 0.f, 0.f, 0.f);
  mHidden = true;
  mModelData->AnimationData()->PreRender(mgr);
  if (data == nullptr) {
    return;
  }

  for (const TUniqueId id : explosions) {
    const CExplosionMP1GOC* const component =
        TCastToPtr< CExplosionMP1GOC >(mgr.ObjectManager().GetComponentById(id));
    if (component == nullptr) {
      continue;
    }
    const rstl::optional_object< CExplosionMP1 >& explosion = component->GetOptExplosionMP1();
    if (!explosion.valid() || !explosion->GetHasBounds()) {
      continue;
    }
    if (const CFirstPersonCameraMP1* const camera =
            TCastToPtr< CFirstPersonCameraMP1 >(logic.GetCameraManager()->GetCurrentCamera(mgr))) {
      const CVector3f forward = camera->GetTransform().GetColumn(2);
      const CVector3f center = explosion->GetRenderBoundsCached().GetCenterPoint();
      const CVector3f direction = center - camera->GetTranslation();
      if (!CVector3f::IsAngleBetweenLessThan(forward, direction, skMaxExplosionAngle)) {
        continue;
      }
    }

    const NParticle::EFaceReflectMode mode = NParticle::EFaceReflectMode(explosion->GetFaceReflectMode());
    float time = 0.f;
    CColor4f light(0.f, 0.f, 0.f, 0.f);
    if (!explosion->GetFaceReflectParams(light, time)) {
      continue;
    }
    float intensity;
    switch (mode) {
    case NParticle::kFRM_Unknown1:
      intensity = data->mMode1.mSpline.EvaluateAt(time, nullptr) * data->mMode1.mIntensity;
      break;
    case NParticle::kFRM_Unknown2:
      intensity = data->mMode2.mSpline.EvaluateAt(time, nullptr) * data->mMode2.mIntensity;
      break;
    case NParticle::kFRM_Unknown3:
      intensity = data->mMode3.mSpline.EvaluateAt(time, nullptr) * data->mMode3.mIntensity;
      break;
    default:
      continue;
    }
    if (intensity > 0.f) {
      mHidden = false;
      color = CColor4f::Add(CColor4f::Scale(light, intensity), color);
    }
  }

  if (!mHidden) {
    const float factor = alpha * logic.GetPlayerState()->GetVisorTransitionFactor();
    color = CColor4f::ByElementMin(color, skWhite);
    mColor = CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), factor * color.GetAlpha());
  }
}

void CSamusFaceReflectionMP1::Draw(const CStateManager& mgr) const {
  if (mHidden) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (const CFirstPersonCameraMP1* const camera =
          TCastToPtr< CFirstPersonCameraMP1 >(logic.GetCameraManager()->GetCurrentCamera(mgr))) {
    const CVector3f position = camera->GetTranslation();
    const CVector3f forward = camera->GetTransform().GetColumn(2);
    const CVector3f up = camera->GetTransform().GetColumn(1);
    const CQuaternion rotation = CQuaternion::FromMatrix(camera->GetTransform());

    const float distance =
        CTweakGuiMP1::FaceReflectionDistanceDebugValueToActualValue(gpTweakGui->GetFaceReflectionDistance());
    const float height =
        CTweakGuiMP1::FaceReflectionHeightDebugValueToActualValue(gpTweakGui->GetFaceReflectionHeight());
    const float aspect =
        CTweakGuiMP1::FaceReflectionAspectDebugValueToActualValue(gpTweakGui->GetFaceReflectionAspect());
    const float orthoWidth =
        CTweakGuiMP1::FaceReflectionOrthoWidthDebugValueToActualValue(gpTweakGui->GetFaceReflectionOrthoWidth());
    const float orthoHeight =
        CTweakGuiMP1::FaceReflectionOrthoHeightDebugValueToActualValue(gpTweakGui->GetFaceReflectionOrthoHeight());

    CModelDataMP1::SCameraData view;
    view.mProjection = CGraphicsMath::BuildProjectionMatrix(SProjectionState::BuildOrthographic(
        CAABox(
        CVector3f(aspect * -orthoWidth, -orthoHeight, -10.f), CVector3f(aspect * orthoWidth, orthoHeight, 10.f))));
    view.x40_ = position;
    view.x4c_ = position + camera->GetTransform().GetColumn(2);

    const CTransform4f xf =
        CTransform4f(rotation.BuildTransform(), position + forward * distance + up * height) * skFaceModelViewAdjust;
    if (logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Combat) {
      const CModelFlagsMPT flags = CModelFlagsMPT::Additive(mColor).DepthCompareUpdate(true, true);
      CGameRenderCommandState& state = *logic.RenderCommandState();
      mModelData->RenderFaceReflection(state, CModelDataMP1::GetRenderingModel(mgr), xf, flags, &view);
    }
  }
}
