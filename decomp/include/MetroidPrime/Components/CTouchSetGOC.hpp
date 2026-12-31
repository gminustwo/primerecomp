#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/Components/CTouchableBaseGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/TSignal.hpp"
#include "types.h"

class CEntityGOC;
class IPrimitiveShape;
struct SLdrTouchSet;

class CTouchSetGOC final : public CTouchableBaseGOC {
public:
  COMPONENT_CASTS(CTouchSetGOC);

  CTouchSetGOC(SGOComponentInfo& info);
  ~CTouchSetGOC() override;
  EGOComponentType GetComponentType() const override;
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
  const CTransform4f& GetTouchableObjectTransform() const override;
  const CVector3f& GetTouchableObjectScale() const override;
  void NotifyAction(CStateManager& mgr, const CGameObjectComponent& component, ENotifyAction action,
                    const CDataEnumValue& filter) override;
  bool IsIgnoringEntity(TUniqueId id) const override;
  void RemoveFromIgnoreList(TUniqueId id) const override;
  rstl::optional_object< CDamageInfo > GetOptionalDamageInfo() const override;
  float GetIgnoreEntityOnContactTime() const override;
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  static CTouchSetGOC* CreateTouchSet(CStateManager& mgr, CEntityGOC& entity, const SLdrTouchSet& properties);
  void ConnectIsIgnoringEntityFunctor(const TFunctorR< bool const, TUniqueId const >& functorR);
  void ConnectRemoveEntityFromIgnoreListFunctor(const TFunctorR< void, TUniqueId const >& functorR);
  void ConnectGetDamageInfoFunctor(const TFunctorR< rstl::optional_object<CDamageInfo> const >& functorR);
  void ConnectGetIgnoreOtherEntityTimeFunctor(const TFunctorR< float const >& functorR);
  int AddPrimitiveShape(const rstl::ncrc_ptr< IPrimitiveShapeData >& shape); // which one it is now
  void ClearPrimitiveShapes(const CStateManager& mgr);
  void RecalculatePrimitiveShapeBounds(const CStateManager& mgr);
  void MovePrimitiveShape(int index, const CVector3f& center, float scale, const IPrimitiveShape& shape);

private:
  TPrimitiveShapeList mShapes;
  TSignalR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& > mTouched;
  TFunctorR< const bool, const TUniqueId > mIsIgnoringEntity;
  TFunctorR< void, const TUniqueId > mRemoveEntityFromIgnoreList;
  TFunctorR< const rstl::optional_object< CDamageInfo > > mGetDamageInfo;
  TFunctorR< const float > mGetIgnoreOtherEntityTime;
  CAABox mTouchBounds;
};
CHECK_SIZEOF(CTouchSetGOC, 0x240);
