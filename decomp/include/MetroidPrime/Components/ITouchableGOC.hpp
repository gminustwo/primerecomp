#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CDamageInfo.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CDataEnumBitField;
class CDataEnumValue;
class CTransform4f;
class ISlot;
template < typename Ret, typename... Args >
class TFunctorR;

class ITouchableGOC : public CGameObjectComponent {
public:
  enum ENotifyAction : int;

  inline ITouchableGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  ~ITouchableGOC() override;
  EComponentInterfaceType GetInterfaceType() const override;

  virtual void SetBoundingBox(const CAABox& bounds) = 0;
  virtual CAABox GetTouchBounds(const CStateManager& mgr) const = 0;
  virtual rstl::optional_object< CAABox > GetOverrideTouchBounds(const CStateManager& mgr) const = 0;
  virtual const TPrimitiveShapeList& GetPrimitiveShapeList() const = 0;
  virtual void Touch(CStateManager& mgr, ITouchableGOC& other) = 0;
  virtual rstl::single_ptr< ISlot >
  ConnectTouchCallback(const TFunctorR< void, CStateManager&, ITouchableGOC&, ITouchableGOC& >& callback) = 0;
  virtual void ConnectOverrideTouchBoundsFunctor(
      const TFunctorR< const rstl::optional_object< CAABox >, const CStateManager& >& functor) = 0;
  virtual const CDataEnumBitField& GetSelfTouchTags() const = 0;
  virtual CDataEnumBitField& SelfTouchTags() = 0;
  virtual const CDataEnumBitField& GetTouchedByTagsOnOther() const = 0;
  virtual CDataEnumBitField& TouchedByTagsOnOther() = 0;
  virtual bool IsTouchable(const CStateManager& mgr, const ITouchableGOC& other) const = 0;
  virtual bool IsAlwaysToucher() const = 0;
  virtual bool HasFilter(const CDataEnumValue& filter) const = 0;
  virtual bool HasFilter(const CDataEnumBitField& filters) const = 0;
  virtual const CTransform4f& GetTouchableObjectTransform() const = 0;
  virtual const CVector3f& GetTouchableObjectScale() const = 0;
  virtual void NotifyAction(CStateManager& mgr, const CGameObjectComponent& component, ENotifyAction action,
                            const CDataEnumValue& filter) = 0;
  virtual bool IsIgnoringEntity(TUniqueId id) const = 0;
  virtual void RemoveFromIgnoreList(TUniqueId id) const = 0;
  virtual rstl::optional_object< CDamageInfo > GetOptionalDamageInfo() const = 0;
  virtual float GetIgnoreEntityOnContactTime() const = 0;

  // The lists of the objects name it, and the name is the game's.
  rstl::intrusive_list_hook< ITouchableGOC, 0, true > mLinkTouchableObject;
};
