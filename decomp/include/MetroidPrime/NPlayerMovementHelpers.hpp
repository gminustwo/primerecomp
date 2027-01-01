#pragma once

#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CAnimationController;
class CAnimationMovementHandler;
class CEntityGOC;
class CPhysicsObject;
class CPlane;
class CSphere;
class CStateManager;
class CTransform4f;
class CUnitVector3f;
class ICollisionFilter;
struct SLdrPlayerDiscreteStickMovementData;

// How the engine's players move. The parameters' names are guesses, like the values' of the enums.
namespace NPlayerMovementHelpers {
enum EAngleDirection {
  kAD_Forward,
  kAD_Backward,
  kAD_Left,
  kAD_Right,
  kAD_ForwardLeft,
  kAD_ForwardRight,
  kAD_BackwardLeft,
  kAD_BackwardRight
};
enum EControllerDirection { kCD_Forward, kCD_Backward, kCD_Left, kCD_Right, kCD_None };

ICollisionFilter* create_ledge_material_filter();

float AcceleratedMoveOnAxis(float from, float to, float acceleration, float speed, float maxSpeed, float dt);
float GetCosAngleThresholdToStickWall();
float GetCosAngleThresholdToFaceWall();
float GetCosAngleThresholdToStickLedge();
float GetCosAngleThresholdToFaceLedge();
float GetCullSmallVelocityThreshold();
float GetWallStickDistance();
float GetLedgeStickDistance();
float LinearGrid(float from, float to, float speed, float dt);
CVector3f RedirectVector(const CVector3f& v, const CVector3f& direction);
float SpeedCalculation(float dt, float speed, float target, float acceleration, float deceleration);
CVector3f VelocityCalculation(float dt, const CVector3f& velocity, const CVector3f& direction, float stick,
                              float acceleration, float minSpeed, float maxSpeed, float deceleration);
float SplineVelocityCalculation(float dt, float velocity, float direction, float stick, float acceleration,
                                float maxSpeed, float deceleration);
CVector3f VelocityCalculationHover(float dt, const CVector3f& velocity, const CVector3f& stick, float acceleration,
                                   float stopEpsilon, float maxSpeed, float deceleration);
CVector3f VelocityCalculationHoverFromForces(float dt, const CVector3f& velocity, const CVector3f& force,
                                             float minSpeed, float maxSpeed);

CQuaternion GetRotationToTransformQuat(const CPhysicsObject& object, const CTransform4f& xf);
CAxisAngle GetRotationToTransform(const CPhysicsObject& object, const CTransform4f& xf);
CQuaternion GetRotationIntoFaceDirectionQuat(const CPhysicsObject& object, const CVector3f& up,
                                             const CVector3f& direction);
CAxisAngle GetRotationIntoFaceDirection(const CPhysicsObject& object, const CVector3f& up,
                                        const CVector3f& direction);

CVector3f GetFlatCameraForwardVector(const CStateManager& mgr);
CVector2f GetCameraControlVector(const CStateManager& mgr);

CVector3f HandleMovementPlaneClipping(const CVector3f& from, const CVector3f& to, const CPlane& plane);
CVector3f GetWorldSpaceAnimationVelocityForFrame(const CStateManager& mgr, const CEntityGOC& entity, float dt);
CVector3f GetTransformedAnimationVelocityForFrame(const CAnimationMovementHandler& handler, const CTransform4f& xf,
                                                  float dt);
CVector3f CalculateDampenedStopPosition(CVector3f position, CVector3f velocity, float damping, float time);

float QueryLedgeHeight(const CStateManager& mgr, const CVector3f& position, const CVector3f& direction,
                       const ICollisionFilter& filter);
bool PlayerSphereCastFindFloor(const CStateManager& mgr, const CSphere& sphere, const CUnitVector3f& direction,
                               const ICollisionFilter& filter, float& distance);
bool PlayerSphereCastFindWall(const CStateManager& mgr, const CSphere& sphere, const CUnitVector3f& direction,
                              const ICollisionFilter& filter, float& distance, CVector3f& normal,
                              CVector3f& point);
bool PlayerSphereCast(const CStateManager& mgr, const CSphere& sphere, const CUnitVector3f& direction,
                      float& distance);

EAngleDirection GetSignedAngleDiff8WayDirection(const CVector3f& from, const CVector3f& to);
float GetSignedAngleDiff(const CVector3f& from, const CVector3f& to);
EAngleDirection GetSignedAngleDiffDirection(const CVector3f& from, const CVector3f& to);
int SignedAngleDiffDirectionToPasDef(EAngleDirection direction);
CVector3f AdjustDirectionForBlindCombat(EAngleDirection direction, const CVector3f& v);
float GetSignOfAngleDiff(const CVector3f& from, const CVector3f& to);
EControllerDirection GetControllerDirectionFromFacingDiff(const CRelAngle& diff);

CVector3f FlatSlerpFaceDirection(const CVector3f& fallback, float degreesPerSecond, const CVector3f& from,
                                 const CVector3f& to, float dt);
CVector3f SlerpFaceDirection(const CVector3f& fallback, float degreesPerSecond, const CVector3f& from,
                             const CVector3f& to, float dt);
float DiscretizeControllerMagnitude(const CAnimationController& controller,
                                    const SLdrPlayerDiscreteStickMovementData& data, float magnitude);
void GetTargetYawAndPitch(const CStateManager& mgr, CRelAngle defaultPitch, CRelAngle& pitch, CRelAngle& yaw);
float ComputeFramesPerBeatForBPM(float bpm);
float AdjustFramesPerBeatForBPM(float frames, float min, float max);
} // namespace NPlayerMovementHelpers
