#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/CTouchableBaseGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NTouchableTriggerUtils.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class COBBox;

namespace NResetObject {
class STeleportOptions;
} // namespace NResetObject

class CTouchableTriggerGOC : public CTouchableBaseGOC {
public:
  struct SInhabitant { // something inside it; the names of the fields are guesses
    NTouchableTriggerUtils::EInhabitantType mType;
    TUniqueId mTouchableId;
    TUniqueId mEntityId;
    union { // the entity's flags
      ushort mFlags;
      struct {
        ushort : 7;
        ushort mIsPlayer : 1;
      };
    };
    float mTime; // since it came in
  };
  CHECK_SIZEOF(SInhabitant, 0x14);

  COMPONENT_CASTS(CTouchableTriggerGOC);

  CTouchableTriggerGOC(SGOComponentInfo& info);
  ~CTouchableTriggerGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void SetBoundingBox(const CAABox& bounds) override;
  CAABox GetTouchBounds(const CStateManager& mgr) const override;
  rstl::optional_object< CAABox > GetOverrideTouchBounds(const CStateManager& mgr) const override;
  const TPrimitiveShapeList& GetPrimitiveShapeList() const override;
  void Touch(CStateManager& mgr, ITouchableGOC& other) override;
  rstl::single_ptr< ISlot >
  ConnectTouchCallback(const TFunctorR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& >& callback) override;
  void ConnectOverrideTouchBoundsFunctor(
      const TFunctorR< const rstl::optional_object< CAABox >, const CStateManager& >& functor) override;
  bool IsTouchable(const CStateManager& mgr, const ITouchableGOC& other) const override;
  bool HasFilter(const CDataEnumValue& filter) const override;
  bool HasFilter(const CDataEnumBitField& filters) const override;
  const CTransform4f& GetTouchableObjectTransform() const override;
  const CVector3f& GetTouchableObjectScale() const override;
  void NotifyAction(CStateManager& mgr, const CGameObjectComponent& component, ENotifyAction action,
                    const CDataEnumValue& filter) override;
  void OnAction_QueryRandomInhabitant(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableDebugDrawTrigger(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableDebugDrawTrigger(CStateManager& mgr, const CScriptMsg& msg);

  bool HasInhabitant(TUniqueId id) const;
  bool HasNoInhabitants() const;
  rstl::single_ptr< ISlot >
  AddObjectAddedCallback(TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& > callback);
  rstl::single_ptr< ISlot >
  AddObjectRemovedCallback(TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& > callback);
  rstl::single_ptr< ISlot > AddObjectIdleCallback(
      TFunctorR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC&, const float > callback);
  rstl::single_ptr< ISlot >
  AddObjectChangedCallback(TFunctorR< void, CStateManager&, const TUniqueId, const TUniqueId > callback);

  // The game inlines it; the name is a guess.
  inline void IgnoreTouches() { mIgnoresTouches = true; }

  void AfterTouch(CStateManager& mgr);
  void BeforeThink(CStateManager& mgr, float dt);
  void TransformChanged(const CEntityGOC& entity);

  void InitializeShapesList(const CStateManager& mgr);
  void DeleteAllObjects(CStateManager& mgr);
  void UpdateInhabitants(CStateManager& mgr, float f);
  void SetOBBBoundingBox(const COBBox& oBBox);
  void SetPrimitiveShapeList(const TPrimitiveShapeList& shapes);
  NTouchableTriggerUtils::EInhabitantType ShouldBeInhabitant(CStateManager& mgr, const ITouchableGOC& other,
                                                             NTouchableTriggerUtils::EInhabitantContext context) const;
  void AddInhabitant(CStateManager& mgr, const ITouchableGOC& iTouchableGOC, NTouchableTriggerUtils::EInhabitantType inhabitantType);
  rstl::single_ptr< ISlot > AddObjectFilter(TFunctorR< NTouchableTriggerUtils::EInhabitantType const, CStateManager const&, ITouchableGOC const&, CDataEnumValue const&, NTouchableTriggerUtils::EInhabitantContext const > functorR);
  rstl::single_ptr< ISlot > AddIsSpecialCaseTouchableCallback(TFunctorR< bool const, CStateManager const&, ITouchableGOC const& > functorR);
  void OnInhabitantTeleport(CStateManager& mgr, const NResetObject::STeleportOptions& teleportOptions);
  void NotifyObjectAdded(CStateManager& mgr, const TUniqueId& uniqueId);
  void NotifyObjectChanged(CStateManager& mgr, TUniqueId id, TUniqueId id2);
  void NotifyObjectIdle(CStateManager& mgr, const TUniqueId& uniqueId, float f);
  void NotifyObjectRemoved(CStateManager& mgr, const TUniqueId& uniqueId);
  inline const rstl::vector< SInhabitant >& GetInhabitants() const { return mInhabitants; } // the name is a guess

private:
  inline const CVector3f& GetScale() const;
  inline void ConnectOnTeleport(CStateManager& mgr, const CEntityGOC& entity);
  inline void DisconnectOnTeleport(CStateManager& mgr, TUniqueId entityId);
  inline rstl::vector< SInhabitant >::iterator FindInhabitant(TUniqueId entityId);
  inline void SetShape(const rstl::ncrc_ptr< IPrimitiveShapeData >& shape);
  inline void UpdateTouchBounds() const;
  inline rstl::vector< SInhabitant >::iterator Erase(CStateManager& mgr, rstl::vector< SInhabitant >::iterator it);

  TFrameSignal::slot mBeforeThinkSlot;
  TStateSignal::slot mAfterTouchSlot;
  TTransformSignal::slot mTransformChangedSlot;
  TPrimitiveShapeList mShapes;
  rstl::vector< SInhabitant > mInhabitants;
  TSignalR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& > mObjectAdded;
  TSignalR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC& > mObjectRemoved;
  TSignalR< void, CStateManager&, const TUniqueId&, CTouchableTriggerGOC&, const float > mObjectIdle;
  TSignalR< void, CStateManager&, const TUniqueId, const TUniqueId > mObjectChanged;
  TSignalR< const NTouchableTriggerUtils::EInhabitantType, const CStateManager&, const ITouchableGOC&,
            const CDataEnumValue&, const NTouchableTriggerUtils::EInhabitantContext >
      mObjectFilter;
  TSignalR< const bool, const CStateManager&, const ITouchableGOC& > mIsSpecialCaseTouchable;
  mutable CAABox mTouchBounds;
  bool mIgnoresTouches;
  bool mHasOwnShapes; // not the ones of its properties
  mutable bool mTouchBoundsOutdated;
};
CHECK_SIZEOF(CTouchableTriggerGOC, 0x380);
