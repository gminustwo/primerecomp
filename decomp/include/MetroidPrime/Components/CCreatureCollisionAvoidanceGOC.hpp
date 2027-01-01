#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/CCollisionAvoidanceManagerGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/PathFinding/CCollisionAvoidance.hpp"
#include "MetroidPrime/PathFinding/NCollisionAvoidance.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

namespace NResetObject {
class SResetContext;
}

class CAnimationControllerGOC;
class CPathFindGOC;
class ISlot;
class CVector2f;

class CCreatureCollisionAvoidanceGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureCollisionAvoidanceGOC);

  CCreatureCollisionAvoidanceGOC(SGOComponentInfo& info);
  ~CCreatureCollisionAvoidanceGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  rstl::optional_object< CVector2f >
  CalculateCollisionAvoidanceVelocity(const CStateManager& mgr, const CVector2f& velocity, float maxSpeed) const;

  typedef TFunctorR< const bool, const CStateManager& > TAllowCollisionAvoidanceCallback;
  void CacheOptionalComponents();
  void ConnectFunctors(CStateManager& mgr);
  void UpdateRandomOffset(CStateManager& mgr);
  void UpdateThinkHandle();
  void OnGatherCollisionAvoidanceAgents(CStateManager& mgr,
                                        rstl::vector< NCollisionAvoidance::SCollisionAvoidanceAgent >& agents,
                                        const NCollisionAvoidance::EOptimizationVelocityType type);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectAllowCollisionAvoidance(const TAllowCollisionAvoidanceCallback& callback);
  const CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  void UpdateCanApplyCollisionAvoidance(const CStateManager& mgr);
  const CPathFindGOC* GetPathFindGOC(const CStateManager& mgr) const;

private:
  TFrameSignal::slot mThinkSlot;
  rstl::single_ptr< ISlot > mGatherSlot;
  rstl::vector< TAllowCollisionAvoidanceCallback > mAllowCallbacks;
  CCollisionAvoidance mAvoidance;
  bool mCanApply;
  bool mRandomOffsetOutdated;
  TUniqueId mAnimationControllerId;
  TUniqueId mPathFindId;
};
CHECK_SIZEOF(CCreatureCollisionAvoidanceGOC, 0xd40);
