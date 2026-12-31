#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CRelAngle;
class CStateManager;
class ICollisionFilter;
class IPhysicsGOC;

// Finds the ground near something that moves and turns it to stand on it.
class CTerrainAlignment {
public:
  enum EAlignmentMode {
    kAM_Unknown0, // off
    kAM_Unknown1, // along the ground
    kAM_Unknown2, // upright
    kAM_Unknown3  // to a direction from outside
  };

  // The name is a guess.
  struct STriangle {
    CVector3f mPoints[3];
  };

  CTerrainAlignment(const rstl::rc_ptr< ICollisionFilter >& filter);
  CTerrainAlignment(const CTerrainAlignment& other);

  void SetAlignmentMode(EAlignmentMode mode);
  void Update(CStateManager& mgr, IPhysicsGOC& physics, const CVector3f& velocity, float dt,
              const rstl::optional_object< CVector3f >& up);
  void UpdateWithVelocityPrediction(CStateManager& mgr, IPhysicsGOC& physics, const CVector3f& position, float dt,
                                    const rstl::optional_object< CVector3f >& up);
  rstl::optional_object< CPlane > SearchForTerrainAtPosition(CStateManager& mgr, const IPhysicsGOC& physics,
                                                             const CVector3f& position,
                                                             const rstl::optional_object< CVector3f >& a,
                                                             const rstl::optional_object< CVector3f >& b);
  CVector3f CalculateClosestPointOnClosestSurface(const CVector3f& point) const;
  static void SnapActorToPlane(CStateManager& mgr, IPhysicsGOC& physics, const CUnitVector3f& normal);
  void AlignToSurface(IPhysicsGOC& physics, CStateManager& mgr, const CVector3f& position, const CVector3f& front,
                      float dt, const rstl::optional_object< CVector3f >& up);
  void AlignToPlane(CStateManager& mgr, IPhysicsGOC& physics, const CUnitVector3f& normal, float dt) const;
  void UpdateAlignmentMode(CStateManager& mgr, IPhysicsGOC& physics, EAlignmentMode mode,
                           const rstl::optional_object< CVector3f >& up);
  // From the surfaces around the position whose front the other point is on.
  rstl::optional_object< CPlane > CalculatePlane(const CStateManager& mgr, const IPhysicsGOC& physics,
                                                 const CVector3f& position, float radius, const CVector3f& front,
                                                 const rstl::optional_object< CVector3f >& point);
  // Whether it turned.
  static bool RotateActorToPlane(CStateManager& mgr, IPhysicsGOC& physics, const CUnitVector3f& normal,
                                 const CRelAngle& speed, float dt);
  CVector3f ProjectVectorOntoTerrain(const CVector3f& v) const;
  void DropToTerrain(CVector3f& point);
  static void DropToTerrain(const CPlane& plane, CVector3f& point);
  CQuaternion GetDeltaRotationToPlane(const CTransform4f& xf, float dt) const;
  CQuaternion GetSnapRotationToPlane(const CTransform4f& xf) const;

  // The game inlines these; the names are guesses.
  inline const rstl::optional_object< CPlane >& GetPlane() const { return x28_.valid() ? x28_ : x0_; }
  inline const rstl::optional_object< CPlane >& GetPlane14() const { return x14_; }
  inline const CVector3f& GetUp() const { return xc0_; }
  inline TUniqueId GetTerrainComponentId() const { return x100_; }
  inline float GetE4() const { return xe4_; }
  inline void SetE4(float value) { xe4_ = value; }
  inline void SetE8(float value) { xe8_ = value; }
  inline void SetEC(float value) { xec_ = value; }
  inline void SetF4(int value) { xf4_ = value; }
  inline void SetF8(float value) { xf8_ = value; }
  inline const CCollisionMaterial& GetMaterial() const { return mMaterial; }
  inline float GetFC() const { return xfc_; }
  inline void Set10F(bool value) { x10f_ = value; }
  inline void Set110(bool value) { x110_ = value; }
  inline void Set111(bool value) { x111_ = value; }
  inline EAlignmentMode GetAlignmentMode() const { return mMode; }
  inline void SetD8(const CVector3f& value) { xd8_ = value; }

private:
  // The name is a guess.
  inline void ForgetSurfaces();

  rstl::optional_object< CPlane > x0_;  // the ground
  rstl::optional_object< CPlane > x14_; // the last one there was
  rstl::optional_object< CPlane > x28_; // the ground, changing slowly
  rstl::rc_ptr< ICollisionFilter > mFilter;
  CCollisionMaterial mMaterial;
  CVector3f x64_; // where it looked
  CVector3f x70_; // the point on the slow plane
  CVector3f x7c_; // the nearest surface's normal
  rstl::optional_object< STriangle > x88_;
  rstl::optional_object< CVector3f > xb0_; // the nearest point
  CVector3f xc0_;                          // the steepest surface's normal
  CVector3f xcc_;                          // the size of the box to look in
  CVector3f xd8_;
  float xe4_; // an angle
  float xe8_;
  float xec_;
  EAlignmentMode mMode;
  int xf4_;
  float xf8_;
  float xfc_;
  TUniqueId x100_;
  int x104_; // how many times it is enough to stay on level ground
  int x108_; // how many of them are left
  bool x10c_;
  bool x10d_; // the nearest surface alone
  bool x10e_; // xcc_ instead of xe8_
  bool x10f_; // don't turn
  bool x110_;
  bool x111_; // slowly
};
CHECK_SIZEOF(CTerrainAlignment, 0x118);
