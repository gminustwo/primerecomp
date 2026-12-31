#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CUnitVector3f;
class CVector3f;

// Looks for a surface in one direction, or in that of the objects it is linked to, once or again and again; tells its
// connections and shows with a phase and with other objects where it is.
class CCollisionProbeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCollisionProbeGOC);

  CCollisionProbeGOC(SGOComponentInfo& info);
  ~CCollisionProbeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_StopContinualCollisionProbe(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartContinualCollsionProbe(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CheckCollision(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  CAABox CalculateCollisionBounds(const CStateManager& mgr) const;

private:
  void LoadFilter();
  void CheckCollision(CStateManager& mgr);
  void DoCollisionCheck(CStateManager& mgr, TPhysicsObjectId ignored, const CVector3f& start,
                        const CVector3f& direction, float length);
  CTransform4f BuildTransform(const CVector3f& position, const CUnitVector3f& direction) const;
  void NotifyCollisionFail(CStateManager& mgr);
  void NotifyCollisionHit(CStateManager& mgr, const CTransform4f& xf, float phase);
  void NotifyCollisionMiss(CStateManager& mgr, const CTransform4f& xf);
  void SetPhaseAndDrivenTransforms(CStateManager& mgr, float phase, const CTransform4f& xf,
                                   const NScriptMsg::SOriginator& originator);
  // The game inlines these; the names are guesses.
  CVector3f GetDirection() const;
  bool IsInView(const CVector3f& eye, const CVector3f& target) const;
  bool IsWantedMaterial(const CCollisionMaterial& material) const;
  template < typename F >
  bool VisitTargets(const CStateManager& mgr, const rstl::vector< TUniqueId >& targets, F visit) const;

  TFrameSignal::slot mThinkSlot;
  rstl::rc_ptr< ICollisionFilter > mFilter;
  TUniqueId mPhaseRelayId;
  float mTimeToCheck;
  bool mHasTargets;
  bool mHasIgnored;
  bool mContinual;
  bool mWasHit;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CCollisionProbeGOC, 0, true > mLinkCollisionProbe;
};
CHECK_SIZEOF(CCollisionProbeGOC, 0xc0);
