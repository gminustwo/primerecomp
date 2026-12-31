#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Animation/CPASAnimParmData.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CLine.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationControllerProxy.hpp"
#include "MetroidPrime/CCreatureAnimRemapper.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureConditionUtils.hpp"
#include "MetroidPrime/NCreatureObstruction.hpp"
#include "MetroidPrime/NCreaturePasDefs.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureEvadeBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositioning.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/ICreatureCondition.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrCreatureEvadeBehavior;
class CAnimUserNotify;
class CAnimationControllerGOC;
class CAnimationControllerProxy;
class CChar;
class CCreatureBaseGOC;
class CCreatureMovementGOC;
class CCreaturePositioningGOC;
class CCreatureTargetingGOC;
class CDynamicActorCollisionGOC;
class CEntityGOC;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CPathFindGOC;
class CPhysicsObject;
class CPhysicsState;
class CVector3f;
class IProjectileGOC;
struct SLdrBoolActionPayload;

class CCreatureEvadeBehaviorGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureEvadeBehaviorGOC);

  CCreatureEvadeBehaviorGOC(SGOComponentInfo& info);
  ~CCreatureEvadeBehaviorGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  bool CanEvade() const;
  void OnAction_SetCanEvade(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  enum ECheckUseConditions : int { kCUC_Yes, kCUC_No }; // the values' names are guesses

  typedef rstl::enum_bit_field< NCreaturePasDefs::EEvadeDirection, uchar, NCreaturePasDefs::EEvadeDirection(6) >
      TDirections;

  struct SAnimInfo { // the names of the fields are guesses
    CVector3f mMovement;
    float mDistance;
    uint mKey; // GetEvadeKey
  };

  struct SAnimSetInfo {
    SAnimSetInfo();
    void Configure(const CChar& character, const SLdrCreatureEvadeBehavior& properties,
                   NCreaturePasDefs::EAnimationState state, float scale);

    rstl::vector< SAnimInfo > mAnims;
  };

  struct SEvadeOptions { // the names of the fields are guesses
    ECheckUseConditions mCheckUseConditions;
    TDirections mDirections;
  };

  typedef rstl::vector< rstl::auto_ptr< ICreatureCondition > > TConditions;

  static const TDirections skEvadeAllDirections;

  static const TDirections skEvadeLeftRight;

  static const TDirections skEvadeUp;

  void FreeReservedPosition(CStateManager& mgr); // the game inlines it; the name is a guess

  typedef TFunctorR< const bool > TCanEvadeCallback;
  void AfterThink(CStateManager& mgr, float dt);
  bool SetupRequiredComponents(const CStateManager& mgr);
  void ConnectEntityFunctors(CStateManager& mgr);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  const CAnimationControllerGOC* GetAnimationControllerComponent(const CStateManager& mgr) const;
  void UpdateAfterThinkHandle(const CStateManager& mgr);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool ShouldEvade(CStateManager& mgr, const CFSMProperties& properties) const;
  bool CanEvade(CStateManager& mgr, const CFSMProperties& properties) const;
  void CalculateShouldEvade(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void CalculateEvadeDirection(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void CalculateEvadeDirection(CStateManager& mgr, SEvadeOptions options);
  void CalculateEvadeDirectionLeftRight(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void CalculateEvadeDirectionUp(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void Evade(CStateManager& mgr, EFSMStateMsg msg, const CFSMProperties& properties, float dt);
  void StartMajorEvade(CStateManager& mgr);
  rstl::optional_object< CVector3f > GetEvadeToPosition(CStateManager& mgr, NCreaturePasDefs::EEvadeDirection direction,
                                                        NCreaturePasDefs::EEvadeStrength strength,
                                                        rstl::reserved_vector< CVector3f, 3 >& points);
  bool LookupEvadeAnimInfo(uint key, SAnimInfo& out) const;
  bool CanEvadeInDirection(CStateManager& mgr, NCreaturePasDefs::EEvadeDirection direction,
                           NCreaturePasDefs::EEvadeStrength strength, ECheckUseConditions check);
  const CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  const CCreaturePositioningGOC* GetPositioningComponent(const CStateManager& mgr) const;
  const CPathFindGOC* GetPathfindingComponent(const CStateManager& mgr) const;
  void TrySelectNewEvadeTarget(const CStateManager& mgr);
  void Evade_Internal(CStateManager& mgr, EFSMStateMsg msg);
  const CCreatureTargetingGOC* GetTargetingComponent(const CStateManager& mgr) const;
  void ConnectCanEvade(const TCanEvadeCallback& callback);
  TUniqueId TrySelectEvadeTarget(const CStateManager& mgr) const;
  bool CheckEvadeConditionsForTarget(const CStateManager& mgr, const CEntityGOC& target) const;
  void CacheShouldEvadeId(TUniqueId id);
  const CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const;
  const CCreatureMovementGOC* GetMovementComponent(const CStateManager& mgr) const;
  const CCreatureBaseGOC* GetCreatureBaseComponent(const CStateManager& mgr) const;
  void HandleEnableEvading(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisableEvading(CStateManager& mgr, const CAnimUserNotify& notify);

  inline bool IsInEvade() const { return mEvading; } // the name is a guess
  // The game inlines these; the names are guesses.
  inline NCreaturePasDefs::EEvadeDirection GetEvadeDirection() const { return mEvadeDirection; }
  inline NCreaturePasDefs::EEvadeStrength GetEvadeStrength() const { return mEvadeStrength; }

private:
  TFrameSignal::slot mAfterThinkSlot;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mConditions;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mForwardConditions;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mBackwardConditions;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mLeftConditions;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mRightConditions;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mUpConditions;
  rstl::vector< rstl::auto_ptr< ICreatureCondition > > mDownConditions;
  TUniqueId mAnimationControllerId;
  TUniqueId mPathFindId;
  TUniqueId mPhysicsId;
  TUniqueId mMovementId;
  TUniqueId mTargetingId;
  TUniqueId mPositioningId;
  TUniqueId mCreatureBaseId;
  rstl::vector< TFunctorR< const bool > > mCanEvade;
  SAnimSetInfo mAnimSet;
  TUniqueId mLastEvadeTargetId;
  TUniqueId mEvadeTargetId;
  NCreaturePasDefs::EEvadeDirection mEvadeDirection;
  NCreaturePasDefs::EEvadeDirection mLastEvadeDirection;
  NCreaturePasDefs::EEvadeStrength mEvadeStrength;
  TUniqueId mShouldEvadeId;
  rstl::optional_object< CVector3f > mReservedPosition;
  int mNumEvades;
  float mNumEvadesTimer;
  float mCooldown;
  bool mEvadeAllowed;
  bool mEvadingEnabled;
  bool mEvading;
};
CHECK_SIZEOF(CCreatureEvadeBehaviorGOC, 0x180);
