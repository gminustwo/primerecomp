#include "MetroidPrime/CWorldMapMP1.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CAutoMapControllerMP1.hpp"
#include "MetroidPrime/CMapAreaMP1.hpp"
#include "MetroidPrime/CMapWorldMP1.hpp"
#include "MetroidPrime/NMapInputMP1.hpp"
#include "MetroidPrime/NMapUtilsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakAutoMapperMP1.hpp"
#include "rstl/optional_object.hpp"

using NGuiMapFormat::CMapRenderState;

CWorldMapMP1::CWorldMapMP1() : mState(NGuiMapFormat::kS_WorldMap) { BuildRenderState(); }

CWorldMapMP1::~CWorldMapMP1() {}

void CWorldMapMP1::Init(const CStateManager& mgr, const CAutoMapControllerMP1& controller, const CGuiCamera& camera) {
  NMapUtilsMP1::set_map_render_dims(camera, mRenderState, rstl::optional_object< rstl::vector< CVector3f > >());
  mRenderState.mAlphaSurfaceVisited = gpTweakAutoMapper->mAlphaSurfaceVisited;
  mRenderState.mAlphaOutlineVisited = gpTweakAutoMapper->mAlphaOutlineVisited;
  mRenderState.mAlphaSurfaceUnvisited = gpTweakAutoMapper->mAlphaSurfaceUnvisited;
  mRenderState.mAlphaOutlineUnvisited = gpTweakAutoMapper->mAlphaOutlineUnvisited;
}

void CWorldMapMP1::BuildRenderState() {
  mRenderState.x20_ = CVector3f(0.f, 0.f, 0.f);
  mRenderState.x2c_ = CVector2f(gpTweakAutoMapper->x28_, gpTweakAutoMapper->x2c_);
  mRenderState.x34_ = static_cast< float >(gpTweakAutoMapper->x30_);
  mRenderState.mCameraDistance = gpTweakAutoMapper->mCamDist;
  mRenderState.mCameraAngle = gpTweakAutoMapper->mCamAngle;
  mRenderState.x98_ = CMapRenderState::kI_Out;
  mRenderState.x9c_ = CMapRenderState::kI_In;
  mRenderState.xa0_ = CMapRenderState::kI_Linear;
  mRenderState.mCameraInterpolation = CMapRenderState::kI_Linear;
  mRenderState.mPointInterpolation = CMapRenderState::kI_Out;
  mRenderState.mDepthInterpolation = CMapRenderState::kI_Out;
  mRenderState.mAlphaInterpolation = CMapRenderState::kI_Linear;
  mRenderState.x38_ = gpTweakAutoMapper->x24_;
}

void CWorldMapMP1::Update(const CStateManager& mgr, const CAutoMapControllerMP1& controller, const CGuiCamera& camera,
                          float dt, bool wholeScreen, CMapRenderState& out) {
  controller.RecalculateWorldSphere(mgr);
  NMapUtilsMP1::set_map_render_dims(camera, mRenderState, rstl::optional_object< rstl::vector< CVector3f > >());
  const float t = (mRenderState.mCameraDistance - gpTweakAutoMapper->mMinCamDist) /
                  (gpTweakAutoMapper->mMaxCamDist - gpTweakAutoMapper->mMinCamDist);
  mRenderState.mDrawDepth1 = 2.f - t;
  mRenderState.mDrawDepth2 = t * 0.f + 1.f;
  mRenderState.mPlayerAreaIndex = controller.GetPlayerAreaIndex();
  out = mRenderState;
}

void CWorldMapMP1::TransitionFrom(const CGuiCamera& camera, NGuiMapFormat::EState state, const CMapRenderState& from,
                                  float t, CMapRenderState& out) {
  switch (state) {
  case NGuiMapFormat::kS_Universe:
    mRenderState.mCameraOrientation = from.mCameraOrientation;
    mRenderState.mAreaPoint = from.mAreaPoint;
    mRenderState.xb8_[0] = from.xb8_[0];
    break;
  case NGuiMapFormat::kS_MiniMap:
    mRenderState.mCameraOrientation = from.mCameraOrientation;
    mRenderState.mCameraDistance = from.mCameraDistance;
    mRenderState.mAreaPoint = from.mAreaPoint;
    break;
  default:
    break;
  }
  mRenderState.Update(from, t, out);
  NMapUtilsMP1::set_map_render_dims(camera, out, rstl::optional_object< rstl::vector< CVector3f > >());
}

void CWorldMapMP1::ProcessInput(const CStateManager& mgr, CAutoMapControllerMP1& controller, const CFinalInput& input) {
  const float turnRight = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapCircleRight);
  const float turnLeft = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapCircleLeft);
  const float turnUp = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapCircleUp);
  const float turnDown = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapCircleDown);
  const float turnX = turnRight - turnLeft;
  const float turnY = turnUp - turnDown;
  NMapInputMP1::rotate_camera(turnX, turnY, mRenderState);
  const bool zoomed =
      NMapInputMP1::zoom_camera(mgr, input, gpTweakAutoMapper->mMinCamDist, gpTweakAutoMapper->mMaxCamDist, mRenderState);
  const float left = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapMoveLeft);
  const float right = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapMoveRight);
  const float forward = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapMoveForward);
  const float back = NMapInputMP1::get_analog(mgr, input, NControlCommands::kC_MapMoveBack);
  const float moveX = left - right;
  const float moveY = forward - back;
  const CVector3f offset = controller.GetUniverseOffsetForWorld(controller.GetFocusWorldIndex());
  if (!NMapInputMP1::is_near_zero(moveX) || !NMapInputMP1::is_near_zero(moveY)) {
    const CMatrix3f camera = NMapInputMP1::move_camera(input, moveX, moveY, mRenderState);
    mRenderState.mAreaPoint = controller.GetFocusWorld()->IGetMapWorld()->ConstrainToWorldVolume(
        mRenderState.mAreaPoint, offset, camera.GetColumn(2));
    controller.SetSelectionMode(1);
  } else {
    if (controller.GetSelectionMode() == 4) {
      const float speed = NMapUtilsMP1::get_base_camera_speed() * gpTweakAutoMapper->mCamPanUnitsPerFrame;
      const rstl::ncrc_ptr< CMapAreaMP1 > area = controller.GetSelectedMapArea();
      if (area.get() != nullptr &&
          NMapInputMP1::move_camera_to(area->GetBoundingBox().GetCenterPoint() + offset, speed, mRenderState)) {
        controller.SetSelectionMode(0);
      }
    }
    if (zoomed) {
      controller.SetSelectionMode(2);
      return;
    }
    if (!NMapInputMP1::is_near_zero(turnX) || !NMapInputMP1::is_near_zero(turnY)) {
      controller.SetSelectionMode(3);
      return;
    }
    if (controller.GetSelectionMode() == 4) {
      return;
    }
    controller.SetSelectionMode(0);
  }
  controller.UpdateSelectedWorldData(mgr, mRenderState);
}

NGuiMapFormat::EState CWorldMapMP1::GetState() const { return mState; }

CMapRenderState& CWorldMapMP1::RenderState() { return mRenderState; }

const CMapRenderState& CWorldMapMP1::GetRenderState() const { return mRenderState; }

float CWorldMapMP1::GetTransitionTime(const IMapMP1& from) const {
  switch (from.GetState()) {
  case NGuiMapFormat::kS_Universe:
    return gpTweakAutoMapper->mSwitchToFromUniverseTime;
  default:
    return gpTweakAutoMapper->mOpenMapScreenTime;
  }
}
