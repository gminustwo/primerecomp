#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/CTouchableBaseGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

class CTriggerInhabitantGOC : public CTouchableBaseGOC {
public:
  COMPONENT_CASTS(CTriggerInhabitantGOC);

  CTriggerInhabitantGOC(SGOComponentInfo& info);
  ~CTriggerInhabitantGOC() override;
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
  bool HasFilter(const CDataEnumValue& filter) const override;
  bool HasFilter(const CDataEnumBitField& filters) const override;
  const CTransform4f& GetTouchableObjectTransform() const override;
  const CVector3f& GetTouchableObjectScale() const override;
  void NotifyAction(CStateManager& mgr, const CGameObjectComponent& component, ENotifyAction action,
                    const CDataEnumValue& filter) override;
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableDebugDrawInhabitant(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableDebugDrawInhabitant(CStateManager& mgr, const CScriptMsg& msg);

  void TransformChanged(const CEntityGOC& entity);

  void InitializeShapesList(const CStateManager& mgr);
  void SetPrimitiveShapeList(const TPrimitiveShapeList& shapes);

private:
  inline void UpdateTouchBounds() const;

  TSignalR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& > mTouched;
  TTransformSignal::slot mTransformChangedSlot;
  TPrimitiveShapeList mShapes;
  mutable CAABox mTouchBounds;
  bool mHasOwnShapes; // not the ones of its properties
  mutable bool mTouchBoundsOutdated;
};
CHECK_SIZEOF(CTriggerInhabitantGOC, 0x240);
