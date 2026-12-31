#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrRealCompareActionPayload;
struct SLdrAngleCompareVector;
class CPhaseRelayGOC;
class CRealValueRelayGOC;

namespace NAngleCompare {
// A direction: something's forward, or from one object to another. The names are guesses.
struct SAngleCompareVector {
  inline explicit SAngleCompareVector(int type)
  : mDirection(0.f, 0.f, 0.f), mObject(kInvalidUniqueId), mOtherObject(kInvalidUniqueId), mType(type), mFrom(-1), mTo(-1) {}

  CVector3f mDirection;
  TUniqueId mObject;
  TUniqueId mOtherObject;
  int mType;
  int mFrom;
  int mTo;
};
CHECK_SIZEOF(SAngleCompareVector, 0x20);
} // namespace NAngleCompare

class CAngleCompareGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAngleCompareGOC);

  CAngleCompareGOC(SGOComponentInfo& info);
  ~CAngleCompareGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ForceCheckForEvents(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_QueryAngle(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealCompareActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

private:
  enum EForceCheckForEvents { kFCFE_No, kFCFE_Yes };

  void InitializeCompareVector(CStateManager& mgr, NAngleCompare::SAngleCompareVector& vector,
                               const SLdrAngleCompareVector& properties);
  void CalculateCompareVector(CStateManager& mgr, NAngleCompare::SAngleCompareVector& vector);
  void CalculateAngle(CStateManager& mgr);
  void UpdatePhase(CStateManager& mgr);
  void SendEvents(CStateManager& mgr, EForceCheckForEvents force);
  bool ShouldThink(const CStateManager& mgr) const;
  const CPhaseRelayGOC* GetPhaseRelayGOC(const CStateManager& mgr) const;
  const CRealValueRelayGOC* GetRealValueRelayGOC(const CStateManager& mgr) const;
  inline float MeasureAngle(CStateManager& mgr);

  TFrameSignal::slot mThinkSlot;
  TUniqueId mPhaseRelay;
  TUniqueId mRealValueRelay;
  NAngleCompare::SAngleCompareVector mFirst;
  NAngleCompare::SAngleCompareVector mSecond;
  float mAngle; // degrees
  float mLastAngle;
  int mChange; // 0 none, 1 more, 2 less
};
CHECK_SIZEOF(CAngleCompareGOC, 0x100);
