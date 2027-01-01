#pragma once

#include "Kyoto/CSortedFunctor.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CHeadTracking.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrBoolActionPayload;

namespace NResetObject {
class SResetContext;
}

class CAnimUserNotify;
class CEntityGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;

class CCreatureHeadTrackingGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureHeadTrackingGOC);

  CCreatureHeadTrackingGOC(SGOComponentInfo& info);
  ~CCreatureHeadTrackingGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetHeadTrackingEnabled(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);

  void Think(CStateManager& mgr, float dt);
  enum EGetHeadTrackingTargetPriority : int;
  typedef TFunctorR< const CEntityGOC* const, const CStateManager& > TGetTargetFunctor; // the name is a guess
  void ConnectCreatureFunctors(CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void EnableHeadTracking(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void DisableHeadTracking(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void DisableHeadTrackingImmediately(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void ResetHeadTracking(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void HandleDisableHeadTracking(CStateManager& mgr, const CAnimUserNotify& notify);
  const CEntityGOC* GetHeadTrackingTarget(const CStateManager& mgr) const;
  void ConnectAllowHeadTracking(const TFunctorR< const bool, const CStateManager&, const TUniqueId >& callback);
  void ConnectGetHeadTrackingTarget(const TGetTargetFunctor& callback, EGetHeadTrackingTargetPriority priority);
  rstl::optional_object< CTransform4f > GetHeadTransform() const;

private:
  TFrameSignal::slot mThinkSlot;
  CHeadTracking mHeadTracking;
  rstl::vector< CSortedFunctor< TGetTargetFunctor > > mGetTargetFunctors;
};
CHECK_SIZEOF(CCreatureHeadTrackingGOC, 0x1c0);
