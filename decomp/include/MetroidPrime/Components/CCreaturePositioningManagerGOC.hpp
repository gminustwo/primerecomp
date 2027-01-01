#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CCreaturePositioningManagerGOC : public CGameObjectComponent {
public:
  struct SReservedPosition { // the names of the fields are guesses
    TUniqueId mOwnerId;
    CVector3f mPosition;
    float mRadius;
  };

  COMPONENT_CASTS(CCreaturePositioningManagerGOC);

  CCreaturePositioningManagerGOC(SGOComponentInfo& info);
  ~CCreaturePositioningManagerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool AddCreature(TUniqueId id);
  void RemoveCreature(TUniqueId id);
  // By another creature, or its desired position.
  bool IsPositionReserved(const CStateManager& mgr, const CVector3f& position, float radius, TUniqueId owner) const;
  bool ReservePosition(const CStateManager& mgr, const CVector3f& position, float radius, TUniqueId owner);
  void ForceReservePosition(const CStateManager& mgr, const CVector3f& position, float radius, TUniqueId owner);
  void FreePosition(const CStateManager& mgr, const CVector3f& position, TUniqueId owner);
  bool FindReservedPositionForOwner(TUniqueId owner, SReservedPosition& out) const;

private:
  rstl::vector< TUniqueId > mCreatures; // their positioning components
  rstl::vector< SReservedPosition > mReservedPositions;
  char x60_[0x20];
};
CHECK_SIZEOF(CCreaturePositioningManagerGOC, 0x80);
