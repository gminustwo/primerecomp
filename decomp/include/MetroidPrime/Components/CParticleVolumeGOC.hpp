#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/IPrimitiveShape.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCapsuleShapeData.hpp"
#include "rstl/intrusive_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CParticleVolumeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CParticleVolumeGOC);

  CParticleVolumeGOC(SGOComponentInfo& info);
  ~CParticleVolumeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Clear(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Start(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndStart(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void TransformChanged(const CEntityGOC& entity);
  NScriptMsg::EScriptAction GetResetAndStartAction();
  NScriptMsg::EScriptAction GetStopAction();
  void BuildShapesFromScriptData();
  void CalculateShapeVolumes();
  void CheckForThinking();
  void CleanUpEffect();
  void SetPrimitiveShapeList(const TPrimitiveShapeList& shapes);
  bool HasEffectAsset() const;
  void SpawnParticlesInVolume(CStateManager& mgr, int count);

private:
  inline bool HasCapsule() const;
  inline bool ShouldThink() const;
  inline bool FindRandomPoint(CRandom16& random, CVector3f& point) const;

  TFrameSignal::slot mThinkSlot;
  TTransformSignal::slot mTransformChangedSlot;
  rstl::single_ptr< CParticleGen > mEffect;
  rstl::intrusive_ptr< CParticleExternalData > mExternalData;
  TPrimitiveShapeList mShapes;
  rstl::vector< float > mVolumes; // the shapes', then the capsule's
  CVector3f mScale;               // that the volumes are for
  rstl::optional_object< CCapsuleShape > mCapsule;
  rstl::ncrc_ptr< CCapsuleShapeData > mCapsuleData;
  bool mEmitting;
  bool mShapesGiven; // by somebody else
  bool mCreated;
  float mTotalVolume;
  float mNumToSpawn;
  float mTimeLeft;
  int mCapsuleIndex;                    // among the volumes, -1 for none
  rstl::optional_object< float > x1a4_; // instead of the property's rate
};
CHECK_SIZEOF(CParticleVolumeGOC, 0x1c0);
