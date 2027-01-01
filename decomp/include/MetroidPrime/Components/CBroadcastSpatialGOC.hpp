#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IBroadcasterGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;

class CBroadcastSpatialGOC : public IBroadcasterGOC {
public:
  COMPONENT_CASTS(CBroadcastSpatialGOC);

  CBroadcastSpatialGOC(SGOComponentInfo& info);
  ~CBroadcastSpatialGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_EndBroadcasting(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_BroadcastAllDeprecated(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_BroadcastOneShotWithOriginatorTransform(CStateManager& mgr, const CScriptMsg& msg,
                                                        const SLdrDataEnumValueActionPayload& payload);
  void OnAction_BroadcastAll(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_BeginBroadcastingDeprecated(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_BeginBroadcasting(CStateManager& mgr, const CScriptMsg& msg,
                                  const SLdrDataEnumValueActionPayload& payload);
  void OnAction_BroadcastOneShot(CStateManager& mgr, const CScriptMsg& msg,
                                 const SLdrDataEnumValueActionPayload& payload);
  void OnAction_BroadcastOneShotDeprecated(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  static void DoBroadcast(CStateManager& mgr, const CGuid& kind, const CDataEnumValue& tag,
                          const TPrimitiveShapeList& shapes, const CGameObjectComponent& sender,
                          const NScriptMsg::SOriginator& originator, const rstl::vector< TUniqueId >& excluded,
                          TAreaId area);
  static void DoBroadcast(CStateManager& mgr, const CGuid& kind, const CDataEnumValue& tag,
                          const TPrimitiveShapeList& shapes, const CTransform4f& xf, const CVector3f& scale,
                          const CGameObjectComponent& sender, const NScriptMsg::SOriginator& originator,
                          const rstl::vector< TUniqueId >& excluded, TAreaId area);
  void SetPrimitiveShapeList(const TPrimitiveShapeList& shapes);

private:
  enum EBroadcastState { kBS_Broadcasting, kBS_Idle };

  void UpdateThinkStatus();
  inline NScriptMsg::SOriginator OriginatorFor(const CScriptMsg& msg) const;
  inline TAreaId AreaToBroadcastIn() const;
  inline void BroadcastAll(CStateManager& mgr, const CScriptMsg& msg, const CDataEnumValue& tag);
  inline void Begin(const CScriptMsg& msg, const CDataEnumValue& tag);

  TFrameSignal::slot mThinkSlot;
  TPrimitiveShapeList mShapes;
  bool mShapesGiven; // by somebody else
  rstl::vector< TUniqueId > mStopping;
  EBroadcastState mState;
  CDataEnumValue mTag;
  NScriptMsg::SOriginator mOriginator;
};
CHECK_SIZEOF(CBroadcastSpatialGOC, 0x140);
