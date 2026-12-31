#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NWind.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

struct SLdrWindImpulseDataActionPayload;



struct SLdrGlobalWindData;

class CWindWakerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CWindWakerGOC);

  CWindWakerGOC(SGOComponentInfo& info);
  ~CWindWakerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CreateImpulse(CStateManager& mgr, const CScriptMsg& msg, const SLdrWindImpulseDataActionPayload& payload);

  void Think(CStateManager& mgr, float dt);

  const SLdrGlobalWindData& GetGlobalWindData() const;
  const NWind::SWindImpulseTrackingData& GetImpulse(NWind::EWindImpulseChannel channel) const;
  NWind::SWindImpulseTrackingData& Impulse(NWind::EWindImpulseChannel channel);
  CVector3f CalculateImpulsePosition(const CStateManager& mgr, const SLdrWindImpulseData& data) const;

private:
  TFrameSignal::slot mThinkSlot;
  rstl::reserved_vector< NWind::SWindImpulseTrackingData, 2 > mImpulses; // one for each channel
  bool mImpulseActive[2];
};
CHECK_SIZEOF(CWindWakerGOC, 0x180);
