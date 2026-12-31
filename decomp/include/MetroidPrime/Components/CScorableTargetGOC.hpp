#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NComponentSpatialLookup.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrDataEnumValueActionPayload;
struct SLdrRealActionPayload;

// Each unit that looks for scorable targets has one of its own. The name is a guess.
static const CGuid skScorableTargetLookup("741d0d2b-2fd9-4a45-90eb-1c96deec41ce");

// Something that aiming and cameras may choose as their target.
class CScorableTargetGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CScorableTargetGOC);

  CScorableTargetGOC(SGOComponentInfo& info);
  ~CScorableTargetGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_OverrideScoreMultiplier(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_ClearScoreMultiplierOverride(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OverrideScoreBonus(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_ClearScoreBonusOverride(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OverrideScorableType(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void OverrideShapesList(CStateManager& mgr, rstl::ncrc_ptr< TPrimitiveShapeList >& shapes);
  void ConnectGetScorableTypeFunctor(
      const TFunctorR< const CDataEnumValue&, const CStateManager& >& functor);

  CVector3f GetScorablePosition(const CStateManager& mgr, int index = -1) const;
  CVector3f GetScorablePositionWithMotionPrediction(const CStateManager& mgr, float dt,
                                                    int index = -1) const;
  const CDataEnumValue& GetScorableType(const CStateManager& mgr) const;
  float GetScoreMultiplier() const;
  float GetScoreBonus() const;
  float GetPhysicalRadius(const CStateManager& mgr) const;
  float GetTargetableRadiusMax(const CStateManager& mgr) const;
  float GetTargetableRadiusMin(const CStateManager& mgr) const;
  float GetViewerMaxLateralAngle(const CStateManager& mgr) const;
  float GetViewerMaxVerticalAngle(const CStateManager& mgr) const;
  float GetTargetMaxLateralAngle(const CStateManager& mgr) const;
  float GetTargetMaxVerticalAngle(const CStateManager& mgr) const;
  float GetMaxAngleToSwitch(const CStateManager& mgr) const;
  bool GetCheckLineOfSight(const CStateManager& mgr) const;
  // Whether the object doesn't count as being in the way.
  bool GetIgnoringEntityForLineOfSight(const CStateManager& mgr, TUniqueId id) const;

  inline rstl::ncrc_ptr< TPrimitiveShapeList > GetShapes() const { return mShapes; }
  // Where the shapes are: at the scorable position, with the object's scale. The name is a guess.
  inline CTransform4f GetShapesTransform(const CStateManager& mgr) const {
    const CEntityGOC* entity = EntityGOC();
    const CVector3f position = GetScorablePosition(mgr);
    const CEntityGOC::SPlacement& placement = entity->Placement();
    const CTransform4f& xf = placement.mTransform;
    return CTransform4f::FromColumns(xf.GetColumn(0) * placement.mScale.GetX(),
                                     xf.GetColumn(1) * placement.mScale.GetY(),
                                     xf.GetColumn(2) * placement.mScale.GetZ(),
                                     xf.GetTranslation() + (position - placement.mTranslation));
  }

private:
  void InitializeShapesList(const CStateManager& mgr);
  void AddToSpatialLookup(CStateManager& mgr);
  void RemoveFromSpatialLookup();

  TFrameSignal::slot mThinkSlot;
  rstl::ncrc_ptr< TPrimitiveShapeList > mShapes;
  rstl::optional_object< NComponentSpatialLookup::CComponentHandle > mLookupHandle;
  CTransform4f mLookupTransform;
  CDataEnumValue mScorableTypeOverride;
  rstl::optional_object< float > mScoreMultiplierOverride;
  rstl::optional_object< float > mScoreBonusOverride;
  TFunctorR< const CDataEnumValue&, const CStateManager& > mGetScorableType;
  bool mShapesOverridden;
};
CHECK_SIZEOF(CScorableTargetGOC, 0x140);
