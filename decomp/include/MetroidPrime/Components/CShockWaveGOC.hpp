#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/IPrimitiveShape.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCappedCylinderShapeData.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CApplyDamageGOC;
class CCollisionTriangle;
class CParticleDescription;
class CTerrainSurfaceIterator;
class CTouchGOC;
class ITouchableGOC;

// A ring that grows from where it was made and hurts whom it reaches, once each. It is a flat one with one effect, or
// it has 64 directions, each with its effect, that follow the ground.
class CShockWaveGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CShockWaveGOC);

  CShockWaveGOC(SGOComponentInfo& info);
  ~CShockWaveGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

private:
  // The names of the fields are guesses.
  struct SSample {
    inline explicit SSample(const CVector3f& direction)
    : mDirection(direction), mPosition(0.f, 0.f, 0.f), mHeight(0.f) {}

    CVector3f mDirection;
    CVector3f mPosition;
    float mHeight; // above the middle, or the lowest number when it has ended
  };
  CHECK_SIZEOF(SSample, 0x1c);

  static inline float DistanceAbove(const CPlane& plane, const CVector3f& point);
  static inline bool IsLower(const SSample& a, const SSample& b) { return a.mHeight < b.mHeight; }

  bool CacheRequiredComponents();
  CCappedCylinderShape CalculateCappedCylinderShape() const;
  void BuildSamples(CStateManager& mgr);
  void BuildPrimitiveShapeList(CStateManager& mgr);
  void OnTouch(CStateManager& mgr, ITouchableGOC& self, ITouchableGOC& other);
  bool UpdateSamples(CStateManager& mgr, float dt);
  rstl::optional_object< CPlane > FindBestSurfacePlane(const CStateManager& mgr, CTerrainSurfaceIterator& surfaces,
                                                       const CVector3f& point, const CVector3f& direction,
                                                       float maxDistance, float stepUp, float slopeCos) const;
  bool IsPointOnSurface(const CVector3f& point, const CCollisionTriangle& surface, const CVector3f& normal) const;
  CVector3f ProjectPointToSurface(const CVector3f& point, const CCollisionTriangle& surface,
                                  const CVector3f& normal) const;
  bool HasDamagedTarget(TUniqueId id) const;
  bool ShouldDeleteEntity(CStateManager& mgr) const;
  CApplyDamageGOC* GetApplyDamageGOC(const CStateManager& mgr) const;
  CTouchGOC* GetTouchGOC(const CStateManager& mgr) const;

  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< ISlot > mTouchSlot;
  TUniqueId mApplyDamageId;
  TUniqueId mTouchId;
  rstl::optional_object< TLockedToken< CParticleDescription > > mEffectDescription;
  rstl::vector< rstl::single_ptr< CParticleGen > > mEffects;
  TUniqueId mIgnoredId; // whoever made it
  rstl::growable_reserved_vector< TUniqueId, 32 > mDamaged;
  rstl::ncrc_ptr< CCappedCylinderShapeData > mShapeData;
  rstl::vector< SSample > mSamples;
  float mRadius;
  float mInnerRadius;
  float mPreviousRadius;
  float mHeight;
  float mBottom;
  float mAngleCos; // of half the angle it covers
  float mSlopeCos; // of the steepest ground it follows
  float mSampleAngle; // from one direction to the next, in degrees
  float mSpeed;
  bool x1b4_;
  bool mFollowsGround; // still, at least one of the directions
};
CHECK_SIZEOF(CShockWaveGOC, 0x1c0);
