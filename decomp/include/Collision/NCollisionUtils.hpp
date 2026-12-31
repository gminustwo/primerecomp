#pragma once

#include "Kyoto/Math/CAbsAngle.hpp"

class CAABoxCollisionTree;
class CCollisionMaterial;
class CLine;
class CMotionSpline;
class COBBoxCollisionTree;
class CUnitVector3f;
class CVector3f;

// Only what the typedefs use. What the numbers mean isn't known yet.
namespace NCollisionUtils {
enum EGenerateUnderSpline { kGUS_No, kGUS_Yes };

bool is_floor(const CCollisionMaterial& material, const CUnitVector3f& normal);
bool is_floor_normal(const CUnitVector3f& normal);
bool is_wall(const CCollisionMaterial& material, const CUnitVector3f& normal);
bool is_wall_normal(const CUnitVector3f& normal);
bool is_ceiling(const CCollisionMaterial& material, const CUnitVector3f& normal);
bool is_ceiling_normal(const CUnitVector3f& normal);

float squared_distance_between_line_segments(const CVector3f& startA, const CVector3f& endA, const CVector3f& startB,
                                             const CVector3f& endB);
// Also gives the points that are closest.
float squared_distance_between_line_segments(const CVector3f& startA, const CVector3f& endA, const CVector3f& startB,
                                             const CVector3f& endB, CVector3f& closestA, CVector3f& closestB);
// How far along the direction the line meets the other one.
bool SweptLine_Line(const CLine& line, const CUnitVector3f& direction, const CLine& other, float& distance);
CVector3f ClosestPointToLineSegment(const CVector3f& point, const CVector3f& start, const CVector3f& end);

// Ground along a spline, made of flat pieces no longer than the step.
CAABoxCollisionTree* BuildCollisionMeshTreeForSpline(const CMotionSpline& spline, float stepLength, float width,
                                                     float depth, const CCollisionMaterial& top,
                                                     const CCollisionMaterial& sides,
                                                     const CCollisionMaterial& bottom);
CAABoxCollisionTree* BuildCollisionMeshTreeForSplineCylinder(const CMotionSpline& spline, const CVector3f& firstUp,
                                                             float stepLength, float radius, float sideLength,
                                                             const CCollisionMaterial& material,
                                                             EGenerateUnderSpline generateUnder);
// Both sides if it has a thickness, else only the inner one. It goes all around if the range is 0.
CAABoxCollisionTree* BuildCollisionMeshTreeForSplinePipe(const CMotionSpline& spline, const CVector3f& firstUp,
                                                         float stepLength, float radius, float sideLength,
                                                         float thickness, const CCollisionMaterial& material,
                                                         CAbsAngle from, CAbsAngle range);
CAABoxCollisionTree* BuildCollisionMeshTreeForSplineRectangularPipe(const CMotionSpline& spline,
                                                                    const CVector3f& firstUp, float stepLength,
                                                                    float width, float height, float thickness,
                                                                    const CCollisionMaterial& material);
COBBoxCollisionTree* BuildDynamicCollisionForPlane(const CVector3f& center, const CUnitVector3f& normal, float width,
                                                   float height, const CCollisionMaterial& material);
} // namespace NCollisionUtils
