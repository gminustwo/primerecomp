#pragma once

#include "Kyoto/Math/CGaussianConvergenceCVector3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/CCameraTargetBaseGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "types.h"

// The player: cameras see a smoothed copy of the transform. The names of the fields are guesses.
class CCameraTargetPlayerGOC : public CCameraTargetBaseGOC {
public:
  COMPONENT_CASTS(CCameraTargetPlayerGOC);

  CCameraTargetPlayerGOC(SGOComponentInfo& info);
  ~CCameraTargetPlayerGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void Reset(const CStateManager& mgr) override;
  void Update(const CStateManager& mgr, float dt) override;
  bool WasMovementInputDriven(const CStateManager& mgr) const override;
  CVector3f GetLookAtPosition(const CStateManager& mgr, const CGameCamera& camera) const override;
  CVector3f GetLookAtPositionWithFlags(const CStateManager& mgr,
                                       TLookAtPositionFlags flags) const override;
  rstl::optional_object< CVector3f >
  GetOrbitLookAtPosition(const CStateManager& mgr) const override;
  const CTransform4f& GetTransform(const CStateManager& mgr) const override;
  ETargetPriority GetTargetPriority(const CStateManager& mgr) const override;
  CVector3f GetSurfaceNormal(const CStateManager& mgr) const override;
  bool IsConsideredOnGround(const CStateManager& mgr, float& height) const override;
  CVector3f GetDesiredCameraHeading(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox >
  GetLocalSpaceBounds_Internal(const CStateManager& mgr) const override;
  TUniqueId GetMasterCameraTargetId_Internal(const CStateManager& mgr) const override;

  void OnAction_ResetForTeleport(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool UpdateGroundState(const CStateManager& mgr, float height);

private:
  inline void ResetTransform(); // the game inlines this; the name is a guess

  CTransform4f mTransform;
  CGaussianConvergenceCVector3f mPosition;
  float mGroundHeight;
  rstl::optional_object< CAABox > mLocalBounds;
  bool mOnGround : 1;
};
CHECK_SIZEOF(CCameraTargetPlayerGOC, 0x340);
