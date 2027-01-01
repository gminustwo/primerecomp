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

class CTouchGOC final : public CTouchableBaseGOC {
public:
  COMPONENT_CASTS(CTouchGOC);

  CTouchGOC(SGOComponentInfo& info);
  ~CTouchGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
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
  bool IsAlwaysToucher() const override;
  bool HasFilter(const CDataEnumValue& filter) const override;
  bool HasFilter(const CDataEnumBitField& filters) const override;
  const CTransform4f& GetTouchableObjectTransform() const override;
  const CVector3f& GetTouchableObjectScale() const override;
  void NotifyAction(CStateManager& mgr, const CGameObjectComponent& component, ENotifyAction action,
                    const CDataEnumValue& filter) override;
  rstl::optional_object< CDamageInfo > GetOptionalDamageInfo() const override;
  float GetIgnoreEntityOnContactTime() const override;
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void TransformChanged(const CEntityGOC& entity);

  void BuildPrimitiveShapeList();
  void CacheTouchBounds(const CStateManager& mgr) const;
  bool UsesOrientedBBox() const;
  CAABox GetLocalBaseTouchBounds() const;
  void SetPrimitiveShapeList(TPrimitiveShapeList&& shapes);
  rstl::single_ptr< ISlot > ConnectNotifyActionCallback(
      const TFunctorR< void, CStateManager&, const CGameObjectComponent&, const ITouchableGOC&, const ENotifyAction >& callback);
  void ConnectGetDamageInfoFunctor(const TFunctorR< const rstl::optional_object< CDamageInfo > >& functor);

private:
  TSignalR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& > mTouched;
  TFunctorR< const rstl::optional_object< CAABox >, const CStateManager& > mOverrideTouchBounds;
  TSignalR< void, CStateManager&, const CGameObjectComponent&, const ITouchableGOC&, const ENotifyAction > mNotifiedAction;
  TFunctorR< const rstl::optional_object< CDamageInfo > > mGetDamageInfo;
  TTransformSignal::slot mTransformChangedSlot;
  TPrimitiveShapeList mShapes;
  CTransform4f mTransform;
  CDataEnumValue mFilter;
  mutable CAABox mTouchBounds;
  bool mTurnsWithEntity;
  mutable bool mTouchBoundsOutdated;
};
CHECK_SIZEOF(CTouchGOC, 0x2c0);
