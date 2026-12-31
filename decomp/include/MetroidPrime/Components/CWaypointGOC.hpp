#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CValidConnectionPredicate.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManagerObject;
class CTransform4f;
class CVector3f;
struct SLdrWaypoint;

class CWaypointGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CWaypointGOC);

  // An object with a waypoint that is active, no matter what its layer is.
  class CCheckWaypointPredicateActive : public CValidConnectionPredicate {
  public:
    ~CCheckWaypointPredicateActive() override {}
    bool IsValid(const CStateManagerObject& objects, TUniqueId id) const override;
  };

  CWaypointGOC(SGOComponentInfo& info);
  ~CWaypointGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  const CTransform4f& GetTransform(const CStateManagerObject& objects) const;
  const CVector3f& GetTranslation(const CStateManagerObject& objects) const;
  void GetNextActiveWaypoints(const CStateManagerObject& objects, rstl::vector< TUniqueId >& out) const;
  void GetNextWaypoints(const CStateManagerObject& objects, rstl::vector< TUniqueId >& out) const;
  TUniqueId GetNextActiveWaypoint(const CStateManagerObject& objects) const;
  TUniqueId GetNextWaypoint(const CStateManagerObject& objects) const;
  void GetPreviousActiveWaypoints(const CStateManagerObject& objects, rstl::vector< TUniqueId >& out) const;
  TUniqueId GetPreviousActiveWaypoint(const CStateManagerObject& objects) const;
  TUniqueId GetPreviousWaypoint(const CStateManagerObject& objects) const;
  inline const SLdrWaypoint* GetProperties() const { // the name is a guess
    return reinterpret_cast< const SLdrWaypoint* >(mProperties.get());
  }

  void OnAction_NotifyArrived(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Ping(CStateManager& mgr, const CScriptMsg& msg);

  static NScriptMsg::EScriptEvent GetArrivedEvent();
  static NScriptMsg::EScriptAction GetPingAction();
  static NScriptMsg::EScriptAction GetNotifyArrivedAction();
  void NotifyArrived(CStateManager& mgr, TUniqueId originator);
  TUniqueId GetNextActiveWaypointRandom(CStateManager& mgr, TUniqueId except) const;
  TUniqueId GetPreviousActiveWaypointRandom(CStateManager& mgr) const;
  void AddNextWaypointLink(const CWaypointGOC& next);
  void RemoveNextWaypointLink(const CStateManagerObject& objects, TUniqueId next);
  void AddPathControl(TUniqueId id);
  void RemovePathControl(TUniqueId id);

private:
  rstl::vector< TUniqueId > mPathControls; // the ones that want to know who arrives; the name is a guess
};
CHECK_SIZEOF(CWaypointGOC, 0x80);
