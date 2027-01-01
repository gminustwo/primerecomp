#pragma once

#include "Kyoto/Graphics/CWaterSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CVector3f;

class CWaterRenderVolumeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CWaterRenderVolumeGOC);

  CWaterRenderVolumeGOC(SGOComponentInfo& info);
  ~CWaterRenderVolumeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DisableUseAsSortPlane(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableUseAsSortPlane(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableCameraClamp(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableCameraClamp(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateRenderState(const CStateManager& mgr);
  void SetSurfaceOffset(float offset);
  void AddCollider(const CVector3f& pos, float scale);
  bool GetAllowUseAsSortPlane() const;

  using CGameObjectComponent::Properties; // NGameWaterUtilities reads the color

  // The name is a guess.
  inline CWaterSceneNodeProxy* GetSceneNode() const { return mSceneNode.get(); }
  inline void SetSurfaceRotation(const CTransform4f& xf) { mSurfaceRotation = xf; }

  void RebuildRenderNode(const CStateManager& mgr, bool active);
  CAABox GetVolumeBounds() const;
  rstl::optional_object< CAABox > GetSurfaceBounds() const;
  rstl::optional_object< CAABox > GetCurtainBounds() const;
  void SetFlowMapParameters(const SFlowMapUpdateData& flowMapUpdateData);
  void SetTransitionState(const SWaterTransitionState& waterTransitionState);
  SWaterTransitionState GetTransitionState() const;
  CTransform4f GetSurfaceTransform() const;
  void ClearColliders();

private:
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  // The names from here on are guesses.
  rstl::single_ptr< CWaterSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mSceneNode;
  rstl::single_ptr< CWaterSceneNodeProxy, NSceneNodeProxy::graveyard_traits > mCurtainNode; // nothing makes one
  CAABox mVolumeBounds;
  rstl::optional_object< CAABox > mSurfaceBounds;
  rstl::optional_object< CAABox > mCurtainBounds;
  bool mAllowUseAsSortPlane;
  float mSurfaceOffset; // along y
  rstl::optional_object< CTransform4f > mSurfaceRotation;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CWaterRenderVolumeGOC, 0, true > mLinkWaterRenderVolume;
};
CHECK_SIZEOF(CWaterRenderVolumeGOC, 0x140);
