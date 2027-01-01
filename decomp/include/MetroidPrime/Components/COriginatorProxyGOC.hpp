#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IProxyGOC.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrBoolActionPayload;

// Stands for whoever caused it to be made, or for the originator of a later message.
class COriginatorProxyGOC : public IProxyGOC {
public:
  COMPONENT_CASTS(COriginatorProxyGOC);

  COriginatorProxyGOC(SGOComponentInfo& info);
  ~COriginatorProxyGOC() override;
  EGOComponentType GetComponentType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  const CEntityGOC* GetRepresentativeEntity(const CStateManager& mgr) const override;
  CEntityGOC* RepresentativeEntity(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetRepresentedEntityUsingOriginator(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetCollisionEnabled(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);

  void Think(CStateManager& mgr, float dt);

private:
  // An object made during the game waits for its creator to be gone, even while it is inactive.
  inline bool NeedsThink() const { return EntityGOC()->IsGenerated() || IsReallyActive(); }
  inline CEntityGOC* FindRepresented(const CStateManager& mgr) const;

  TFrameSignal::slot mThinkSlot;
  TUniqueId mCreatorId; // the names are guesses
  TUniqueId mRepresentedId;
};
CHECK_SIZEOF(COriginatorProxyGOC, 0xc0);
