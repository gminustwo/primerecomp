#pragma once

#include "rstl/auto_ptr.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRender.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CChar;
class IRenderMethod;
class CAnimScriptNotify;

struct SLdrIntActionPayload;
struct SLdrRenderVertexAnimatedModelPlayAnimPayload;
struct SLdrRenderVertexAnimatedModelSetAnimPhasePayload;

namespace NVertAnimUtil {

class CVertAnimUserNotify;

} // namespace NVertAnimUtil

// Draws an object, in the way that its properties choose, and moves what is animated.
class CRenderGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CRenderGOC);

  CRenderGOC(SGOComponentInfo& info);
  ~CRenderGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void Create(CStateManager& mgr, const SCreateInfo& info) override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_ResetVertAnim(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableAnimState2(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisplayModel01(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableAnimState1(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisplayModel04(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableAnimState4(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_AllowRender(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_PreviousModel(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisplayModel00(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisplayModel08(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_CloseOcclusionGate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableAnimState0(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisallowRender(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OpenOcclusionGate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisplayModel07(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableAnimState1(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableAnimState4(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisplayModel03(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableAnimState3(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableAnimState0(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisplayModel02(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisableAnimState2(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisplayModel06(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisplayModel09(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableAnimState3(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopVertAnim(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DisplayModel05(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NextModel(CStateManager& mgr, const CScriptMsg& msg);

  void AnimationThink_CRenderMethodAnim(CStateManager& mgr, float dt);
  void UpdateRenderState(const CStateManager& mgr);

  // The game inlines it; the name is a guess.
  CChar* Character();
  const CChar* GetCharacter() const;
  void SetupCharacterMaterialsUsingRayCast(const CStateManager& mgr, float dt);
  inline const IRenderMethod* GetRenderMethod() const { return mRenderMethod.get(); }
  inline IRenderMethod* RenderMethod() { return mRenderMethod.get(); }
  inline CModelLightingData GetModelLighting() const {
    return NLightLoaders::build_model_lighting_data(Properties< SLdrRender >().mModelLightingData);
  }
  void OnAction_DisplayModelByIndex(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_EnableAnimState(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_DisableAnimState(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_PlayVertAnim(CStateManager& mgr, const CScriptMsg& msg,
                             const SLdrRenderVertexAnimatedModelPlayAnimPayload& payload);
  void OnAction_QueueVertAnim(CStateManager& mgr, const CScriptMsg& msg,
                              const SLdrRenderVertexAnimatedModelPlayAnimPayload& payload);
  void OnAction_SetVertAnimPhase(CStateManager& mgr, const CScriptMsg& msg,
                                 const SLdrRenderVertexAnimatedModelSetAnimPhasePayload& payload);
  void AnimationThink_CRenderVertexAnimatedModel(CStateManager& mgr, float dt);
  void OnVertAnimEvent(CStateManager& mgr, const NVertAnimUtil::CVertAnimUserNotify& notify, const TUniqueId id);
  void OnScriptEvent(CStateManager& mgr, const CAnimScriptNotify& notify);

private:
  void UpdateHandleActivation();
  void RebuildRenderMethod(CStateManager& mgr, bool active);
  void AdjustModelIndex(int by);
  void SetModelIndex(uint index);
  void SetAnimState(uint state, bool on);
  void SetOcclusionGateState(CStateManager& mgr, bool open);
  inline void SetPropertiesOnRenderMethod();

  TFrameSignal::slot mAnimationThinkSlot;
  TRenderStateSignal::slot mUpdateRenderStateSlot;
  rstl::auto_ptr< IRenderMethod > mRenderMethod;
  rstl::single_ptr< ISlot > mScriptEventSlot;
  rstl::single_ptr< ISlot > mVertAnimEventSlot;
};
CHECK_SIZEOF(CRenderGOC, 0x100);
