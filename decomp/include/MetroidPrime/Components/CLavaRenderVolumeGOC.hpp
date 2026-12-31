#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CLavaSurfaceSceneNodeProxyMP1.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CVector3f;

class CLavaRenderVolumeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLavaRenderVolumeGOC);

  CLavaRenderVolumeGOC(SGOComponentInfo& info);
  ~CLavaRenderVolumeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateRenderState(const CStateManager& mgr);
  void RebuildRenderNode(const CStateManager& mgr, bool active);
  void SetSurfaceOffset(float offset);
  CTransform4f GetSurfaceTransform() const;
  void AddCollider(const CVector3f& pos, float scale);
  void SetSurfaceHighlightInfo(const CVector3f& pos, float radius, float falloff, float amount);
  const CVector3f& GetSurfaceHighlightPosition() const;

  // The name is a guess.
  inline CLavaSurfaceSceneNodeProxyMP1* GetSceneNode() const { return mSceneNode.get(); }
  inline void SetSurfaceRotation(const CTransform4f& xf) {
    mSurfaceRotation = xf;
    mHasSurfaceRotation = true;
  }

private:
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  // The names from here on are guesses.
  float mSurfaceOffset; // along y
  rstl::single_ptr< CLavaSurfaceSceneNodeProxyMP1, NSceneNodeProxy::graveyard_traits > mSceneNode;
  CTransform4f mSurfaceRotation;
  bool mHasSurfaceRotation;
};
CHECK_SIZEOF(CLavaRenderVolumeGOC, 0x100);
