// Written by tools/goc.py. To work on this class by hand, take this line out of its files first.
#pragma once

#include "MetroidPrime/CEntityGOC.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "types.h"

class CAABoxCollisionTree;
class CPhysicsObject;
class CTerrainSceneNodeProxy;

class CTerrainGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CTerrainGOC);

  CTerrainGOC(SGOComponentInfo& info);
  ~CTerrainGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void PrePhysics(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);

  // Only the triangles near something that moves. The names of the fields are guesses.
  struct STerrainCollisionObject {
    TPhysicsObjectId mId = kInvalidPhysicsObjectId;
    rstl::rc_ptr< CAABoxCollisionTree > mTree;
  };

  void OnLoad(CStateManager& mgr);
  CPhysicsObject* PhysicsObject(CStateManager& mgr, const STerrainCollisionObject& object);
  void SetFunctorsActive(CStateManager& mgr, bool active);
  void DeleteTerrainPhysics(CStateManager& mgr, STerrainCollisionObject& object);
  void RebuildRenderNode(CStateManager& mgr, bool active);
  void UpdateTerrainPhysics(CStateManager& mgr, STerrainCollisionObject& object, float dt);

private:
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::ncrc_ptr< CTerrainSceneNodeProxy > mSceneNode; // the name is a guess
  char x90_[0x30];
  TFrameSignal::slot mPrePhysicsSlot;
  STerrainCollisionObject mCollision; // the name is a guess
  char x118_[0x28];
};
CHECK_SIZEOF(CTerrainGOC, 0x140);
