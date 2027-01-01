#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/map.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"


namespace NResetObject {
class SResetContext;
} // namespace NResetObject

// Knows for how long the creature has been able, or unable, to see its possible targets. The checks are spread over the frames.
class CLineOfSightGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CLineOfSightGOC);

  CLineOfSightGOC(SGOComponentInfo& info);
  ~CLineOfSightGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  float GetTimeWithLineOfSight(TUniqueId id) const;
  float GetTimeWithoutLineOfSight(TUniqueId id) const;
  bool CalculateHasLineOfSightForTarget(const CStateManager& mgr, const CEntityGOC& target,
                                        rstl::optional_object< CTransform4f > from) const;
  void TryUpdateHasLineOfSight(CStateManager& mgr, EAITaskScheduling scheduling);
  void PopGatherCheckedTargetsFunctor(
      const TFunctorR< void, const CStateManager&, rstl::growable_reserved_vector< TUniqueId, 32 >& >& functor);
  void PushGatherCheckedTargetsFunctor(
      const TFunctorR< void, const CStateManager&, rstl::growable_reserved_vector< TUniqueId, 32 >& >& functor);
  void
  PushCustomCalculateLineOfSightFunctor(const TFunctorR< const bool, const CStateManager&, const TUniqueId >& functor);
  void
  PopCustomCalculateLineOfSightFunctor(const TFunctorR< const bool, const CStateManager&, const TUniqueId >& functor);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  bool ShouldThink() const;
  bool CalculateHasLineOfSightForTarget(CStateManager& mgr, TUniqueId target) const;
  void CancelLineOfSightRequest(CStateManager& mgr);
  void UpdateLineOfSightForTarget(CStateManager& mgr, TUniqueId target, float time);
  CVector3f GetLineOfSightOriginLocalOffset(const CStateManager& mgr) const;

private:
  // The names of the fields are guesses.
  struct SLoSTargetInfo {
    inline SLoSTargetInfo()
    : mTimeWith(0.f)
    , mTimeWithout(0.f)
    , mAge(0.f) {}

    float mTimeWith;
    float mTimeWithout;
    float mAge; // since it was checked
  };
  enum { kMaxTargets = 8 };
  typedef rstl::fixed_allocator< kMaxTargets, 48 > TTargetAllocator;
  typedef rstl::map< TUniqueId, SLoSTargetInfo, rstl::less< TUniqueId >, TTargetAllocator > TTargets;
  typedef TFunctorR< void, const CStateManager&, rstl::growable_reserved_vector< TUniqueId, 32 >& > TGatherFunctor;
  typedef TFunctorR< const bool, const CStateManager&, const TUniqueId > TCalculateFunctor;

  TFrameSignal::slot mThinkSlot;
  rstl::auto_ptr< ICreatureCondition > mCondition;
  rstl::optional_object< CAITaskRequest > mRequest;
  TTargets mTargets;
  TTargetAllocator::memory mTargetMemory;
  rstl::growable_reserved_vector< TGatherFunctor, 10 > mGatherFunctors;       // the last one counts
  rstl::growable_reserved_vector< TCalculateFunctor, 10 > mCalculateFunctors; // as here
  float mTime;                                                                // since the last checks
  int mNodeId;                                                                // the eyes
};
CHECK_SIZEOF(CLineOfSightGOC, 0x580);
