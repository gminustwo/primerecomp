#pragma once

#include "Kyoto/Graphics/SVolumetricFogData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CSceneProxy;

// What a transition changes; what isn't there stays as it is. The names of the fields are guesses.
struct SVolumetricFogRegionTransitionState {
  rstl::optional_object< float > mDensity;
  rstl::optional_object< float > x8_;
  rstl::optional_object< CColor4f > mColor;
  rstl::optional_object< float > x24_;
};
CHECK_SIZEOF(SVolumetricFogRegionTransitionState, 0x2c);

class CVolumetricFogRegionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CVolumetricFogRegionGOC);

  CVolumetricFogRegionGOC(SGOComponentInfo& info);
  ~CVolumetricFogRegionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void FollowedEntityTransformChanged(const CEntityGOC& entity);
  void Think(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);

  void SetupFollowedEntityHandle(CStateManager& mgr);
  void RebuildPositionalData(const CStateManager& mgr);
  void AddRegion(CStateManager& mgr);
  void RemoveRegion(CStateManager& mgr);
  void SetTransitionState(const SVolumetricFogRegionTransitionState& state);
  float GetRegionSign() const;
  SVolumetricFogRegionTransitionState GetTransitionState() const;
  void RebuildRegion(CStateManager& mgr);
  bool ShouldRegionBeActive(const rstl::ncrc_ptr< CSceneProxy >& scene);
  void InsideFluidStateChanged(CStateManager& mgr, bool inside);
  bool GetMeetsFluidVisibility() const;

private:
  static const uint skNoRegion = 0xffffffff;

  // The names of the fields are guesses.
  TFrameSignal::slot mThinkSlot;
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::single_ptr< ISlot > mInsideFluidStateChanged;
  SVolumetricFogRegionState mState;
  uint mRegion; // the manager's handle
  float mDistance;
  float mVisibility;
  bool mInsideFluid; // the camera
  bool mStateChanged;
  TUniqueId mPlacementObjectId; // where the region is; or here
  CVector3f mFollowedOffset; // what the followed object has moved
  TTransformSignal::slot mFollowedEntityTransformChangedSlot;
  bool mFollowedEntityMoved;
};
CHECK_SIZEOF(CVolumetricFogRegionGOC, 0x200);
