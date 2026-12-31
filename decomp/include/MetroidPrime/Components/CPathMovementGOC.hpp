#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrBoolActionPayload;

// Moves the player's object along splines, steered by the stick.
class CPathMovementGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPathMovementGOC);

  CPathMovementGOC(SGOComponentInfo& info);
  ~CPathMovementGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_StartIgnoringInput(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableMagnetization(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDebugDrawEnabled(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void OnAction_StopIgnoringInput(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetDebugDrawJunctionPointsEnabled(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrBoolActionPayload& payload);
  void OnAction_SetDebugDrawMagnetizationPointsEnabled(CStateManager& mgr, const CScriptMsg& msg,
                                                       const SLdrBoolActionPayload& payload);
  void OnAction_DisableMagnetization(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopProcessingInput(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartProcessingInput(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  bool CanMoveToNewPosition(const CStateManager& mgr, const CVector3f& position, const CVector3f& target) const;

  bool IsVisibleFromPosition(const CStateManager& mgr, const CVector3f& position, const CVector3f& target) const;
  void CacheSpeedExtents();
  void RebuildSpeedBasedPhaseDriverUtil(CStateManager& mgr);
  void SnapToInitialPath(CStateManager& mgr);
  void HandleSpeedBasedPhaseDriving(CStateManager& mgr);
  void OnPathChanged(CStateManager& mgr);
  void CheckTimeRangeEvents(CStateManager& mgr, float from, float to);

private:
  TFrameSignal::slot mThinkSlot;
  CVector3f mPathPosition;
  CVector2f mHeldInput; // the direction that the stick was held in
  float mSpeed;
  float mTargetSpeed;
  float mPathLength; // how far along the path it is
  float mPathTime;
  float mMagnetizationSpeed;
  bool mProcessingInput;
  bool mIgnoringInput;
  bool mHoldingInput;
  bool mMagnetized;
  bool mSnapped;
  bool mStopped; // at an end of the path or at a corner
  TUniqueId mStoppedAtId; // the magnetization point
  TUniqueId mPathId;
  rstl::single_ptr< ISlot > mPathRebuiltSlot;
  rstl::single_ptr< ISlot > mPathMovedSlot;
  float mMinSpeed;
  float mSpeedScale; // one by the difference between the fastest and the slowest
  rstl::single_ptr< CPhaseDriverUtil > mSpeedPhaseDriver;
  rstl::rc_ptr< ICollisionFilter > mVisibilityFilter;
};
CHECK_SIZEOF(CPathMovementGOC, 0x100);
