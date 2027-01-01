#include "MetroidPrime/CMiniMapMP1.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CAutoMapControllerMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CMapAreaMP1.hpp"
#include "MetroidPrime/CMapWorldInfoMP1.hpp"
#include "MetroidPrime/CMapWorldMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/NMapUtilsMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakAutoMapperMP1.hpp"

#include "libm.h"

using NGuiMapFormat::CMapRenderState;

CMiniMapMP1::CMiniMapMP1()
: mState(NGuiMapFormat::kS_MiniMap)
, mAreaOfInterest(CObjectId::Invalid())
, mPointOfInterest(0.f, 0.f, 0.f)
, mLastPointOfInterest(0.f, 0.f, 0.f) {
  BuildRenderState();
}

CMiniMapMP1::~CMiniMapMP1() {}

void CMiniMapMP1::Init(const CStateManager& mgr, const CAutoMapControllerMP1& controller, const CGuiCamera& camera) {
  mAreaOfInterest = controller.GetPlayerAreaAssetId();
  NMapUtilsMP1::set_map_render_dims(camera, mRenderState, mMapWindow);
  mRenderState.mCameraOrientation = NMapUtilsMP1::get_map_camera_orientation(mgr);
  mPointOfInterest = NMapUtilsMP1::get_area_point_of_interest(controller.GetFocusWorld(), mAreaOfInterest) +
                     controller.GetUniverseOffsetForWorld(controller.GetFocusWorldIndex());
  mLastPointOfInterest = mPointOfInterest;
  mRenderState.mAreaPoint = mPointOfInterest;
  mRenderState.mAlphaSurfaceVisited = gpTweakAutoMapper->mMiniAlphaSurfaceVisited;
  mRenderState.mAlphaOutlineVisited = gpTweakAutoMapper->mMiniAlphaOutlineVisited;
  mRenderState.mAlphaSurfaceUnvisited = gpTweakAutoMapper->mMiniAlphaSurfaceUnvisited;
  mRenderState.mAlphaOutlineUnvisited = gpTweakAutoMapper->mMiniAlphaOutlineUnvisited;
}

void CMiniMapMP1::BuildRenderState() {
  mRenderState.mCameraDistance = gpTweakAutoMapper->mMiniCamDist;
  mRenderState.mCameraAngle = gpTweakAutoMapper->mMiniCamAngle;
  mRenderState.x2c_ = CVector2f(gpTweakAutoMapper->x54_, gpTweakAutoMapper->x58_);
  mRenderState.x34_ = static_cast< float >(gpTweakAutoMapper->x5c_);
  mRenderState.x38_ = gpTweakAutoMapper->x24_;
  mRenderState.mDrawDepth1 = 2.f;
  mRenderState.mDrawDepth2 = 1.66667f;
  mRenderState.x98_ = CMapRenderState::kI_In;
  mRenderState.x9c_ = CMapRenderState::kI_Out;
  mRenderState.xa0_ = CMapRenderState::kI_Linear;
  mRenderState.mCameraInterpolation = CMapRenderState::kI_Out;
  mRenderState.mPointInterpolation = CMapRenderState::kI_Out;
  mRenderState.mDepthInterpolation = CMapRenderState::kI_In;
  mRenderState.mAlphaInterpolation = CMapRenderState::kI_Linear;
}

void CMiniMapMP1::TransitionFrom(const CGuiCamera& camera, NGuiMapFormat::EState state, const CMapRenderState& from,
                                 float t, CMapRenderState& out) {
  switch (state) {
  case NGuiMapFormat::kS_WorldMap:
    mRenderState.xb8_[0] = -1;
    break;
  case NGuiMapFormat::kS_Universe:
    for (int i = 0; i < 5; ++i) {
      mRenderState.xb8_[i] = -1;
    }
    break;
  default:
    break;
  }
  mRenderState.Update(from, t, out);
  const rstl::optional_object< rstl::vector< CVector3f > > noWindow;
  NMapUtilsMP1::set_map_render_dims(camera, out,
                                    t >= 0.8f || state == NGuiMapFormat::kS_MiniMap ? mMapWindow : noWindow);
}

void CMiniMapMP1::ProcessInput(const CStateManager& mgr, CAutoMapControllerMP1& controller,
                               const CFinalInput& input) {}

void CMiniMapMP1::UpdateAreaOfInterest(const CAutoMapControllerMP1& controller) {
  const CObjectId& area = controller.GetPlayerAreaAssetId();
  if (area != mAreaOfInterest) {
    mLastPointOfInterest = mPointOfInterest;
    mPointOfInterest = NMapUtilsMP1::get_area_point_of_interest(controller.GetFocusWorld(), area) +
                       controller.GetUniverseOffsetForWorld(controller.GetFocusWorldIndex());
    mPointInterpolator.Start(gpTweakAutoMapper->mHintPanTime);
    mAreaOfInterest = area;
  }
}

void CMiniMapMP1::Update(const CStateManager& mgr, const CAutoMapControllerMP1& controller, const CGuiCamera& camera,
                         float dt, bool wholeScreen, CMapRenderState& out) {
  const CStateManagerGameLogicMP1& logic = *static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic());
  UpdateAreaOfInterest(controller);
  const rstl::optional_object< rstl::vector< CVector3f > > noWindow;
  NMapUtilsMP1::set_map_render_dims(camera, mRenderState, wholeScreen ? noWindow : mMapWindow);
  mRenderState.mCameraOrientation = NMapUtilsMP1::get_map_camera_orientation(mgr);
  const float lastDistance = mRenderState.mCameraDistance;
  const float cameraAngle = out.mCameraAngle;
  float distance;
  {
    const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetCurrentArea();
    const IWorldMP1& world = *logic.GetWorld();
    const CMapWorldInfoMP1& mapInfo = *gpGameState->StateForWorld(world.IGetWorldAssetId()).GetMapWorldInfo();
    if (world.IHasMapWorld()) {
      const CMapWorldMP1& mapWorld = *world.IGetMapWorld();
      const rstl::ncrc_ptr< const CAreaGameLogicMP1 > areaLogic =
          logic.GetAreaGameLogic(controller.GetPlayerAreaAssetId());
      const CMapAreaMP1& mapArea = *mapWorld.GetMapArea(controller.GetPlayerAreaAssetId());
      const CAABox areaBounds = mapArea.GetBoundingBox();
      CAABox bounds = areaBounds;
      if (gpTweakAutoMapper->x8_0_) {
        const CVector3f place = mapArea.GetX60();
        const rstl::vector< CObjectId >& neighbors = area->GetNeighborRooms();
        for (rstl::vector< CObjectId >::const_iterator it = neighbors.begin(); it != neighbors.end(); ++it) {
          const CMapAreaMP1& neighbor = *mapWorld.GetMapArea(*it);
          if (close_enough(place, neighbor.GetX60(), 0.0001f)) {
            const bool mapped = mapInfo.IsWorldOrAreaMapped(*it);
            const bool visited = mapInfo.IsAreaVisitedOrRhsVisible(*it);
            if (neighbor.GetIsVisibleToAutoMapper(mapped, visited)) {
              const CAABox& neighborBounds = neighbor.GetBoundingBox();
              bounds.AccumulateBounds(neighborBounds.GetMinPoint());
              bounds.AccumulateBounds(neighborBounds.GetMaxPoint());
            }
          }
        }
      }
      const CVector3f center = areaBounds.GetCenterPoint();
      const CVector3f toMin = center - bounds.GetMinPoint();
      const CVector3f toMax = bounds.GetMaxPoint() - center;
      const CVector3f farthest(rstl::max_val(toMax.GetX(), toMin.GetX()), rstl::max_val(toMax.GetY(), toMin.GetY()),
                               rstl::max_val(toMax.GetZ(), toMin.GetZ()));
      const float areaRadius = (areaBounds.GetMaxPoint() - areaBounds.GetMinPoint()).Magnitude() * 0.5f;
      const float radius = areaRadius + (farthest.Magnitude() - areaRadius) * 0.5f;
      distance = radius * gpTweakAutoMapper->mMiniMapCamDistScale *
                 tanf(cameraAngle * -0.0027777778f * 6.2831855f * 0.5f + 1.5707964f);
      if (!wholeScreen && !(__builtin_fabsf(lastDistance - distance) < 3.f)) {
        distance = lastDistance + (distance > lastDistance ? 3.f : -3.f);
      }
    } else {
      distance = NMapUtilsMP1::get_min_camera_distance(NGuiMapFormat::kS_MiniMap);
    }
  }
  mRenderState.mCameraDistance = distance;
  if (mPointInterpolator.IsInterpolating()) {
    mRenderState.mAreaPoint =
        CVector3f::Lerp(mLastPointOfInterest, mPointOfInterest, mPointInterpolator.Update(dt));
  } else {
    mLastPointOfInterest = mPointOfInterest;
    mRenderState.mAreaPoint = mPointOfInterest;
  }
  mRenderState.mPlayerAreaIndex = controller.GetPlayerAreaIndex();
  mRenderState.xb8_[0] = -1;
  out = mRenderState;
}

NGuiMapFormat::EState CMiniMapMP1::GetState() const { return mState; }

CMapRenderState& CMiniMapMP1::RenderState() { return mRenderState; }

const CMapRenderState& CMiniMapMP1::GetRenderState() const { return mRenderState; }

float CMiniMapMP1::GetTransitionTime(const IMapMP1& from) const {
  from.GetState();
  return gpTweakAutoMapper->mCloseMapScreenTime;
}

void CMiniMapMP1::SetMapWindow(const rstl::vector< CVector3f >& corners) {
  mMapWindow = rstl::vector< CVector3f >(corners);
}
