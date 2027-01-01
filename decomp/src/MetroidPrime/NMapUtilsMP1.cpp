#include "MetroidPrime/NMapUtilsMP1.hpp"

#include "GuiSys/CGuiCamera.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CGameGraphics.hpp"
#include "MetroidPrime/CMapAreaMP1.hpp"
#include "MetroidPrime/CMapWorldMP1.hpp"
#include "MetroidPrime/CRedundantHintSetMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CRedundantHintManagerMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakAutoMapperMP1.hpp"

namespace NMapUtilsMP1 {

static inline float GetAnalogInput(const CStateManager& mgr, const CFinalInput& input,
                                   NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(command), input,
                                              CCommandFrame::kFM_Filtered);
}

static inline bool GetDigitalHeldInput(const CStateManager& mgr, const CFinalInput& input,
                                       NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(NControlCommands::GetDataEnumValueForCommand(command), input,
                                                   CCommandFrame::kFM_Filtered);
}

CQuaternion get_map_camera_orientation(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = *static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic());
  const float pitch = gpTweakAutoMapper->mMiniCamXAngle;
  float yaw = logic.GetCameraManager()->GetCurrentCamera(mgr).GetYaw();
  yaw -= static_cast< float >(static_cast< int >(yaw * 0.15915494f)) * 6.2831855f;
  if (yaw < 0.f) {
    yaw += 6.2831855f;
  }
  return CQuaternion::Multiply(CQuaternion::YawRotation(CRelAngle::FromRadians(yaw)),
                               CQuaternion::PitchRotation(CRelAngle::FromDegrees(-pitch)));
}

CTransform4f get_camera_transform_minimap(const CStateManager& mgr, float distance) {
  const CStateManagerGameLogicMP1& logic = *static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic());
  const CQuaternion orientation = get_map_camera_orientation(mgr);
  const CVector3f player = logic.GetPlayer()->GetTranslation();
  const CMatrix3f rotation = orientation.BuildTransform();
  return CTransform4f(rotation, player - rotation.GetColumn(2) * distance);
}

float get_base_camera_speed() { return gpTweakAutoMapper->mBaseMapScreenCameraMoveSpeed; }

float get_camera_speed(const NGuiMapFormat::CMapRenderState& state) {
  float speed = gpTweakAutoMapper->mBaseMapScreenCameraMoveSpeed;
  if (gpTweakAutoMapper->x8_2_) {
    speed = speed * state.mCameraDistance / gpTweakAutoMapper->mCamDist;
  }
  return speed;
}

CVector3f get_area_point_of_interest(const IWorldMP1* world, const CObjectId& area) {
  if (world && world->IHasMapWorld()) {
    return world->IGetMapWorld()->GetMapArea(area)->GetBoundingBox().GetCenterPoint();
  }
  return CVector3f::skZeroVector;
}

int get_rotation_icon(const CStateManager& mgr) {
  const CFinalInput& input = mgr.GetFinalInput();
  const float up = GetAnalogInput(mgr, input, NControlCommands::kC_MapCircleUp);
  const float down = GetAnalogInput(mgr, input, NControlCommands::kC_MapCircleDown);
  const float left = GetAnalogInput(mgr, input, NControlCommands::kC_MapCircleLeft);
  const float right = GetAnalogInput(mgr, input, NControlCommands::kC_MapCircleRight);
  return get_stick_icon(up, down, left, right);
}

// Which of the stick's eight directions, clockwise from up, or 0.
int get_stick_icon(float up, float down, float left, float right) {
  int directions = 0;
  if (up > 0.05f) {
    directions |= 1;
  }
  if (down > 0.05f) {
    directions |= 2;
  }
  if (left > 0.05f) {
    directions |= 4;
  }
  if (right > 0.05f) {
    directions |= 8;
  }
  switch (directions) {
  case 1:
    return 1;
  case 2:
    return 5;
  case 4:
    return 3;
  case 5:
    return 2;
  case 6:
    return 4;
  case 8:
    return 7;
  case 9:
    return 8;
  case 10:
    return 6;
  default:
    return 0;
  }
}

EZoomState get_zoom_state(const CStateManager& mgr) {
  const CFinalInput& input = mgr.GetFinalInput();
  const bool in = GetDigitalHeldInput(mgr, input, NControlCommands::kC_MapZoomIn);
  const bool out = GetDigitalHeldInput(mgr, input, NControlCommands::kC_MapZoomOut);
  if (in) {
    return out ? kZS_Both : kZS_In;
  }
  return out ? kZS_Out : kZS_None;
}

int get_pan_icon(const CStateManager& mgr) {
  const CFinalInput& input = mgr.GetFinalInput();
  const float forward = GetAnalogInput(mgr, input, NControlCommands::kC_MapMoveForward);
  const float back = GetAnalogInput(mgr, input, NControlCommands::kC_MapMoveBack);
  const float left = GetAnalogInput(mgr, input, NControlCommands::kC_MapMoveLeft);
  const float right = GetAnalogInput(mgr, input, NControlCommands::kC_MapMoveRight);
  return get_stick_icon(forward, back, left, right);
}

CAutoPilotInstruction::CAutoPilotInstruction(EInstruction instruction, uint param, uint param2)
: mInstruction(instruction), mParam(param), mParam2(param2), mHasBeenInspected(false) {}

EInstruction CAutoPilotInstruction::GetInstruction() const { return mInstruction; }

uint CAutoPilotInstruction::GetParam() const { return mParam; }

uint CAutoPilotInstruction::GetParam2() const { return mParam2; }

void CAutoPilotInstruction::SetParam(uint param, uint param2) {
  mParam = param;
  mParam2 = param2;
}

bool CAutoPilotInstruction::GetHasBeenInspected() const { return mHasBeenInspected; }

void CAutoPilotInstruction::SetHasBeenInspected(bool inspected) { mHasBeenInspected = inspected; }

SDrawableBeacon::SDrawableBeacon(EBeacon type, float alpha, const CObjectId& world, const CObjectId& area)
: mType(type), mAlpha(alpha), mWorldAssetId(world), mAreaAssetId(area) {}

// The text of a hint that is shown in this room, or 0.
uint get_hint_beacon_string_table_id(const CObjectId& area, const rstl::list< SDrawableBeacon >& beacons) {
  const rstl::vector< CRedundantHintManagerMP1::SHintState >& states =
      gpGameState->RedundantHintManager().GetHintStates();
  for (int i = 0; i < states.size(); ++i) {
    if (states[i].mState != CRedundantHintManagerMP1::kHS_Displaying) {
      continue;
    }
    const rstl::vector< CRedundantHintBeaconMP1 >& places =
        gpUniverseInfo->GetRedundantHintSet().GetHints()[i].GetBeacons();
    const int count = places.size();
    for (int j = 0; j < count; ++j) {
      if (places[j].GetAreaAssetId() == area) {
        for (rstl::list< SDrawableBeacon >::iterator it = beacons.begin(); it != beacons.end(); ++it) {
          if (it->mAreaAssetId == area && it->mAlpha > 0.f) {
            return places[j].GetStringId();
          }
        }
      }
    }
  }
  return 0;
}

void init_auto_pilot_instructions(const CObjectId& world, float beaconTime,
                                  rstl::list< CAutoPilotInstruction >& instructions,
                                  rstl::list< SDrawableBeacon >& beacons) {
  if (!gpGameState->GetGameOptions().GetIsRedundantHintSystem()) {
    return;
  }
  instructions.clear();
  beacons.clear();
  CObjectId shownWorld = world;
  CRedundantHintManagerMP1& hints = gpGameState->RedundantHintManager();
  const CRedundantHintManagerMP1::SHintState* const active = hints.GetHighestPriorityActiveHint();
  const bool showWay = active && active->IsOnLastStringIndex();
  if (showWay) {
    instructions.push_back(CAutoPilotInstruction(kI_ShowBeacon, __builtin_bit_cast(uint, 0.75f), 0));
    const int hint = hints.GetHighestPriorityActiveHintIndex();
    const int count = gpUniverseInfo->GetRedundantHintSet().GetHints()[hint].GetBeacons().size();
    for (int i = 0; i < count; ++i) {
      const CObjectId beaconWorld =
          gpUniverseInfo->GetRedundantHintSet().GetHints()[hint].GetBeacons()[i].GetWorldAssetId();
      if (beaconWorld == shownWorld) {
        instructions.push_back(CAutoPilotInstruction(kI_ZoomOut, 0, 0));
      } else {
        instructions.push_back(CAutoPilotInstruction(kI_SwitchToUniverse, 0, 0));
        instructions.push_back(CAutoPilotInstruction(kI_PanToWorld, hint, i));
        instructions.push_back(CAutoPilotInstruction(kI_SwitchToWorld, hint, i));
        shownWorld = beaconWorld;
      }
      instructions.push_back(CAutoPilotInstruction(kI_PanToArea, hint, i));
      instructions.push_back(CAutoPilotInstruction(kI_ZoomIn, 0, 0));
      instructions.push_back(CAutoPilotInstruction(kI_ShowBeacon, __builtin_bit_cast(uint, beaconTime), i + 1));
      beacons.push_back(SDrawableBeacon(
          kB_Next, 0.f, beaconWorld,
          gpUniverseInfo->GetRedundantHintSet().GetHints()[hint].GetBeacons()[i].GetAreaAssetId()));
    }
  }
  const rstl::vector< CRedundantHintManagerMP1::SHintState >& states = hints.GetHintStates();
  for (int i = 0; i < states.size(); ++i) {
    if (showWay && i == hints.GetHighestPriorityActiveHintIndex()) {
      continue;
    }
    if (states[i].mState == CRedundantHintManagerMP1::kHS_Displaying && states[i].mDismissedTime > 0.f) {
      const rstl::vector< CRedundantHintBeaconMP1 >& places =
          gpUniverseInfo->GetRedundantHintSet().GetHints()[i].GetBeacons();
      for (int j = 0; j < places.size(); ++j) {
        beacons.push_back(
            SDrawableBeacon(kB_Other, 1.f, places[j].GetWorldAssetId(), places[j].GetAreaAssetId()));
      }
    }
  }
}

static inline CVector3f GetCorner(const CGuiCamera& camera, const CTransform4f& xf, const CVector3f& corner) {
  return camera.ConvertToScreenSpace(xf * corner);
}

void set_map_render_dims(const CGuiCamera& camera, NGuiMapFormat::CMapRenderState& state,
                         const rstl::optional_object< rstl::vector< CVector3f > >& window) {
  const CTransform4f xf(state.x10_.BuildTransform(), state.x20_);
  const float x = state.x2c_.GetX();
  const float y = state.x2c_.GetY();
  const int width = gpGameGraphics->GetContextWidth();
  const int height = gpGameGraphics->GetContextHeight();
  const bool hasWindow = window.valid() && window->size() == 4;
  const CVector3f bottomLeft = GetCorner(camera, xf, hasWindow ? (*window)[0] : CVector3f(-x, -y, 0.f));
  const CVector3f bottomRight = GetCorner(camera, xf, hasWindow ? (*window)[1] : CVector3f(x, -y, 0.f));
  const CVector3f topLeft = GetCorner(camera, xf, hasWindow ? (*window)[2] : CVector3f(-x, y, 0.f));
  const CVector3f topRight = GetCorner(camera, xf, hasWindow ? (*window)[3] : CVector3f(x, y, 0.f));
  const float halfWidth = static_cast< float >(width) * 0.5f;
  const float halfHeight = static_cast< float >(height) * 0.5f;
  const int left0 = static_cast< int >(halfWidth + (halfWidth * bottomLeft.GetX() + 0.5f));
  const int bottom0 = static_cast< int >(halfHeight + (halfHeight * bottomLeft.GetY() + 0.5f));
  const int right0 = static_cast< int >(halfWidth + (halfWidth * bottomRight.GetX() + 0.5f));
  const int bottom1 = static_cast< int >(halfHeight + (halfHeight * bottomRight.GetY() + 0.5f));
  const int left1 = static_cast< int >(halfWidth + (halfWidth * topLeft.GetX() + 0.5f));
  const int top0 = static_cast< int >(halfHeight + (halfHeight * topLeft.GetY() + 0.5f));
  const int right1 = static_cast< int >(halfWidth + (halfWidth * topRight.GetX() + 0.5f));
  const int top1 = static_cast< int >(halfHeight + (halfHeight * topRight.GetY() + 0.5f));
  state.mViewport = CAABox2i(rstl::min_val(left0, left1), rstl::min_val(bottom0, bottom1),
                             rstl::max_val(right0, right1), rstl::max_val(top0, top1));
  const int border = static_cast< int >(__builtin_floorf(state.x34_ + 0.5f));
  state.x3c_ = CVector4f((static_cast< float >(border + left0) - halfWidth) / halfWidth,
                         (static_cast< float >(right0 - border) - halfWidth) / halfWidth,
                         (static_cast< float >(border + left1) - halfWidth) / halfWidth,
                         (static_cast< float >(right1 - border) - halfWidth) / halfWidth);
  state.x4c_ = CVector4f((static_cast< float >(border + bottom0) - halfHeight) / halfHeight,
                         (static_cast< float >(border + bottom1) - halfHeight) / halfHeight,
                         (static_cast< float >(top0 - border) - halfHeight) / halfHeight,
                         (static_cast< float >(top1 - border) - halfHeight) / halfHeight);
}

float get_min_camera_distance(NGuiMapFormat::EState state) {
  switch (state) {
  case NGuiMapFormat::kS_WorldMap:
    return gpTweakAutoMapper->mMinCamDist;
  case NGuiMapFormat::kS_Universe:
    return gpTweakAutoMapper->mMinUniverseCamDist;
  default:
    return gpTweakAutoMapper->mMiniCamDist;
  }
}

float get_max_camera_distance(NGuiMapFormat::EState state) {
  switch (state) {
  case NGuiMapFormat::kS_WorldMap:
    return gpTweakAutoMapper->mMaxCamDist;
  case NGuiMapFormat::kS_Universe:
    return gpTweakAutoMapper->mMaxUniverseCamDist;
  default:
    return gpTweakAutoMapper->mMiniCamDist;
  }
}

} // namespace NMapUtilsMP1
