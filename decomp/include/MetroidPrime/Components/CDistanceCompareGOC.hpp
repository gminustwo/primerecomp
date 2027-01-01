#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CPhaseDriverUtil.hpp"
#include "MetroidPrime/CRealValueDriverUtil.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrDistanceComparePayload;


namespace NDistanceCompareGOC {
// The names of the values are guesses.
enum EGroupComparisonResult { kGCR_Closest, kGCR_Farthest };
enum EObjectType { kOT_Self, kOT_Player, kOT_Linked, kOT_TargetOfLinked };
} // namespace NDistanceCompareGOC

class CDistanceCompareGOC : public CGameObjectComponent {
public:
  enum EComparisonSide { kCS_From, kCS_To }; // the names are guesses
  enum ELinkType { kLT_Start, kLT_End };      // as are these

  COMPONENT_CASTS(CDistanceCompareGOC);

  CDistanceCompareGOC(SGOComponentInfo& info);
  ~CDistanceCompareGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetOriginatorAsCompareToObject(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetOriginatorAsCompareFromObject(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryDistance(CStateManager& mgr, const CScriptMsg& msg, const SLdrDistanceComparePayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ConnectionTransformsChanged(const CEntityGOC& entity);
  void Think(CStateManager& mgr, float dt);

  TUniqueId GetComparisonObject(const CStateManager& mgr, NDistanceCompareGOC::EObjectType type, EComparisonSide side) const;
  void OnToTargetChanged(CStateManager& mgr, TUniqueId id);
  void OnFromTargetChanged(CStateManager& mgr, TUniqueId id);
  TUniqueId GetLinkedDistanceObject(const CStateManager& mgr, ELinkType type) const;
  void RebuildDriverUtils(CStateManager& mgr);
  void CreateTransformUpdateHandle(CStateManager& mgr, const TUniqueId& id, EComparisonSide side);
  void CalculateDistanceAndUpdatePhase(CStateManager& mgr);
  float GetPhase(const CStateManager& mgr) const;
  void SendGroupComparisonMessage(CStateManager& mgr, NDistanceCompareGOC::EGroupComparisonResult result);

  inline float GetDistanceSquared() const { return mDistanceSquared; } // the game inlines it; the name is a guess

private:
  TFrameSignal::slot mThinkSlot;
  NScriptMsg::SOriginator mOriginator; // this one, for the utilities
  TTransformSignal::slot mFromTransformChangedSlot;
  TTransformSignal::slot mToTransformChangedSlot;
  TUniqueId mFromId;
  TUniqueId mToId;
  TUniqueId mStartId;
  TUniqueId mEndId;
  float mDistanceSquared;
  bool mTransformChanged;
  rstl::single_ptr< CPhaseDriverUtil > mPhaseUtil;
  rstl::single_ptr< CRealValueDriverUtil > mRealValueUtil;
};
CHECK_SIZEOF(CDistanceCompareGOC, 0x180);
