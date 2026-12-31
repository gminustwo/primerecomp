#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICameraTargetGOC.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// What all the camera targets do. One that rides on another target, the master, mostly answers with
// what that one says. The names of the fields are guesses.
class CCameraTargetBaseGOC : public ICameraTargetGOC {
public:
  CCameraTargetBaseGOC(SGOComponentInfo& info);
  ~CCameraTargetBaseGOC() override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  void Reset(const CStateManager& mgr) override;
  void Update(const CStateManager& mgr, float dt) override;
  bool ShouldResetPreviousPosition() const override;
  bool WasMovementInputDriven(const CStateManager& mgr) const override;
  CVector3f GetLookAtPosition(const CStateManager& mgr, const CGameCamera& camera) const override;
  CVector3f GetLookAtPositionWithFlags(const CStateManager& mgr,
                                       TLookAtPositionFlags flags) const override;
  rstl::optional_object< CVector3f >
  GetOrbitLookAtPosition(const CStateManager& mgr) const override;
  const CTransform4f& GetTransform(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetBounds(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetLocalSpaceBounds(const CStateManager& mgr) const override;
  const NCameraTarget::CTargetMotion& GetTargetMotion() const override;
  const IPhysicsGOC* GetPhysicsGOC(const CStateManager& mgr) const override;
  const ICameraTargetGOC* GetMasterCameraTargetGOC(const CStateManager& mgr) const override;
  CVector3f GetSurfaceNormal(const CStateManager& mgr) const override;
  void AddReference() override;
  void RemoveReference(CStateManager& mgr) override;
  bool HasReferences() const override;
  bool ShouldBreakoutOfFreelook(const CStateManager& mgr) const override;
  bool IsConsideredOnGround(const CStateManager& mgr, float& height) const override;
  CVector3f GetDesiredCameraHeading(const CStateManager& mgr) const override;
  CVector3f
  GetDesiredLookAheadDirection(const CStateManager& mgr,
                               NCameraTarget::EIncludePlatformMotion platform,
                               NCameraTarget::EIncludeVerticalMovement vertical) const override;
  virtual rstl::optional_object< CAABox >
  GetLocalSpaceBounds_Internal(const CStateManager& mgr) const;
  virtual TUniqueId GetMasterCameraTargetId_Internal(const CStateManager& mgr) const;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateCameraBounds(const CStateManager& mgr);
  void UpdateMaster(const CStateManager& mgr);
  ETargetPriority GetCameraTargetPriority(const CStateManager& mgr, ETargetPriority priority) const;

protected:
  // The game inlines this; the name is a guess.
  inline void SetBoundsPadding(const CVector3f& padding) { mBoundsPadding = padding; }

private:
  NCameraTarget::CTargetMotion mMotion;
  TUniqueId mMountRiderId;
  TUniqueId mMasterId;
  TUniqueId mPhysicsId;
  int mReferences;
  rstl::optional_object< CAABox > mBounds;
  CVector3f mBoundsPadding; // the bounds only move when the target has gone this far
  bool x270_;
  bool mBreakoutOfFreelook;
  bool x272_;
};
CHECK_SIZEOF(CCameraTargetBaseGOC, 0x280);
