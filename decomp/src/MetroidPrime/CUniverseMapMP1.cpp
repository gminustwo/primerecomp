#include "MetroidPrime/CUniverseMapMP1.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CAutoMapControllerMP1.hpp"
#include "MetroidPrime/CMapAreaMP1.hpp"
#include "MetroidPrime/CMapWorldMP1.hpp"
#include "MetroidPrime/NMapInputMP1.hpp"
#include "MetroidPrime/NMapUtilsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakAutoMapperMP1.hpp"
#include "rstl/optional_object.hpp"

using NGuiMapFormat::CMapRenderState;

CUniverseMapMP1::CUniverseMapMP1() : mState(NGuiMapFormat::kS_Universe) { BuildRenderState(); }

CUniverseMapMP1::~CUniverseMapMP1() {}

void CUniverseMapMP1::Init(const CStateManager& mgr, const CAutoMapControllerMP1& controller,
                           const CGuiCamera& camera) {
  mRenderState.mAreaPoint =
      NMapUtilsMP1::get_area_point_of_interest(controller.GetFocusWorld(), controller.GetPlayerAreaAssetId());
  NMapUtilsMP1::set_map_render_dims(camera, mRenderState, rstl::optional_object< rstl::vector< CVector3f > >());
}

void CUniverseMapMP1::BuildRenderState() {
  mRenderState.x98_ = CMapRenderState::kI_Linear;
  mRenderState.x9c_ = CMapRenderState::kI_Linear;
  mRenderState.xa0_ = CMapRenderState::kI_Linear;
  mRenderState.mCameraInterpolation = CMapRenderState::kI_Linear;
  mRenderState.mPointInterpolation = CMapRenderState::kI_Out;
  mRenderState.mDepthInterpolation = CMapRenderState::kI_Out;
  mRenderState.mAlphaInterpolation = CMapRenderState::kI_Linear;
  mRenderState.mAlphaSurfaceVisited = 0.f;
  mRenderState.mAlphaOutlineVisited = 0.f;
  mRenderState.mAlphaSurfaceUnvisited = 0.f;
  mRenderState.mAlphaOutlineUnvisited = 0.f;
  mRenderState.mCameraAngle = gpTweakAutoMapper->mCamAngle;
  mRenderState.x20_ = CVector3f(0.f, 0.f, 0.f);
  mRenderState.x2c_ = CVector2f(gpTweakAutoMapper->x28_, gpTweakAutoMapper->x2c_);
  mRenderState.x34_ = static_cast< float >(gpTweakAutoMapper->x30_);
  mRenderState.mCameraDistance = gpTweakAutoMapper->mUniverseCamDist;
  mRenderState.x38_ = gpTweakAutoMapper->x24_;
}

void CUniverseMapMP1::Update(const CStateManager& mgr, const CAutoMapControllerMP1& controller,
                             const CGuiCamera& camera, float dt, bool wholeScreen, CMapRenderState& out) {
  controller.RecalculateWorldSphere(mgr);
  NMapUtilsMP1::set_map_render_dims(camera, mRenderState, rstl::optional_object< rstl::vector< CVector3f > >());
  const float t = (mRenderState.mCameraDistance - gpTweakAutoMapper->mMinUniverseCamDist) /
                  (gpTweakAutoMapper->mMinUniverseCamDist - gpTweakAutoMapper->mMaxUniverseCamDist);
  mRenderState.mDrawDepth1 = t * 0.f + 3.33f;
  out = mRenderState;
}

void CUniverseMapMP1::TransitionFrom(const CGuiCamera& camera, NGuiMapFormat::EState state,
                                     const CMapRenderState& from, float t, CMapRenderState& out) {
  if (state == NGuiMapFormat::kS_WorldMap) {
    mRenderState.mCameraOrientation = from.mCameraOrientation;
    mRenderState.mAreaPoint = from.mAreaPoint;
    mRenderState.mPlayerAreaIndex = from.mPlayerAreaIndex;
    for (int i = 0; i < 5; ++i) {
      mRenderState.xb8_[i] = from.xb8_[i];
    }
  }
  mRenderState.Update(from, t, out);
  NMapUtilsMP1::set_map_render_dims(camera, out, rstl::optional_object< rstl::vector< CVector3f > >());
}

void CUniverseMapMP1::ProcessInput(const CStateManager& mgr, CAutoMapControllerMP1& controller, const CFinalInput& input) {
  const float turnRight = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapCircleRight);
  const float turnLeft = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapCircleLeft);
  const float turnUp = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapCircleUp);
  const float turnDown = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapCircleDown);
  const float turnX = turnRight - turnLeft;
  const float turnY = turnUp - turnDown;
  NMapInputMP1::rotate_camera(turnX, turnY, mRenderState);
  const bool zoomed =
      NMapInputMP1::zoom_camera(mgr, input, gpTweakAutoMapper->mMinUniverseCamDist, gpTweakAutoMapper->mMaxUniverseCamDist, mRenderState);
  const float left = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapMoveLeft);
  const float right = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapMoveRight);
  const float forward = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapMoveForward);
  const float back = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapMoveBack);
  const float moveX = left - right;
  const float moveY = forward - back;
  if (!NMapInputMP1::is_near_zero(moveX) || !NMapInputMP1::is_near_zero(moveY)) {
    NMapInputMP1::move_camera(input, moveX, moveY, mRenderState);
    if (mRenderState.mAreaPoint.Magnitude() > 1600.f) {
      mRenderState.mAreaPoint = mRenderState.mAreaPoint.AsNormalized() * 1600.f;
    }
    controller.SetSelectionMode(1);
    controller.UpdateSelectedUniverseData(mgr, mRenderState);
  } else {
    if (controller.GetSelectionMode() == 4) {
      const float baseSpeed = NMapUtilsMP1::get_base_camera_speed();
      if (mRenderState.xb8_[3] != -1) {
        const float speed = baseSpeed * gpTweakAutoMapper->mCamPanUnitsPerFrame;
        const CMapWorldData& world = controller.GetMapDataByIndex(mRenderState.xb8_[3]);
        const int area = mRenderState.xb8_[4];
        const CVector3f target =
            area != -1 ? world.GetMapAreaData(area).mTransform.GetTranslation() : world.GetWorldCenterPoint();
        if (NMapInputMP1::move_camera_to(target, speed, mRenderState)) {
          controller.SetSelectionMode(0);
        }
      }
    }
    if (zoomed) {
      controller.SetSelectionMode(2);
    } else if (NMapInputMP1::is_near_zero(turnX) && NMapInputMP1::is_near_zero(turnY)) {
      if (controller.GetSelectionMode() != 4) {
        controller.SetSelectionMode(0);
      }
      controller.UpdateSelectedUniverseData(mgr, mRenderState);
    } else {
      controller.SetSelectionMode(3);
    }
  }
}

NGuiMapFormat::EState CUniverseMapMP1::GetState() const { return mState; }

CMapRenderState& CUniverseMapMP1::RenderState() { return mRenderState; }

const CMapRenderState& CUniverseMapMP1::GetRenderState() const { return mRenderState; }

float CUniverseMapMP1::GetTransitionTime(const IMapMP1& from) const {
  from.GetState();
  return gpTweakAutoMapper->mSwitchToFromUniverseTime;
}
