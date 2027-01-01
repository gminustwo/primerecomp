#pragma once

#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

class CEntityGOC;

class CCharacterPrimitivesCollisionGOC : public IPhysicsGOC {
public:
  COMPONENT_CASTS(CCharacterPrimitivesCollisionGOC);

  CCharacterPrimitivesCollisionGOC(SGOComponentInfo& info);
  ~CCharacterPrimitivesCollisionGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  const CPhysicsObject* GetPhysicsObject(const CStateManager& mgr) const override;
  CPhysicsObject* PhysicsObject(CStateManager& mgr) override;
  // Tells the other side of a collision about it.
  void SendReciprocalCollidedWith(CStateManager& mgr, const CCollisionInfoList& list) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static CCharacterPrimitivesCollisionGOC* CreateGOC(CStateManager& mgr, CEntityGOC& entity);
  rstl::single_ptr< ISlot > AddCollidedWithCallback(
      TFunctorR< void, CStateManager&, CCharacterPrimitivesCollisionGOC&, const CCollisionInfoList& > callback);
  inline void SetPhysicsObjectId(TPhysicsObjectId id) { mPhysicsObjectId = id; }

private:
  TSignalR< void, CStateManager&, CCharacterPrimitivesCollisionGOC&, const CCollisionInfoList& > mCollidedWith;
  TPhysicsObjectId mPhysicsObjectId;
  char x6c_[0x14];
};
CHECK_SIZEOF(CCharacterPrimitivesCollisionGOC, 0x80);
