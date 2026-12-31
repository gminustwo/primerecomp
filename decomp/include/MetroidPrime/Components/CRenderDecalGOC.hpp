#pragma once

#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CRenderDecalGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRenderDecalGOC);

  CRenderDecalGOC(SGOComponentInfo& info);
  ~CRenderDecalGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SceneVisibilityChanged(CStateManager& mgr, bool visible);
  void TransformChangedCallback(const CEntityGOC& entity);
  void UpdateBeforeRenderState(CStateManager& mgr);
  void TryInitializeDecal(CStateManager& mgr);

  void UpdateActiveState(CStateManager& mgr);

  void SetDecalAlbedo(CStateManager& mgr, const CColor4f& color);

  void RemoveDecal(CStateManager& mgr);

  void RebuildDecal(CStateManager& mgr);

private:
  enum { kNoDecal = -1 };

  TStateSignal::slot mUpdateBeforeRenderStateSlot;
  TTransformSignal::slot mTransformChangedCallbackSlot;
  TVisibilitySignal::slot mSceneVisibilityChangedSlot;
  int mDecal;
  CColor4f mAlbedo;
  bool mMoved;
  bool mSceneVisible;
};
CHECK_SIZEOF(CRenderDecalGOC, 0x140);
