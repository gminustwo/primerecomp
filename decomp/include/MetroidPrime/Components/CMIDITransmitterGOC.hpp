#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrMIDIChannelActionPayload;

class CMIDIEvent;

// Sends the notes of a song to the receivers (CMIDIReceiverGOC) inside its shape.
class CMIDITransmitterGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CMIDITransmitterGOC);

  CMIDITransmitterGOC(SGOComponentInfo& info);
  ~CMIDITransmitterGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetChannel(CStateManager& mgr, const CScriptMsg& msg, const SLdrMIDIChannelActionPayload& payload);
  void OnAction_DisableTransmission(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableTransmission(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void OnMIDIChannelEvent(CStateManager& mgr, const CMIDIEvent& event);
  void OnMIDISystemEvent(CStateManager& mgr, const CMIDIEvent& event);
  uint GetTransmitterId() const;
  void StartListening(CStateManager& mgr);
  void StopListening(CStateManager& mgr);
  void UpdateCurrentReceivers(CStateManager& mgr);
  void GetReceiversInRange(CStateManager& mgr, rstl::growable_reserved_vector< TUniqueId, 128 >& out) const;

private:
  inline bool IsListening() const { return mChannelConnection.get() != nullptr; }

  TFrameSignal::slot mThinkSlot;
  TPrimitiveShapeList mShapes;
  rstl::single_ptr< ISlot > mChannelConnection;
  rstl::single_ptr< ISlot > mSystemConnection;
  rstl::growable_reserved_vector< TUniqueId, 128 > mReceivers;
  uint mChannel; // none is all of them
  bool mTransmitting;
};
CHECK_SIZEOF(CMIDITransmitterGOC, 0x300);
