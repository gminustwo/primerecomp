#include "MetroidPrime/Cameras/NCameraBuilder.hpp"

#include "MetroidPrime/Cameras/Behaviors/CAdoptCameraStateBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CAnimatedCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CCameraTargetOrientationBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CChaseCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CColliderPositionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CCollisionCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CCombatPredictiveOrientationBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CDetectTargetInCombatCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFOVInputCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFirstPersonAimCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFirstPersonFreeCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFollowLocatorCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFrameGroundPositionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFrameTargetBoundsPositionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFrameTargetsHorizontalPositionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFrameTargetsVerticalPositionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFramingEnforcementBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFreelookCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFreelookOverrideCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFreelookPitchCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CFreelookYawCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CHorizontalLeadPositionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CLineOfSightCollisionCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CLockOnCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CLookAtRotationBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CLoopedMotionCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CMotionPredictiveOrientationBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CMoveSurfaceToTargetCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/COffsetPositionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/COrbitLookAtBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/COrientationPathBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CPanTiltCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CPathPositionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CPredictivePitchOrientationBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CPredictiveYawOrientationBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CPrimaryTargetTrackingBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CResetDetectionCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CRestrictLookAtCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CRestrictPositionCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CRotationBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSidescrollPositionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSidescrollerTrackingBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSimpleMotionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSpinBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSurfaceInputCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CSurfacePositionBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CTargetWhiskersCameraBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CTransformCameraHintBehavior.hpp"
#include "MetroidPrime/Cameras/Behaviors/CVerticalLeadPositionBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAdoptCameraStateBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimatedCameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraTargetOrientationBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChaseBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColliderPositionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCombatPredictiveOrientationBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDetectTargetInCombatBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFOVInputBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFirstPersonAimBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFirstPersonFreeBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFollowLocatorCameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFrameGroundPositionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFrameTargetBoundsPositionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFrameTargetsPositionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFramingEnforcementBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreelookBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreelookOverrideBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreelookPitchBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreelookYawBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHorizontalLeadPositionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLineOfSightCollisionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLockOnCameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLookAtRotationBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLoopedMotionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMotionPredictiveOrientationBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMoveSurfaceToTargetBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOffsetPositionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOrbitLookAtBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOrientationPathBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPanTiltBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathPositionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPredictivePitchOrientationBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPredictiveYawOrientationBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPrimaryTargetTrackingBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrResetDetectionCameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRestrictLookAtBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRestrictPositionCameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRotationBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSidescrollPositionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSidescrollerTrackingBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSimpleMotionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSpinCameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSurfaceInputBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSurfacePositionBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetWhiskersBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTransformCameraHintBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVerticalLeadPositionBehaviorData.hpp"
#include "rstl/algorithm.hpp"

namespace NCameraBuilder {

const CCameraBehavior* get_behavior(const TBehaviors& behaviors,
                                    NCameraData::ECameraBehaviorType type) {
  for (const rstl::ncrc_ptr< CCameraBehavior >& behavior : behaviors) {
    if (behavior->GetType() == type) {
      return behavior.get();
    }
  }
  return nullptr;
}

#define CAMERA_BEHAVIOR(Name, Class, Data)                                                         \
  void Create##Name##Behavior(const rstl::rc_ptr< SLdrICameraBehaviorData >& data,                 \
                              TBehaviors& out) {                                                   \
    out.push_back(rstl::ncrc_ptr< CCameraBehavior >(                                               \
        NEW Class(static_cast< const SLdr##Data& >(*data))));                                      \
  }

CAMERA_BEHAVIOR(AdoptCameraState, CAdoptCameraStateBehavior, AdoptCameraStateBehaviorData)
CAMERA_BEHAVIOR(AnimatedCamera, CAnimatedCameraBehavior, AnimatedCameraBehaviorData)
CAMERA_BEHAVIOR(CameraTargetOrientation, CCameraTargetOrientationBehavior, CameraTargetOrientationBehaviorData)
CAMERA_BEHAVIOR(ChaseCamera, CChaseCameraBehavior, ChaseBehaviorData)
CAMERA_BEHAVIOR(ColliderPosition, CColliderPositionBehavior, ColliderPositionBehaviorData)
CAMERA_BEHAVIOR(Collision, CCollisionCameraBehavior, CollisionBehaviorData)
CAMERA_BEHAVIOR(DetectTargetInCombat, CDetectTargetInCombatCameraBehavior, DetectTargetInCombatBehaviorData)
CAMERA_BEHAVIOR(FirstPersonAim, CFirstPersonAimCameraBehavior, FirstPersonAimBehaviorData)
CAMERA_BEHAVIOR(FirstPersonFree, CFirstPersonFreeCameraBehavior, FirstPersonFreeBehaviorData)
CAMERA_BEHAVIOR(FOVInput, CFOVInputCameraBehavior, FOVInputBehaviorData)
CAMERA_BEHAVIOR(FrameGroundPosition, CFrameGroundPositionBehavior, FrameGroundPositionBehaviorData)
CAMERA_BEHAVIOR(FrameTargetBoundsPosition, CFrameTargetBoundsPositionBehavior, FrameTargetBoundsPositionBehaviorData)

void CreateFrameTargetsPositionBehavior(const rstl::rc_ptr< SLdrICameraBehaviorData >& data,
                                        TBehaviors& out) {
  const SLdrFrameTargetsPositionBehaviorData& frame =
      static_cast< const SLdrFrameTargetsPositionBehaviorData& >(*data);
  if (frame.mHorizontal && frame.mVertical) {
    out.reserve(out.capacity() + 1);
  }
  if (frame.mHorizontal) {
    out.push_back(rstl::ncrc_ptr< CCameraBehavior >(
        NEW CFrameTargetsHorizontalPositionBehavior(frame.mFrameTargetsData)));
  }
  if (frame.mVertical) {
    out.push_back(rstl::ncrc_ptr< CCameraBehavior >(
        NEW CFrameTargetsVerticalPositionBehavior(frame.mFrameTargetsData)));
  }
}

CAMERA_BEHAVIOR(FramingEnforcement, CFramingEnforcementBehavior, FramingEnforcementBehaviorData)
CAMERA_BEHAVIOR(Freelook, CFreelookCameraBehavior, FreelookBehaviorData)
CAMERA_BEHAVIOR(FreelookOverride, CFreelookOverrideCameraBehavior, FreelookOverrideBehaviorData)
CAMERA_BEHAVIOR(FreelookPitch, CFreelookPitchCameraBehavior, FreelookPitchBehaviorData)
CAMERA_BEHAVIOR(FreelookYaw, CFreelookYawCameraBehavior, FreelookYawBehaviorData)
CAMERA_BEHAVIOR(HorizontalLeadPosition, CHorizontalLeadPositionBehavior, HorizontalLeadPositionBehaviorData)
CAMERA_BEHAVIOR(LineOfSightCollisionCamera, CLineOfSightCollisionCameraBehavior, LineOfSightCollisionBehaviorData)
CAMERA_BEHAVIOR(LockOnCamera, CLockOnCameraBehavior, LockOnCameraBehaviorData)
CAMERA_BEHAVIOR(LookAtRotation, CLookAtRotationBehavior, LookAtRotationBehaviorData)
CAMERA_BEHAVIOR(LoopedMotionCamera, CLoopedMotionCameraBehavior, LoopedMotionBehaviorData)
CAMERA_BEHAVIOR(CombatMotionPredictive, CCombatPredictiveOrientationBehavior, CombatPredictiveOrientationBehaviorData)
CAMERA_BEHAVIOR(MotionPredictiveOrientation, CMotionPredictiveOrientationBehavior, MotionPredictiveOrientationBehaviorData)
CAMERA_BEHAVIOR(MoveSurfaceToTarget, CMoveSurfaceToTargetCameraBehavior, MoveSurfaceToTargetBehaviorData)
CAMERA_BEHAVIOR(OffsetPosition, COffsetPositionBehavior, OffsetPositionBehaviorData)
CAMERA_BEHAVIOR(OrbitLookAt, COrbitLookAtBehavior, OrbitLookAtBehaviorData)
CAMERA_BEHAVIOR(OrientationPath, COrientationPathBehavior, OrientationPathBehaviorData)
CAMERA_BEHAVIOR(PanTiltCamera, CPanTiltCameraBehavior, PanTiltBehaviorData)
CAMERA_BEHAVIOR(PathPosition, CPathPositionBehavior, PathPositionBehaviorData)
CAMERA_BEHAVIOR(PredictivePitchOrientation, CPredictivePitchOrientationBehavior, PredictivePitchOrientationBehaviorData)
CAMERA_BEHAVIOR(PredictiveYawOrientation, CPredictiveYawOrientationBehavior, PredictiveYawOrientationBehaviorData)
CAMERA_BEHAVIOR(PrimaryTargetTracking, CPrimaryTargetTrackingBehavior, PrimaryTargetTrackingBehaviorData)
CAMERA_BEHAVIOR(ResetDetectionCamera, CResetDetectionCameraBehavior, ResetDetectionCameraBehaviorData)
CAMERA_BEHAVIOR(RestrictPosition, CRestrictPositionCameraBehavior, RestrictPositionCameraBehaviorData)
CAMERA_BEHAVIOR(RestrictLookAtCamera, CRestrictLookAtCameraBehavior, RestrictLookAtBehaviorData)
CAMERA_BEHAVIOR(Rotation, CRotationBehavior, RotationBehaviorData)
CAMERA_BEHAVIOR(SidescrollPosition, CSidescrollPositionBehavior, SidescrollPositionBehaviorData)
CAMERA_BEHAVIOR(SidescrollerTracking, CSidescrollerTrackingBehavior, SidescrollerTrackingBehaviorData)
CAMERA_BEHAVIOR(SimpleMotion, CSimpleMotionBehavior, SimpleMotionBehaviorData)
CAMERA_BEHAVIOR(SurfaceInput, CSurfaceInputCameraBehavior, SurfaceInputBehaviorData)
CAMERA_BEHAVIOR(SurfacePosition, CSurfacePositionBehavior, SurfacePositionBehaviorData)
CAMERA_BEHAVIOR(TargetWhiskersCamera, CTargetWhiskersCameraBehavior, TargetWhiskersBehaviorData)
CAMERA_BEHAVIOR(TransformCameraHint, CTransformCameraHintBehavior, TransformCameraHintBehaviorData)
CAMERA_BEHAVIOR(VerticalLeadPosition, CVerticalLeadPositionBehavior, VerticalLeadPositionBehaviorData)
CAMERA_BEHAVIOR(Spin, CSpinBehavior, SpinCameraBehaviorData)
CAMERA_BEHAVIOR(FollowLocatorCamera, CFollowLocatorCameraBehavior, FollowLocatorCameraBehaviorData)

// Sorted by type before the first use.
SCameraBehaviorFactory sBehaviorFactories[] = {
    {ETypedefInterfaceType(0x61b8fb8), CreateAdoptCameraStateBehavior},
    {ETypedefInterfaceType(0xf5bd278d), CreateAnimatedCameraBehavior},
    {ETypedefInterfaceType(0x895340ac), CreateCameraTargetOrientationBehavior},
    {ETypedefInterfaceType(0x8836830b), CreateChaseCameraBehavior},
    {ETypedefInterfaceType(0xf3657a44), CreateColliderPositionBehavior},
    {ETypedefInterfaceType(0x3a66469e), CreateCollisionBehavior},
    {ETypedefInterfaceType(0x5dc84558), CreateDetectTargetInCombatBehavior},
    {ETypedefInterfaceType(0xde3a27b), CreateFirstPersonAimBehavior},
    {ETypedefInterfaceType(0xfc991ffc), CreateFirstPersonFreeBehavior},
    {ETypedefInterfaceType(0x332eaf7b), CreateFOVInputBehavior},
    {ETypedefInterfaceType(0xaf1299bd), CreateFrameGroundPositionBehavior},
    {ETypedefInterfaceType(0x9e7e5c83), CreateFrameTargetBoundsPositionBehavior},
    {ETypedefInterfaceType(0xf380d4a8), CreateFrameTargetsPositionBehavior},
    {ETypedefInterfaceType(0xba667a7d), CreateFramingEnforcementBehavior},
    {ETypedefInterfaceType(0x9ab9ad47), CreateFreelookBehavior},
    {ETypedefInterfaceType(0xcc3837b1), CreateFreelookOverrideBehavior},
    {ETypedefInterfaceType(0xdb36b1cf), CreateFreelookPitchBehavior},
    {ETypedefInterfaceType(0xd733ef08), CreateFreelookYawBehavior},
    {ETypedefInterfaceType(0x52245677), CreateHorizontalLeadPositionBehavior},
    {ETypedefInterfaceType(0x30808930), CreateLineOfSightCollisionCameraBehavior},
    {ETypedefInterfaceType(0xf4d3fb0c), CreateLockOnCameraBehavior},
    {ETypedefInterfaceType(0xe3fe85ea), CreateLookAtRotationBehavior},
    {ETypedefInterfaceType(0xd59638af), CreateLoopedMotionCameraBehavior},
    {ETypedefInterfaceType(0x993b065d), CreateCombatMotionPredictiveBehavior},
    {ETypedefInterfaceType(0x1e855696), CreateMotionPredictiveOrientationBehavior},
    {ETypedefInterfaceType(0x5791540c), CreateMoveSurfaceToTargetBehavior},
    {ETypedefInterfaceType(0xb5f34bd6), CreateOffsetPositionBehavior},
    {ETypedefInterfaceType(0x64f9033f), CreateOrbitLookAtBehavior},
    {ETypedefInterfaceType(0x44a7d1aa), CreateOrientationPathBehavior},
    {ETypedefInterfaceType(0x86385ca6), CreatePanTiltCameraBehavior},
    {ETypedefInterfaceType(0xd9286fe9), CreatePathPositionBehavior},
    {ETypedefInterfaceType(0x2582fb17), CreatePredictivePitchOrientationBehavior},
    {ETypedefInterfaceType(0x2a6d92b6), CreatePredictiveYawOrientationBehavior},
    {ETypedefInterfaceType(0xf598b4b0), CreatePrimaryTargetTrackingBehavior},
    {ETypedefInterfaceType(0x28c6d69a), CreateResetDetectionCameraBehavior},
    {ETypedefInterfaceType(0x244c1936), CreateRestrictPositionBehavior},
    {ETypedefInterfaceType(0xcd640e79), CreateRestrictLookAtCameraBehavior},
    {ETypedefInterfaceType(0x99a5de2a), CreateRotationBehavior},
    {ETypedefInterfaceType(0x775ea30a), CreateSidescrollPositionBehavior},
    {ETypedefInterfaceType(0x9b395543), CreateSidescrollerTrackingBehavior},
    {ETypedefInterfaceType(0xbb84c366), CreateSimpleMotionBehavior},
    {ETypedefInterfaceType(0xf5828b90), CreateSurfaceInputBehavior},
    {ETypedefInterfaceType(0xe0368b3f), CreateSurfacePositionBehavior},
    {ETypedefInterfaceType(0x5ff8a028), CreateTargetWhiskersCameraBehavior},
    {ETypedefInterfaceType(0x74f8410a), CreateTransformCameraHintBehavior},
    {ETypedefInterfaceType(0x26d83772), CreateVerticalLeadPositionBehavior},
    {ETypedefInterfaceType(0x29219f57), CreateSpinBehavior},
    {ETypedefInterfaceType(0x156c1c64), CreateFollowLocatorCameraBehavior},
};
static const int skFactoryCount = sizeof(sBehaviorFactories) / sizeof(sBehaviorFactories[0]);
bool sIsBehaviorFactoriesSorted = false;
SCameraBehaviorFactory* spExtraFactoryArray = nullptr;
int sExtraFactoryArraySize = 0;

void RegisterExtraFactories(SCameraBehaviorFactory* factories, int count) {
  spExtraFactoryArray = factories;
  sExtraFactoryArraySize = count;
}

void UnregisterExtraFactories(SCameraBehaviorFactory* factories) {
  spExtraFactoryArray = nullptr;
  sExtraFactoryArraySize = 0;
}

// The name is a guess.
static inline const SCameraBehaviorFactory*
find_factory(const SCameraBehaviorFactory* first, const SCameraBehaviorFactory* last,
             ETypedefInterfaceType type) {
  const SCameraBehaviorFactory* it =
      rstl::lower_bound(first, last, type, SCameraBehaviorFactory::SLess());
  return it != last && !(type < it->mType) ? it : nullptr;
}

void build_camera_behaviors(const TSLdrVector< rstl::rc_ptr< SLdrICameraBehaviorData > >& data,
                            TBehaviors& out) {
  if (!sIsBehaviorFactoriesSorted) {
    rstl::sort(sBehaviorFactories, sBehaviorFactories + skFactoryCount);
    sIsBehaviorFactoriesSorted = true;
  }
  out.clear();
  out.reserve(data.size());
  for (const rstl::rc_ptr< SLdrICameraBehaviorData >& behavior : data) {
    if (behavior.get() == nullptr) {
      continue;
    }
    const ETypedefInterfaceType type = behavior->GetTypedefInterfaceType();
    const SCameraBehaviorFactory* factory = find_factory(
        sBehaviorFactories, sBehaviorFactories + skFactoryCount, type);
    if (factory == nullptr && spExtraFactoryArray != nullptr) {
      factory = find_factory(spExtraFactoryArray, spExtraFactoryArray + sExtraFactoryArraySize, type);
    }
    if (factory != nullptr) {
      factory->mCreate(behavior, out);
    }
  }
}

} // namespace NCameraBuilder

template void rstl::sort(NCameraBuilder::SCameraBehaviorFactory*,
                          NCameraBuilder::SCameraBehaviorFactory*);
