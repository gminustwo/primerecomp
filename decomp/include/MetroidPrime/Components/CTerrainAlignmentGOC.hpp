#pragma once

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/CAudioSamplerProxyGOC.hpp"
#include "MetroidPrime/CProceduralAnimationInfo.hpp"
#include "MetroidPrime/CTerrainAlignment.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NActorMovement.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CCreatureMovementGOC;
class CDynamicActorCollisionGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class ICollisionFilter;

class CTerrainAlignmentGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CTerrainAlignmentGOC);

  CTerrainAlignmentGOC(SGOComponentInfo& info);
  ~CTerrainAlignmentGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetIsTerrainAlignmentActive(bool active);
  void SetAlignmentMode(CTerrainAlignment::EAlignmentMode mode);
  void ResetSearchUpOffset();
  void ResetGroundRotationSpeed();
  // The object to the ground at once.
  void SnapToPlane(CStateManager& mgr);
  bool LastTouchedGroundMaterialHasBehavior(NCollisionMaterial::ECollisionBehavior behavior) const;

  // The game inlines these; the names are guesses.
  inline const CTerrainAlignment* GetAlignment() const { return mAlignment.get(); }
  inline CTerrainAlignment* Alignment() { return mAlignment.get(); }
  inline void Set88(bool value) { x88_ = value; }

private:
  bool CacheRequiredComponents();
  void CreateTerrainAlignment();
  void ConnectEntityFunctors(CStateManager& mgr);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void PostPhysicsUpdate(CStateManager& mgr, CDynamicActorCollisionGOC& collision, const float dt);
  const CProceduralAnimationInfo UpdateProceduralAnimation(CStateManager& mgr, const float dt);
  void MovementContextChanged(CStateManager& mgr, CCreatureMovementGOC& movement, NActorMovement::EContext context);
  void Update(CStateManager& mgr, float dt);
  CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  CTransform4f GetTerrainAlignedTransform(const CStateManager& mgr) const;
  void SetCharacterTerrainAlignmentRotation(CStateManager& mgr, const CQuaternion rotation);

  void TerrainEnableNeighborInfluences(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void TerrainDisableNeighborInfluences(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void TerrainSetSearchOffsetUp(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void TerrainResetSearchOffsetUp(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void TerrainSetGroundRotationSpeed(CStateManager& mgr, const CFSMProperties& properties, const float dt);
  void TerrainResetGroundRotationSpeed(CStateManager& mgr, const CFSMProperties& properties, const float dt);

  // The names are guesses.
  inline void MakeOrDropAlignment(bool active);
  inline void SetSpeeds(CTerrainAlignment::EAlignmentMode mode);
  inline void ConnectPostUpdate(CStateManager& mgr);

  rstl::single_ptr< ISlot > mPostUpdateSlot;
  TUniqueId mPhysicsId;
  TUniqueId mAnimationControllerId;
  rstl::single_ptr< CTerrainAlignment > mAlignment;
  rstl::rc_ptr< ICollisionFilter > mFilter;
  CQuaternion mRotation; // the character's on its object
  rstl::optional_object< CVector3f > x78_;
  bool x88_; // whether it follows the ground
  char x89_[0x37];
};
CHECK_SIZEOF(CTerrainAlignmentGOC, 0xc0);
