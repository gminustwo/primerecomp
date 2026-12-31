#pragma once

#include "Collision/COBBox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A box to walk through from one audio effect's region to another's: the effects fade in along it, and a phase tells others
// how far the player has come. The names of the fields are guesses.
class CAudioPluginEffectCrossfadeSendGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAudioPluginEffectCrossfadeSendGOC);

  CAudioPluginEffectCrossfadeSendGOC(SGOComponentInfo& info);
  ~CAudioPluginEffectCrossfadeSendGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void TransformChangedCallback(const CEntityGOC& entity);

  void Enable(CStateManager& mgr);
  void Disable(CStateManager& mgr);
  void ComputeBoundingOBBoxes();
  void FindLinkedEffects(CStateManager& mgr);
  void RebuildPhaseUtil(CStateManager& mgr);
  void UpdatePhaseResponders(CStateManager& mgr);
  void ParameterizeLinkedEffects(CStateManager& mgr);
  void ListenerExit(CStateManager& mgr);
  void ListenerEnter(CStateManager& mgr);

private:
  TFrameSignal::slot mThinkSlot;
  TTransformSignal::slot mTransformChangedCallbackSlot;
  bool mStarted;
  bool mEnabled;
  bool mListenerInside;
  bool mMoved;
  COBBox mBox;
  COBBox mBoxTurned; // seen from the other end
  rstl::vector< TUniqueId > mEffects;
  rstl::vector< TUniqueId > mEffectsBehind;
  rstl::single_ptr< CPhaseDriverUtil > mPhaseUtil;
  float mPhase;
};
CHECK_SIZEOF(CAudioPluginEffectCrossfadeSendGOC, 0x180);
