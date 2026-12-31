#pragma once

#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeProxy.hpp"
#include "MetroidPrime/TGOCBaseSignal.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodBase.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CStringHashedCase;

// What those with an animated character have in common.
class CRenderMethodAnim : public CRenderMethodBase {
public:
  CRenderMethodAnim(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRenderMethodAnim() override;
  void EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                    const SLdrModelLightingData& lighting) override;
  void Shutdown(CStateManager& mgr, CGameObjectComponent& component) override;
  void SetActive(bool active) override;
  void SetColorEffect(EColorEffect effect, const CColor4f& color) override;
  CChar* Character() override;
  const CChar* GetCharacter() const override;
  void SetDepthBias(float bias) override;
  float GetScriptDataDepthBias() const override;
  bool SetAnimUvPhase(float phase) override;
  bool SetAnimUvRate(float rate) override;
  float GetCachedAnimUvPhase() const override;
  float GetCachedAnimUvRate() const override;
  CRenderMethodAnim* AsRenderAnimated() override;
  const CRenderMethodAnim* GetAsRenderAnimated() const override;
  virtual void AnimationThink(CStateManager& mgr, float dt) = 0;
  virtual bool SetScriptedAnimState(uint state, bool on);
  virtual void InitializeAnimationStates() = 0;
  virtual float GetScriptedPlaybackRate() const;
  virtual const rstl::string& GetScriptedParamDatabaseName(int database) const = 0;
  virtual bool UseAlternateParameterDatabase(const CStringHashedCase& name);

  // Whether it has any effects.
  bool InitEffects(CStateManager& mgr, CGameObjectComponent& component);
  void UpdateEffectsState(const CStateManager& mgr, float dt);
  bool InitActorInfoProxy(CStateManager& mgr, CGameObjectComponent& component);
  // Called for the events of its animations, as long as the result lives. Null without such events.
  rstl::single_ptr< ISlot > ConnectUserEvent(const TFunctorR< void, CStateManager&, const CAnimUserNotify& >& callback);
  rstl::single_ptr< ISlot >
  ConnectScriptEvent(const TFunctorR< void, CStateManager&, const CAnimScriptNotify& >& callback);
  const char* GetModelName() const;
  CSkinnedModelSceneNodeProxy* SelectedModelProxy();
  const CSkinnedModelSceneNodeProxy* GetSelectedModelProxy() const;
  rstl::ncrc_ptr< CChar > TakeCharacterPtr();
  void BuildAnimUvCommands();
  void ClearAnimUvCommands();

protected:
  static void OnUserEvent(void* self, const CAnimUserNotify& notify);
  static void OnScriptEvent(void* self, const CAnimScriptNotify& notify);

  rstl::ncrc_ptr< CChar > mCharacter;
  rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvRateCommand > mAnimUvRate;
  rstl::weak_ptr< NModelAnimUvDataSourceInstanceCommands::CSetAnimUvPhaseCommand > mAnimUvPhase;
  CSkinnedModelSceneNodeProxy::TDataSourceDirtyFlags mAnimUvRateFlag;
  CSkinnedModelSceneNodeProxy::TDataSourceDirtyFlags mAnimUvPhaseFlag;
  rstl::single_ptr< TSignalR< void, CStateManager&, const CAnimUserNotify& > > mUserSignal;
  rstl::single_ptr< TSignalR< void, CStateManager&, const CAnimScriptNotify& > > mScriptSignal;
  CGOCSlot mEffectsSlot;
  rstl::reserved_vector< int, 10 > mAnimationStates; // -1: the character doesn't have it
  TUniqueId mPhysics;
  bool mEffectsPaused;
  bool mShutDown;
  bool mUseMovement;
  bool mParticleEvents;
  bool mAudioEvents;
};
CHECK_SIZEOF(CRenderMethodAnim, 0x200);
