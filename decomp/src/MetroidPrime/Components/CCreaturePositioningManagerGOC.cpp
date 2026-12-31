#include "MetroidPrime/Components/CCreaturePositioningManagerGOC.hpp"

#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

struct SIsReservation {
  inline SIsReservation(TUniqueId owner, const CVector3f& position) : mOwnerId(owner), mPosition(position) {}
  inline bool operator()(const CCreaturePositioningManagerGOC::SReservedPosition& reserved) const {
    return reserved.mOwnerId == mOwnerId && close_enough(reserved.mPosition, mPosition, 0.0001f);
  }

  TUniqueId mOwnerId;
  CVector3f mPosition;
};

COMPONENT_CASTS_SOURCE(CCreaturePositioningManagerGOC, 0x5ba03233)

COMPONENT_TYPE_SOURCE(CCreaturePositioningManagerGOC, 0x5ba03233)

COMPONENT_INTERFACE_SOURCE(CCreaturePositioningManagerGOC, 0x5ba03233)

void CCreaturePositioningManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CCreaturePositioningManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  if (mgr.GameData()->GetCreaturePositioningManagerId() == GetUniqueId()) {
    mgr.GameData()->SetCreaturePositioningManagerId(kInvalidUniqueId);
  }
}

CCreaturePositioningManagerGOC::CCreaturePositioningManagerGOC(SGOComponentInfo& info) : CGameObjectComponent(info) { mCreatures.reserve(8); }

CCreaturePositioningManagerGOC::~CCreaturePositioningManagerGOC() {}

void CCreaturePositioningManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreaturePositioningManagerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CCreaturePositioningManagerGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (mgr.GameData()->GetCreaturePositioningManagerId() == kInvalidUniqueId) {
    mgr.GameData()->SetCreaturePositioningManagerId(GetUniqueId());
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

bool CCreaturePositioningManagerGOC::AddCreature(TUniqueId id) {
  rstl::reserve_more(mCreatures, 1);
  mCreatures.push_back(id);
  return true;
}

void CCreaturePositioningManagerGOC::RemoveCreature(TUniqueId id) {
  const rstl::vector< TUniqueId >::iterator it = rstl::find(mCreatures.begin(), mCreatures.end(), id);
  if (it != mCreatures.end()) {
    mCreatures.erase(it);
  }
}

bool CCreaturePositioningManagerGOC::IsPositionReserved(const CStateManager& mgr, const CVector3f& position, float radius, TUniqueId owner) const {
  for (const SReservedPosition& reserved : mReservedPositions) {
    if (reserved.mOwnerId != owner) {
      const float distance = reserved.mRadius + radius;
      if ((position - reserved.mPosition).MagSquared() < distance * distance) {
        return true;
      }
    }
  }
  for (const TUniqueId id : mCreatures) {
    if (id != owner) {
      const CCreaturePositioningGOC* const creature =
          CCreaturePositioningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id));
      if (creature != nullptr && creature->GetDesiredPosition().valid()) {
        const CVector3f desired = *creature->GetDesiredPosition();
        const float distance = creature->GetProperties().mCollisionRadius + radius;
        if ((position - desired).MagSquared() < distance * distance) {
          return true;
        }
      }
    }
  }
  return false;
}

bool CCreaturePositioningManagerGOC::ReservePosition(const CStateManager& mgr, const CVector3f& position, float radius, TUniqueId owner) {
  if (IsPositionReserved(mgr, position, radius, owner)) {
    return false;
  }
  rstl::reserve_more(mReservedPositions, 1);
  mReservedPositions.push_back({owner, position, radius});
  return true;
}

void CCreaturePositioningManagerGOC::ForceReservePosition(const CStateManager& mgr, const CVector3f& position, float radius, TUniqueId owner) {
  rstl::reserve_more(mReservedPositions, 1);
  mReservedPositions.push_back({owner, position, radius});
}

void CCreaturePositioningManagerGOC::FreePosition(const CStateManager& mgr, const CVector3f& position, TUniqueId owner) {
  if (mReservedPositions.size() > 0) {
    const rstl::vector< SReservedPosition >::iterator it =
        rstl::remove_if(mReservedPositions.begin(), mReservedPositions.end(), SIsReservation(owner, position));
    if (it != mReservedPositions.end()) {
      mReservedPositions.erase(it); // only one of them
    }
  }
}

bool CCreaturePositioningManagerGOC::FindReservedPositionForOwner(TUniqueId owner, SReservedPosition& out) const {
  for (const SReservedPosition& reserved : mReservedPositions) {
    if (reserved.mOwnerId == owner) {
      out = reserved;
      return true;
    }
  }
  return false;
}

COMPONENT_CONSTRUCT(CCreaturePositioningManagerGOC)
COMPONENT_SIZE(CCreaturePositioningManagerGOC)
