#pragma once

#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NGameSpline.hpp"
#include "MetroidPrime/NObjectFollow.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/MotionSplineCollisionGeneration/IMotionSplineCollisionGeneration.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// The path that others move along, made from the waypoints it is connected to.
class ISlot;
class CWaypointGOC;
struct SLdrBoolActionPayload;

// A path through waypoints that others move along. It can have a mesh to collide with.
class CPathControlGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPathControlGOC);

  CPathControlGOC(SGOComponentInfo& info);
  ~CPathControlGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void PostAreaMoved(CStateManager& mgr, const CVector3f& offset) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_DisableDebugDrawCollision(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableDebugDrawCollision(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RemoveLastPathWaypoint(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_RebuildPath(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DEBUG_DumpCollisionAsObj(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_AddOriginatorWaypointToPath(CStateManager& mgr, const CScriptMsg& msg);

  void ConstructSplineData(CStateManager& mgr);
  rstl::single_ptr< ISlot > ConnectRebuildPathNotification(const TFunctorR< void, CStateManager& >& callback);
  rstl::single_ptr< ISlot >
  ConnectSplineTransformUpdatedNotification(const TFunctorR< void, CStateManager& >& callback);

  // The game inlines these; the names are guesses.
  inline const CMotionSpline& GetSpline() const { return mSpline; }
  inline const rstl::vector< TUniqueId >& GetWaypointIds() const { return mWaypointIds; }
  void OnAction_SetAutoRebuildForOFO(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void ObjectFollowObjectCallback(CStateManager& mgr, float dt, const NObjectFollow::EMovedObject moved);
  void Think(CStateManager& mgr, float dt);
  bool ShouldThink() const;
  void UpdateThinkStatus(CStateManager& mgr);
  void RebuildCollisionMesh(CStateManager& mgr);
  void TrySendReachedLengthEvent(CStateManager& mgr);
  void RebuildPath(CStateManager& mgr);
  void DeletePhysicsObject(CStateManager& mgr);
  void SetSplineTransform(CStateManager& mgr, const CTransform4f& xf);
  rstl::single_ptr< ISlot > ConnectArrivedAtWaypoint(
      const TFunctorR< void, CStateManager&, const TUniqueId, const CTransform4f&, const TUniqueId >& callback);
  void SetWaypointIds(rstl::vector< TUniqueId >& ids);
  int GetWaypointIndexByLength(const CStateManager& mgr, float length) const;
  void WaypointArrived(CStateManager& mgr, const TUniqueId& waypoint, const CTransform4f& xf,
                       const TUniqueId& originator);
  void NotifyPathComplete(CStateManager& mgr, const CTransform4f& xf, const TUniqueId& originator);
  bool CheckPathControlPointsDirty(const CStateManager& mgr) const;

private:
  NObjectFollow::TMovedSignal::slot mObjectFollowSlot;
  TFrameSignal::slot mThinkSlot;
  CMotionSpline mSpline;
  CSphere mBounds; // around the waypoints
  rstl::vector< TUniqueId > mWaypointIds;
  TPhysicsObjectId mPhysicsObjectId;
  rstl::auto_ptr< IMotionSplineCollisionGeneration > mCollisionGeneration;
  bool mSplineBuilt;
  bool mAutoRebuildForObjectFollow;
  bool mWaypointsGiven;                   // by others, not by its links
  rstl::vector< ushort > mReachedLengths; // the connections that were told that the path is that long
  TSignalR< void, CStateManager& > mSplineTransformUpdated;
  TSignalR< void, CStateManager& > mPathRebuilt;
  TSignalR< void, CStateManager&, const TUniqueId, const CTransform4f&, const TUniqueId > mArrivedAtWaypoint;

  inline void UpdateBounds(const CAABox& box);
  static inline CWaypointGOC* WaypointOf(CStateManager& mgr, TUniqueId id);

  friend struct SPathControlGOCLayout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SPathControlGOCLayout {
  CHECK_OFFSETOF(CPathControlGOC, mSpline, 0xc0);
  CHECK_OFFSETOF(CPathControlGOC, mWaypointIds, 0x198);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CPathControlGOC, 0x280);
