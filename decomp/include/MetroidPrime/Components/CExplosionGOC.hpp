#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NEffectUtils.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

struct SLdrExplosionData;
class CTransform4f;
class CVector3f;

// An effect with a sound that goes when both are over.
class CExplosionGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CExplosionGOC);

  CExplosionGOC(SGOComponentInfo& info, const rstl::optional_object< CModelLightingData >& lighting =
                                            rstl::optional_object< CModelLightingData >());
  ~CExplosionGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  static TUniqueId CreateExplosion(CStateManager& mgr, TUniqueId creator, TAreaId area, const CTransform4f& xf,
                                   const CVector3f& scale, const SLdrExplosionData& data,
                                   const rstl::optional_object< CModelLightingData >& lighting, TUniqueId a);
  void SetParticleExternalParameter(uint index, float value);
  void SetParticleExternalVector3f(uint index, const CVector3f& value);
  void SetParticleEmission(bool emit);
  void AddDrawParentId(TUniqueId id);
  void SetRenderPush(float push);
  void EnableParticleSystem(bool enable);
  void StopSound();

private:
  void OnCinematicStart(CStateManager& mgr);
  void Think(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);
  void CheckForFinishedExplosion(CStateManager& mgr);

  TStateSignal::slot mCinematicStartSlot;
  TFrameSignal::slot mThinkSlot;
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::optional_object< CModelLightingData > mLighting;
  TUniqueId mCreatorId;
  NEffectUtils::SExternalDataHelper mExternalData;
  rstl::single_ptr< CParticleGen > mEffect;
  CAudioHandle mSound;
  float mEffectTime; // not given to the effect yet
  float mTime;
  float mLifetime;
  bool mEndsWithEffect; // not with the sound
};
CHECK_SIZEOF(CExplosionGOC, 0x180);
