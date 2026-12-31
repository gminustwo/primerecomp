#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/CCameraTargetBaseGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A creature: cameras see its position go toward where it is. The names of the fields are guesses.
class CCameraTargetCreatureGOC : public CCameraTargetBaseGOC {
public:
  COMPONENT_CASTS(CCameraTargetCreatureGOC);

  CCameraTargetCreatureGOC(SGOComponentInfo& info);
  ~CCameraTargetCreatureGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void Reset(const CStateManager& mgr) override;
  void Update(const CStateManager& mgr, float dt) override;
  bool WasMovementInputDriven(const CStateManager& mgr) const override;
  CVector3f GetLookAtPositionWithFlags(const CStateManager& mgr,
                                       TLookAtPositionFlags flags) const override;
  rstl::optional_object< CVector3f >
  GetOrbitLookAtPosition(const CStateManager& mgr) const override;
  const CTransform4f& GetTransform(const CStateManager& mgr) const override;
  ETargetPriority GetTargetPriority(const CStateManager& mgr) const override;
  CVector3f GetSurfaceNormal(const CStateManager& mgr) const override;
  bool IsConsideredOnGround(const CStateManager& mgr, float& height) const override;
  CVector3f GetDesiredCameraHeading(const CStateManager& mgr) const override;
  CVector3f
  GetDesiredLookAheadDirection(const CStateManager& mgr,
                               NCameraTarget::EIncludePlatformMotion platform,
                               NCameraTarget::EIncludeVerticalMovement vertical) const override;
  rstl::optional_object< CAABox >
  GetLocalSpaceBounds_Internal(const CStateManager& mgr) const override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetForTeleport(CStateManager& mgr, const CScriptMsg& msg);

  // Its movement counts as input driven only while all of these say so.
  void ConnectWasInputMovementDriven(const TFunctorR< const bool, const CStateManager& >& functor);

private:
  inline void ResetTransform(); // the game inlines these; the names are guesses
  inline void SetLocalBounds();

  CTransform4f mTransform;
  rstl::single_ptr< CConvergence > mConvergence; // of the distance to where the creature is
  rstl::optional_object< CAABox > mLocalBounds;
  rstl::vector< TFunctorR< const bool, const CStateManager& > > mWasInputMovementDriven;
  bool x2e0_;
  bool x2e1_;
  bool x2e2_;
};
CHECK_SIZEOF(CCameraTargetCreatureGOC, 0x300);
