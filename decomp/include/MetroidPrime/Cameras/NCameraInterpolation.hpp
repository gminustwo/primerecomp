#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CMotionSpline.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/owned_memory.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGameCamera;
class CStateManager;
struct SLdrCameraInterpolation;
struct SLdrICameraBehaviorData;
struct SLdrInterpolationMethod;

// How one camera turns into the next.
namespace NCameraInterpolation {

// How far along it is after a time. The names are guesses.
enum EControlType : int {
  kCT_None,
  kCT_Linear,
  kCT_Sine,
  kCT_Cosine,
  kCT_EaseInOut,
  kCT_Spline,
  kCT_Unknown6, // like linear
  kCT_TargetSpeed, // linear too, but the target has to move
};

enum EMotionType : int {
  kMT_None,
  kMT_Linear,
  kMT_Spline, // through points between the cameras, or along a path
  kMT_Rotation, // around a point
  kMT_RampUp,
  kMT_Velocity, // goes on as fast as the camera did
  kMT_Teleport,
  kMT_Path, // on a path of the hint's
  kMT_Convergence,
};

enum EOrientationType : int {
  kOT_None,
  kOT_Angle,        // from the angle at the start
  kOT_CurrentAngle, // from the angle as it is
  kOT_WatchedObject,
  kOT_DesiredLookAt,
  kOT_EulerAngles,
  kOT_Path,
  kOT_ConvergeAngle,
  kOT_ConvergeLookAt,
};

enum EFOVType : int {
  kFT_None,
  kFT_Interpolate,        // from the view at the start
  kFT_InterpolateCurrent, // from the view as it is
};

// The names are guesses, after what tests them.
enum EInterpolationFlags {
  kIF_None = 0,
  kIF_TeleportFilter = 0x1, // when it ends before its time
  kIF_EndOnCollision = 0x2,
  kIF_EndOnDistance = 0x4,
  kIF_EndOnAngle = 0x8,
  kIF_EndOnFlatAngle = 0x10, // seen from above
  kIF_Always = 0x20, // even if both cameras see the same
  kIF_Reset = 0x40,   // the new camera, instead of going on from the old one
  kIF_NoReset = 0x80,
};

typedef rstl::vector< rstl::rc_ptr< SLdrICameraBehaviorData >,
                      rstl::shared_owned_memory_allocator< rstl::rmemory_allocator > >
    TBehaviorDataList;

struct SInterpolationMethodData {
  SInterpolationMethodData(EControlType type, const CMayaSpline& spline, float duration, float easeIn,
                           float easeOut);

  static SInterpolationMethodData FromScriptData(const SLdrInterpolationMethod& data);

  void IncrementTimer(const CStateManager& mgr, float dt, const CGameCamera& camera);
  float CalculateInterpolationFactor() const;

  EControlType mType;
  CMayaSpline mSpline;
  float mDuration;
  float mEaseIn;
  float mEaseOut;
  float mTimer;
};
CHECK_SIZEOF(SInterpolationMethodData, 0x50);

struct SMotionInterpolationData {
  SMotionInterpolationData(EMotionType type, CMotionSpline::ESplineType splineType,
                           const SInterpolationMethodData& method,
                           const rstl::ncrc_ptr< CConvergence >& convergence);

  bool ReachedDuration() const;

  EMotionType mType;
  CMotionSpline::ESplineType mSplineType;
  SInterpolationMethodData mMethod;
  rstl::ncrc_ptr< CConvergence > mConvergence;
};
CHECK_SIZEOF(SMotionInterpolationData, 0x68);

struct SOrientationInterpolationData {
  SOrientationInterpolationData(EOrientationType type, const SInterpolationMethodData& method,
                                const rstl::ncrc_ptr< CConvergence >& convergence);

  bool ReachedDuration() const;

  EOrientationType mType;
  SInterpolationMethodData mMethod;
  rstl::ncrc_ptr< CConvergence > mConvergence;
};
CHECK_SIZEOF(SOrientationInterpolationData, 0x68);

struct SFOVInterpolationData {
  inline SFOVInterpolationData(EFOVType type, const SInterpolationMethodData& method)
  : mType(type), mMethod(method) {}

  // The game inlines it.
  inline bool ReachedDuration() const {
    return mType == kFT_None || mMethod.mType == kCT_None || mMethod.mTimer >= mMethod.mDuration;
  }

  EFOVType mType;
  SInterpolationMethodData mMethod;
};
CHECK_SIZEOF(SFOVInterpolationData, 0x58);

struct SInterpolationData {
  SInterpolationData(const SMotionInterpolationData& motion,
                     const SOrientationInterpolationData& orientation,
                     const SFOVInterpolationData& fov, uint flags, float endDistance,
                     float endAngle,
                     const TBehaviorDataList& behaviors);

  static SInterpolationData CreateStandardInterpolation();
  static SInterpolationData CreateNoInterpolation();
  static SInterpolationData CreateResetSelfInterpolation();
  static SInterpolationData FromScriptData(const SLdrCameraInterpolation& data);

  SInterpolationData& operator=(const SInterpolationData& other);

  bool IsValid() const;

  uint mFlags;
  float mEndDistance; // the interpolation ends when the cameras are further apart
  float mEndAngle;    // in degrees
  SMotionInterpolationData mMotion;
  SOrientationInterpolationData mOrientation;
  SFOVInterpolationData mFov;
  TBehaviorDataList mBehaviors;
};
CHECK_SIZEOF(SInterpolationData, 0x160);

// The first of the hint's own interpolations that leads to the other hint, or none.
TUniqueId check_for_custom_interpolation(const CStateManager& mgr, TUniqueId fromHint,
                                         TUniqueId toHint);
bool is_interpolation_needed(const CGameCamera& from, const CGameCamera& to, uint flags);

} // namespace NCameraInterpolation
