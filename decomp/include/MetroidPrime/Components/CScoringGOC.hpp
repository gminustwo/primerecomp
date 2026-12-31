#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFrustumPlanes;
class CScorableTargetGOC;
class ICollisionFilter;

// Rates the scorable targets near an object, so that aiming can choose one. The lowest score is the best.
class CScoringGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CScoringGOC);

  // What it says about a target. The names of the fields are guesses.
  struct CScoringData {
    CScoringData(const CDataEnumValue& type, const CDataEnumBitField& factions, TUniqueId component, TUniqueId entity,
                 const CVector3f& position, float score, float radius);

    CDataEnumValue mType;
    CDataEnumBitField mFactions;
    TUniqueId mComponentId;
    TUniqueId mEntityId;
    CVector3f mPosition;
    float mScore;
    float mRadius;
  };
  CHECK_SIZEOF(CScoringData, 0x90);
  typedef rstl::vector< CScoringData > TScores; // the name is a guess
  // How much further away a target of a type may be.
  typedef TFunctorR< const float, const CStateManager&, const CDataEnumValue& > TRadiusBonus;

  CScoringGOC(SGOComponentInfo& info);
  ~CScoringGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void ConnectTargetableRadiusMaxBonus(const TRadiusBonus& functor);
  // The types say what counts. all gets every target, valid those that can be chosen, and others those that only
  // miss an angle or a distance.
  void Score(CStateManager& mgr, const CDataEnumBitField& types, TScores& valid, TScores& others, TScores& all) const;
  void Score(CStateManager& mgr, const rstl::vector< CDataEnumValue >& types, TScores& valid, TScores& others,
             TScores& all) const;
  CTransform4f GetScoringTransform(const CStateManager& mgr) const;
  float GetMotionPredictionTime() const;

private:
  void InitializeShapesList();
  void InitializeScoringJointIndex(CStateManager& mgr);
  float GetTargetableRadiusMaxContextBonus(const CStateManager& mgr, const CDataEnumValue& type) const;
  CTransform4f GetBaseScoringTransform(const CStateManager& mgr) const;
  bool IsTargetPositionVisible(const CStateManager& mgr, const CScorableTargetGOC& target, CVector3f from, CVector3f to,
                               TPhysicsObjectId ignored) const;
  bool IsScorableShapeValid(const CStateManager& mgr, const CScorableTargetGOC* target, const CTransform4f& xf,
                            const CTransform4f& targetXf, const CVector3f& position) const;
  void GatherTargetsInBounds(CStateManager& mgr, rstl::growable_reserved_vector< TUniqueId, 128 >& out) const;
  CFrustumPlanes BuildScoringFrustum(const CTransform4f& xf) const;

  TPrimitiveShapeList mShapes;
  int mJointIndex;
  rstl::rc_ptr< ICollisionFilter > mLineOfSightFilter;
  rstl::vector< TRadiusBonus > mRadiusBonuses;
  // Take the place of the object's own transform and the property. The names are guesses.
  rstl::optional_object< CTransform4f > mTransformOverride;
  rstl::optional_object< float > mMotionPredictionTimeOverride;
};
CHECK_SIZEOF(CScoringGOC, 0x100);
