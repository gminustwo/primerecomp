#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrActorCollision.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/ActorPhysicsPrimitive/IActorPhysicsPrimitive.hpp"
#include "MetroidPrime/Typedefs/PlatformRiderJumpMomentumOverride/IPlatformRiderJumpMomentumOverride.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

namespace NPlayerShared {
enum EBounceJumpType : int;
}

class CActorCollisionGOC : public IPhysicsGOC {
public:
  COMPONENT_CASTS(CActorCollisionGOC);

  CActorCollisionGOC(SGOComponentInfo& info);
  ~CActorCollisionGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void AreaMoved(CStateManager& mgr, const CVector3f& offset) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  const CPhysicsObject* GetPhysicsObject(const CStateManager& mgr) const override;
  CPhysicsObject* PhysicsObject(CStateManager& mgr) override;
  // Tells the other side of a collision about it.
  void SendReciprocalCollidedWith(CStateManager& mgr, const CCollisionInfoList& list) override;

  void OnAction_EnableRiders(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableRiders(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void PostPhysicsUpdate(CStateManager& mgr, float dt);
  void PrePhysicsUpdate(CStateManager& mgr, float dt);
  void TransformChangedExternally(const CEntityGOC& entity);

  // The game inlines it; the name is a guess.
  inline const SLdrActorCollision& GetProperties() const {
    return *static_cast< const SLdrActorCollision* >(mProperties.get());
  }

  typedef TFunctorR< void, CStateManager&, CActorCollisionGOC&, const CCollisionInfoList& > TCollidedWithCallback;
  typedef TFunctorR< void, CStateManager&, CActorCollisionGOC& > TUpdateCallback;
  typedef TSignalR< void, CStateManager&, CActorCollisionGOC&, const CCollisionInfoList& > TCollidedWithSignal;
  typedef TSignalR< void, CStateManager&, CActorCollisionGOC& > TUpdateSignal;

  const IPlatformRiderJumpMomentumOverride* GetPlatformRiderJumpMomentumOverride() const;
  rstl::single_ptr< ISlot > AddCollidedWithCallback(TCollidedWithCallback callback);
  rstl::single_ptr< ISlot > AddPreUpdateCallback(TUpdateCallback callback);
  rstl::single_ptr< ISlot > AddPostUpdateCallback(TUpdateCallback callback);
  void TeleportTo(CStateManager& mgr, const CTransform4f& xf);
  void OnPlayerBounce(CStateManager& mgr, NPlayerShared::EBounceJumpType type);

private:
  void SetupPhysicsObject(CStateManager& mgr);
  void HookupCallbacks(CStateManager& mgr);
  void CreateToucherIfNecessary(CStateManager& mgr);

  TFrameSignal::slot mPrePhysicsUpdateSlot;
  TFrameSignal::slot mPostPhysicsUpdateSlot;
  TTransformSignal::slot mTransformChangedExternallySlot;
  rstl::auto_ptr< IActorPhysicsPrimitive > mPrimitive;
  TPhysicsObjectId mPhysicsObjectId;
  TCollidedWithSignal mCollidedWithSignal;
  TUpdateSignal mPreUpdateSignal;
  TUpdateSignal mPostUpdateSignal;
  CCollisionMaterial mSurfaceMaterialUnion;
  CCollisionMaterial mSurfaceMaterialIntersection;
  rstl::auto_ptr< IPlatformRiderJumpMomentumOverride > mJumpMomentumOverride;
  bool mTransformChanged; // by somebody else than the physics
};
CHECK_SIZEOF(CActorCollisionGOC, 0x200);
