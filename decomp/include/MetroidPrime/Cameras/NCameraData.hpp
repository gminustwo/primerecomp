#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CDamageInfo;
class CGameCamera;
class CGameObjectComponent;
class CStateManager;
class CDamageResult;

namespace NScriptMsg {
struct EScriptLink;
} // namespace NScriptMsg

namespace NCameraData {

// The names are guesses, after the classes.
enum ECameraBehaviorType : int {
  kCBT_Cinematic = 0,
  kCBT_Interpolation = 1,
  kCBT_FramingEnforcement = 2,
  kCBT_AdoptCameraState = 3,
  kCBT_Animated = 4,
  kCBT_TransformCameraHint = 5,
  kCBT_Collision = 6,
  kCBT_DetectTargetInCombat = 7,
  kCBT_MoveSurfaceToTarget = 8,
  kCBT_ResetDetection = 9,
  kCBT_TargetWhiskers = 10,
  kCBT_FOVInput = 12,
  kCBT_FreelookOverride = 13,
  kCBT_FreelookPitch = 14,
  kCBT_FreelookYaw = 15,
  kCBT_SimpleMotion = 16,
  kCBT_CameraTargetOrientation = 19,
  kCBT_MotionPredictiveOrientation = 20,
  kCBT_CombatPredictiveOrientation = 21,
  kCBT_PanTilt = 23,
  kCBT_PredictiveOrientation = 24, // pitch or yaw
  kCBT_RestrictLookAt = 26,
  kCBT_Chase = 28,
  kCBT_ColliderPosition = 29,
  kCBT_LineOfSightCollision = 30,
  kCBT_FrameGroundPosition = 31,
  kCBT_FrameTargetBoundsPosition = 32,
  kCBT_FrameTargetsHorizontalPosition = 33,
  kCBT_FrameTargetsVerticalPosition = 34,
  kCBT_HorizontalLeadPosition = 35,
  kCBT_LoopedMotion = 36,
  kCBT_OffsetPosition = 37,
  kCBT_OrbitLookAt = 38,
  kCBT_Path = 39, // position or orientation
  kCBT_RestrictPosition = 40,
  kCBT_SidescrollPosition = 41,
  kCBT_SurfacePosition = 42,
  kCBT_VerticalLeadPosition = 43,
  kCBT_Rotation = 47, // spin too
  kCBT_LookAtRotation = 48,
  kCBT_PrimaryTargetTracking = 49,
  kCBT_SidescrollerTracking = 50,
  kCBT_Freelook = 51,
  kCBT_FirstPersonAim = 52,
  kCBT_FirstPersonFree = 53,
  kCBT_LockOn = 54,
  kCBT_SurfaceInput = 55,
  kCBT_FollowLocator = 56,
  kCBT_MP1 = 57,
};

enum ECameraPathType : int {
  kCPT_Position, // a guess, as is what the others are for
  kCPT_Floor = 1, // the frame ends above
  kCPT_Ceiling = 2,
  kCPT_Sides = 3, // the frame ends where it does
  kCPT_LeftWall = 4,
  kCPT_RightWall = 5,
  kCPT_FrameBottom = 6,
  kCPT_FrameTop = 7,
  kCPT_Orientation = 8,
  kCPT_Compare = 9, // where the target is on it counts; the first one stands in for it
  kCPT_Count,
};

enum EFreelookState : int {
  kFS_Inactive, // the names are guesses
  kFS_Active,
  kFS_Recentering,
};

enum ECameraLinkedObject : int {
  kCLO_First,
};

// What a hint tells its listeners and the objects connected to it. The names are guesses, after
// when the camera manager sends them.
enum ENotifyCameraState : int {
  kNCS_Created = 0,
  kNCS_Inactive = 1,
  kNCS_Active = 2,
  kNCS_InterpolationFinished = 3, // or there was none
  kNCS_InterpolationEnded = 4,
  kNCS_CinematicFinished = 5,
  kNCS_CinematicSkipped = 6,
};

// The hints of a camera system. The names are guesses.
enum ECameraSystemCamera : int {
  kCSC_Default,
  kCSC_Alternate1,
  kCSC_Alternate2,
  kCSC_Alternate3,
};

enum EScreenShakeDirection : int {
  kSSD_AwayFromPosition, // the names are guesses
  kSSD_TowardPosition,
};

typedef rstl::reserved_vector< TUniqueId, 10 > TCameraPaths; // one for each path type
typedef rstl::reserved_vector< TUniqueId, 1 > TLinkedObjects;

TCameraPaths get_initialized_camera_paths(CStateManager& mgr, const CGameObjectComponent& component,
                                          const NScriptMsg::EScriptLink* links);
void get_initialized_linked_objects(CStateManager& mgr, const CGameObjectComponent& component,
                                    const NScriptMsg::EScriptLink* links, TLinkedObjects& objects);
CAbsAngle convert_horizontalFOV_to_verticalFOV(const CAbsAngle& fov, float aspect);
CAbsAngle convert_verticalFOV_to_horizontalFOV(const CAbsAngle& fov, float aspect);
float get_verticalscreensize_at_distance(const CAbsAngle& verticalFov, float distance);
float get_horizontalscreensize_at_distance(const CStateManager& mgr, const CAbsAngle& verticalFov,
                                           float distance);
void determine_combat_screen_shake(CStateManager& mgr, const CDamageInfo& info,
                                   const CDamageResult& result);
CGameCamera* construct_default_camera(CStateManager& mgr);

} // namespace NCameraData
