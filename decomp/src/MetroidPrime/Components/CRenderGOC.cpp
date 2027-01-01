#include "MetroidPrime/Components/CRenderGOC.hpp"

#include "Collision/CExcludeCollisionFilter.hpp"
#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Graphics/NVertAnimUtil.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameOcclusionManager.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderVertexAnimatedModelPlayAnimPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderVertexAnimatedModelSetAnimPhasePayload.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderAnimatedModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderMethodAnim.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderStaticModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderStaticModelArray.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderVertexAnimatedModel.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_VertAnimStopped = {0x58095737};
static const NScriptMsg::EScriptEvent skSE_VertAnimLooped = {0x51f6d196};
static const NScriptMsg::EScriptEvent skSE_ScriptEvent0 = {0x6c812bef};
static const NScriptMsg::EScriptEvent skSE_ScriptEvent1 = {0x940ed8b};
static const NScriptMsg::EScriptEvent skSE_ScriptEvent2 = {0x797808ca};
static const uint skStaticModelType = 0x13f5701a;
static const uint skStaticModelArrayType = 0x26be03fa;

static inline const NScriptMsg::EScriptEvent& EventOf(uint type) {
  switch (type) {
  case 0:
    return skSE_ScriptEvent0;
  case 1:
    return skSE_ScriptEvent1;
  case 2:
    return skSE_ScriptEvent2;
  default:
    return NScriptMsg::skNoEvent;
  }
}

static inline CRenderStaticModelArray* AsStaticModelArray(IRenderMethod* method) {
  return method != nullptr && method->GetTypedefInterfaceType() == ETypedefInterfaceType(skStaticModelArrayType)
             ? static_cast< CRenderStaticModelArray* >(method)
             : nullptr;
}

COMPONENT_CASTS_SOURCE(CRenderGOC, 0xdf31ec16)

COMPONENT_TYPE_SOURCE(CRenderGOC, 0xdf31ec16)

COMPONENT_INTERFACE_SOURCE(CRenderGOC, 0xdf31ec16)

CRenderGOC::CRenderGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAnimationThinkSlot(*this, &CRenderGOC::AnimationThink_CRenderMethodAnim)
, mUpdateRenderStateSlot(*this, &CRenderGOC::UpdateRenderState)
, mRenderMethod(IRenderMethod::BuildFromScriptData(InterfaceOf< SLdrIRenderMethod >(Properties< SLdrRender >().x8_))) {}

CRenderGOC::~CRenderGOC() {}

void CRenderGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1067c656:
    OnAction_CloseOcclusionGate(mgr, msg);
    break;
  case 0x10bba480:
    OnAction_ResetVertAnim(mgr, msg);
    break;
  case 0x1b950c93:
    OnAction_QueueVertAnim(mgr, msg, PayloadOf< SLdrRenderVertexAnimatedModelPlayAnimPayload >(msg));
    break;
  case 0x1bb072ae:
    OnAction_DisplayModel02(mgr, msg);
    break;
  case 0x1e2e1513:
    OnAction_DisableAnimState0(mgr, msg);
    break;
  case 0x2b7a2405:
    OnAction_DisplayModel00(mgr, msg);
    break;
  case 0x2ff9001a:
    OnAction_DisplayModel03(mgr, msg);
    break;
  case 0x3ac967b6:
    OnAction_DisplayModel01(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x4fa2806c:
    OnAction_EnableAnimState4(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x79892c8f:
    OnAction_SetVertAnimPhase(mgr, msg, PayloadOf< SLdrRenderVertexAnimatedModelSetAnimPhasePayload >(msg));
    break;
  case 0x79f739e3:
    OnAction_NextModel(mgr, msg);
    break;
  case 0x81c2666f:
    OnAction_OpenOcclusionGate(mgr, msg);
    break;
  case 0x84886d30:
    OnAction_DisplayModel07(mgr, msg);
    break;
  case 0x8845df59:
    OnAction_DisplayModel04(mgr, msg);
    break;
  case 0x8b59c859:
    OnAction_EnableAnimState2(mgr, msg);
    break;
  case 0x91c92dc7:
    OnAction_DisplayModel05(mgr, msg);
    break;
  case 0x92276861:
    OnAction_DisableAnimState2(mgr, msg);
    break;
  case 0x92c151e1:
    OnAction_EnableAnimState1(mgr, msg);
    break;
  case 0x934fafc4:
    OnAction_DisableAnimState1(mgr, msg);
    break;
  case 0x9969fc90:
    OnAction_DisplayModel08(mgr, msg);
    break;
  case 0x9c1bee73:
    OnAction_AllowRender(mgr, msg);
    break;
  case 0x9f13023f:
    OnAction_PreviousModel(mgr, msg);
    break;
  case 0xa03b63e2:
    OnAction_DisplayModel06(mgr, msg);
    break;
  case 0xaf1704f8:
    OnAction_EnableAnimState0(mgr, msg);
    break;
  case 0xb26abd44:
    OnAction_DisallowRender(mgr, msg);
    break;
  case 0xba0ea94b:
    OnAction_EnableAnimState3(mgr, msg);
    break;
  case 0xc449a383:
    OnAction_DisableAnimState3(mgr, msg);
    break;
  case 0xc466a2b8:
    OnAction_DisableAnimState4(mgr, msg);
    break;
  case 0xc7077694:
    OnAction_DisplayModel09(mgr, msg);
    break;
  case 0xc906dc9b:
    OnAction_DisplayModelByIndex(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xcbe75bde:
    OnAction_PlayVertAnim(mgr, msg, PayloadOf< SLdrRenderVertexAnimatedModelPlayAnimPayload >(msg));
    break;
  case 0xef9af5db:
    OnAction_StopVertAnim(mgr, msg);
    break;
  case 0xf474660f:
    OnAction_DisableAnimState(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xf901ea7f:
    OnAction_EnableAnimState(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  }
}

void CRenderGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.Disconnect();
  mAnimationThinkSlot.Disconnect();
  if (mRenderMethod.get() != nullptr) {
    mRenderMethod->Shutdown(mgr, *this);
  }
  mRenderMethod = rstl::auto_ptr< IRenderMethod >();
  mScriptEventSlot.reset();
  mVertAnimEventSlot.reset();
}

void CRenderGOC::OnAction_PreviousModel(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustModelIndex(-1);
}

void CRenderGOC::OnAction_NextModel(CStateManager& mgr, const CScriptMsg& msg) {
  AdjustModelIndex(1);
}

void CRenderGOC::OnAction_DisplayModelByIndex(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrIntActionPayload& payload) {
  SetModelIndex(payload.x8_);
}

void CRenderGOC::OnAction_DisplayModel00(CStateManager& mgr, const CScriptMsg& msg) {
  SetModelIndex(0);
}

void CRenderGOC::OnAction_DisplayModel01(CStateManager& mgr, const CScriptMsg& msg) {
  SetModelIndex(1);
}

void CRenderGOC::OnAction_DisplayModel02(CStateManager& mgr, const CScriptMsg& msg) {
  SetModelIndex(2);
}

void CRenderGOC::OnAction_DisplayModel03(CStateManager& mgr, const CScriptMsg& msg) {
  SetModelIndex(3);
}

void CRenderGOC::OnAction_DisplayModel04(CStateManager& mgr, const CScriptMsg& msg) {
  SetModelIndex(4);
}

void CRenderGOC::OnAction_DisplayModel05(CStateManager& mgr, const CScriptMsg& msg) {
  SetModelIndex(5);
}

void CRenderGOC::OnAction_DisplayModel06(CStateManager& mgr, const CScriptMsg& msg) {
  SetModelIndex(6);
}

void CRenderGOC::OnAction_DisplayModel07(CStateManager& mgr, const CScriptMsg& msg) {
  SetModelIndex(7);
}

void CRenderGOC::OnAction_DisplayModel08(CStateManager& mgr, const CScriptMsg& msg) {
  SetModelIndex(8);
}

void CRenderGOC::OnAction_DisplayModel09(CStateManager& mgr, const CScriptMsg& msg) {
  SetModelIndex(9);
}

void CRenderGOC::OnAction_EnableAnimState0(CStateManager& mgr, const CScriptMsg& msg) {
  SetAnimState(0, true);
}

void CRenderGOC::OnAction_EnableAnimState1(CStateManager& mgr, const CScriptMsg& msg) {
  SetAnimState(1, true);
}

void CRenderGOC::OnAction_EnableAnimState2(CStateManager& mgr, const CScriptMsg& msg) {
  SetAnimState(2, true);
}

void CRenderGOC::OnAction_EnableAnimState3(CStateManager& mgr, const CScriptMsg& msg) {
  SetAnimState(3, true);
}

void CRenderGOC::OnAction_EnableAnimState4(CStateManager& mgr, const CScriptMsg& msg) {
  SetAnimState(4, true);
}

void CRenderGOC::OnAction_DisableAnimState0(CStateManager& mgr, const CScriptMsg& msg) {
  SetAnimState(0, false);
}

void CRenderGOC::OnAction_DisableAnimState1(CStateManager& mgr, const CScriptMsg& msg) {
  SetAnimState(1, false);
}

void CRenderGOC::OnAction_DisableAnimState2(CStateManager& mgr, const CScriptMsg& msg) {
  SetAnimState(2, false);
}

void CRenderGOC::OnAction_DisableAnimState3(CStateManager& mgr, const CScriptMsg& msg) {
  SetAnimState(3, false);
}

void CRenderGOC::OnAction_DisableAnimState4(CStateManager& mgr, const CScriptMsg& msg) {
  SetAnimState(4, false);
}

void CRenderGOC::OnAction_EnableAnimState(CStateManager& mgr, const CScriptMsg& msg,
                                          const SLdrIntActionPayload& payload) {
  SetAnimState(payload.x8_, true);
}

void CRenderGOC::OnAction_DisableAnimState(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrIntActionPayload& payload) {
  SetAnimState(payload.x8_, false);
}

void CRenderGOC::OnAction_OpenOcclusionGate(CStateManager& mgr, const CScriptMsg& msg) {
  SetOcclusionGateState(mgr, true);
}

void CRenderGOC::OnAction_CloseOcclusionGate(CStateManager& mgr, const CScriptMsg& msg) {
  SetOcclusionGateState(mgr, false);
}

void CRenderGOC::OnAction_AllowRender(CStateManager& mgr, const CScriptMsg& msg) {
  if (mRenderMethod.get() != nullptr) {
    mRenderMethod->SetShouldRender(true);
  }
}

void CRenderGOC::OnAction_DisallowRender(CStateManager& mgr, const CScriptMsg& msg) {
  if (mRenderMethod.get() != nullptr) {
    mRenderMethod->SetShouldRender(false);
  }
}

void CRenderGOC::OnAction_PlayVertAnim(CStateManager& mgr, const CScriptMsg& msg,
                                       const SLdrRenderVertexAnimatedModelPlayAnimPayload& payload) {
  if (mRenderMethod.get() != nullptr) {
    if (CRenderVertexAnimatedModel* const model = mRenderMethod->AsRenderVertexAnimatedModel()) {
      model->PlayVertAnimByName(payload.x8_, payload.x30_,
                                NGameVertexAnimation::EPlayDirection(payload.mVertexAnimationPlayDirection),
                                NGameVertexAnimation::EPlayWrapMode(payload.mVertexAnimationPlayWrapMode), payload.x28_,
                                AsReal(payload.x2c_));
    }
  }
}

void CRenderGOC::OnAction_QueueVertAnim(CStateManager& mgr, const CScriptMsg& msg,
                                        const SLdrRenderVertexAnimatedModelPlayAnimPayload& payload) {
  if (mRenderMethod.get() != nullptr) {
    if (CRenderVertexAnimatedModel* const model = mRenderMethod->AsRenderVertexAnimatedModel()) {
      model->QueueVertAnimByName(payload.x8_, 0, payload.x30_,
                                 NGameVertexAnimation::EPlayDirection(payload.mVertexAnimationPlayDirection),
                                 NGameVertexAnimation::EPlayWrapMode(payload.mVertexAnimationPlayWrapMode),
                                 payload.x28_, AsReal(payload.x2c_));
    }
  }
}

void CRenderGOC::OnAction_SetVertAnimPhase(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrRenderVertexAnimatedModelSetAnimPhasePayload& payload) {
  if (mRenderMethod.get() != nullptr) {
    if (CRenderVertexAnimatedModel* const model = mRenderMethod->AsRenderVertexAnimatedModel()) {
      model->SetVertAnimPhaseByName(
          payload.x8_, payload.x2c_, NGameVertexAnimation::EPlayDirection(payload.mVertexAnimationPlayDirection),
          NGameVertexAnimation::EPlayWrapMode(payload.mVertexAnimationPlayWrapMode), AsReal(payload.x28_));
    }
  }
}

void CRenderGOC::OnAction_StopVertAnim(CStateManager& mgr, const CScriptMsg& msg) {
  if (mRenderMethod.get() != nullptr) {
    CRenderVertexAnimatedModel* const model = mRenderMethod->AsRenderVertexAnimatedModel();
    if (model != nullptr && !model->IsVertAnimStopped()) {
      model->StopVertAnim();
      QueueScriptMsgs(skSE_VertAnimStopped, mgr, msg.GetOriginator());
    }
  }
}

void CRenderGOC::OnAction_ResetVertAnim(CStateManager& mgr, const CScriptMsg& msg) {
  if (mRenderMethod.get() != nullptr) {
    if (CRenderVertexAnimatedModel* const model = mRenderMethod->AsRenderVertexAnimatedModel()) {
      model->PlayDefaultAnim(mgr);
    }
  }
}

void CRenderGOC::AnimationThink_CRenderMethodAnim(CStateManager& mgr, float dt) {
  if (mRenderMethod.get() != nullptr) {
    if (CRenderMethodAnim* const anim = mRenderMethod->AsRenderAnimated()) {
      anim->AnimationThink(mgr, Properties< SLdrRender >().x39_ ? dt : mgr.TimeDilation()->GetTimeStep());
    }
  }
}

void CRenderGOC::UpdateRenderState(const CStateManager& mgr) {
  if (mRenderMethod.get() == nullptr) {
    return;
  }
  mRenderMethod->UpdateRenderState(mgr);
  const float distance = AsReal(Properties< SLdrRender >().x34_);
  if (distance > 0.f) {
    const CVector3f position = EntityGOC()->Placement().mTransform.GetTranslation();
    const CVector3f offset = position - mgr.GetDisplayManager()->GetCurrentCameraTransform(mgr).GetTranslation();
    mRenderMethod->SetDistanceCulled(offset.MagSquared() > distance * distance);
  }
}

void CRenderGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mAnimationThinkSlot.Disconnect();
  if (mRenderMethod.get() != nullptr) {
    const SLdrRender& properties = Properties< SLdrRender >();
    mRenderMethod->Create(
        mgr, *this, properties.mModelLightingData,
        NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::ERenderTargetScene(properties.mRenderTargetScene)));
    mRenderMethod->SetShouldRender(Properties< SLdrRender >().x38_);
  }
}

inline void CRenderGOC::SetPropertiesOnRenderMethod() {
  const SLdrModelLightingData& lighting = Properties< SLdrRender >().mModelLightingData;
  mRenderMethod->SetColorEffect(IRenderMethod::kCE_Effect3, CColor4f::ScaleRGB(lighting.x0_, lighting.x10_));
  mRenderMethod->SetAffectedByTimeDilation(Properties< SLdrRender >().x39_);
}

void CRenderGOC::RebuildRenderMethod(CStateManager& mgr, bool active) {
  if (mRenderMethod.get() != nullptr) {
    mRenderMethod->EntityLoaded(mgr, *this, Properties< SLdrRender >().mModelLightingData);
    mRenderMethod->SetActive(active);
    SetPropertiesOnRenderMethod();
  }
}

void CRenderGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildRenderMethod(mgr, IsReallyActive());
}

void CRenderGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateHandleActivation();
}

void CRenderGOC::UpdateHandleActivation() {
  const bool active = IsReallyActive();
  mAnimationThinkSlot.SetActive(active);
  mUpdateRenderStateSlot.SetActive(active);
  if (mRenderMethod.get() != nullptr) {
    mRenderMethod->SetActive(active);
  }
}

NGeneration::EResetResult CRenderGOC::ResetForGeneration(CStateManager& mgr,
                                                         const NGeneration::SGenerateOptions& options) {
  if (mRenderMethod.get() == nullptr) {
    return NGeneration::kRR_Ready;
  }
  if (mRenderMethod->ResetForGeneration(mgr)) {
    mRenderMethod->Shutdown(mgr, *this);
    mRenderMethod = rstl::auto_ptr< IRenderMethod >();
    mRenderMethod =
        IRenderMethod::BuildFromScriptData(InterfaceOf< SLdrIRenderMethod >(Properties< SLdrRender >().x8_));
    const SLdrRender& properties = Properties< SLdrRender >();
    mRenderMethod->Create(
        mgr, *this, properties.mModelLightingData,
        NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::ERenderTargetScene(properties.mRenderTargetScene)));
    RebuildRenderMethod(mgr, IsReallyActive());
  } else {
    SetPropertiesOnRenderMethod();
    mRenderMethod->SetActive(IsReallyActive());
  }
  mRenderMethod->SetShouldRender(Properties< SLdrRender >().x38_);
  return NGeneration::kRR_Ready;
}

void CRenderGOC::AdjustModelIndex(int by) {
  if (CRenderStaticModelArray* const models = AsStaticModelArray(mRenderMethod.get())) {
    models->AdjustCurrentModel(by);
  }
}

void CRenderGOC::SetModelIndex(uint index) {
  if (CRenderStaticModelArray* const models = AsStaticModelArray(mRenderMethod.get())) {
    models->SetCurrentModel(index);
  }
}

void CRenderGOC::SetAnimState(uint state, bool on) {
  if (mRenderMethod.get() != nullptr) {
    if (CRenderAnimatedModel* const model = mRenderMethod->AsRenderAnimatedModel()) {
      model->CRenderMethodAnim::SetScriptedAnimState(state, on);
    }
  }
}

void CRenderGOC::SetOcclusionGateState(CStateManager& mgr, bool open) {
  if (mRenderMethod.get() != nullptr &&
      mRenderMethod->GetTypedefInterfaceType() == ETypedefInterfaceType(skStaticModelType)) {
    const CRenderStaticModel& model = static_cast< const CRenderStaticModel& >(*mRenderMethod);
    if (model.HasOcclusionGate()) {
      mgr.OcclusionManager()->UpdateGateState(model.OcclusionId(), open);
    }
  }
}

void CRenderGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(active);
  mAnimationThinkSlot.Disconnect();
  mScriptEventSlot.reset();
  mVertAnimEventSlot.reset();
  if (mRenderMethod.get() == nullptr) {
    return;
  }
  if (CRenderVertexAnimatedModel* const model = mRenderMethod->AsRenderVertexAnimatedModel()) {
    mAnimationThinkSlot.SetMethod(&CRenderGOC::AnimationThink_CRenderVertexAnimatedModel);
    EntityGOC()->GetArea()->Think().Connect(mAnimationThinkSlot);
    mAnimationThinkSlot.SetActive(active);
    mVertAnimEventSlot = model->CRenderVertexAnimatedModel::ConnectVertAnimUserEvent(
        TFunctorR< void, CStateManager&, const NVertAnimUtil::CVertAnimUserNotify&, const TUniqueId >(
            this, &CRenderGOC::OnVertAnimEvent));
  } else if (CRenderMethodAnim* const anim = mRenderMethod->AsRenderAnimated()) {
    if (const CChar* const character = anim->GetCharacter()) {
      mAnimationThinkSlot.SetMethod(&CRenderGOC::AnimationThink_CRenderMethodAnim);
      EntityGOC()->GetArea()->Think().Connect(mAnimationThinkSlot);
      mAnimationThinkSlot.SetActive(active);
      if (character->HasScriptEvents()) {
        mScriptEventSlot = anim->ConnectScriptEvent(
            TFunctorR< void, CStateManager&, const CAnimScriptNotify& >(this, &CRenderGOC::OnScriptEvent));
      }
    }
  }
}

void CRenderGOC::AnimationThink_CRenderVertexAnimatedModel(CStateManager& mgr, float dt) {
  if (mRenderMethod.get() != nullptr) {
    if (CRenderVertexAnimatedModel* const model = mRenderMethod->AsRenderVertexAnimatedModel()) {
      model->AnimationThink(mgr, Properties< SLdrRender >().x39_ ? dt : mgr.TimeDilation()->GetTimeStep());
    }
  }
}

void CRenderGOC::OnVertAnimEvent(CStateManager& mgr, const NVertAnimUtil::CVertAnimUserNotify& notify,
                                 const TUniqueId id) {
  switch (notify.GetNotifyType()) {
  case NVertAnimUtil::EVertAnimUserNotifyType(0):
    QueueScriptMsgs(skSE_VertAnimStopped, mgr);
    break;
  case NVertAnimUtil::EVertAnimUserNotifyType(1):
    QueueScriptMsgs(skSE_VertAnimLooped, mgr);
    break;
  default:
    break;
  }
}

void CRenderGOC::OnScriptEvent(CStateManager& mgr, const CAnimScriptNotify& notify) {
  const NScriptMsg::SOriginator originator = OriginatorOf(*this);
  const SConnectionRange connections = GetConnectionRange(EventOf(notify.GetType()), ETypedefInterfaceType(0xa62a133d));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (notify.GetValue() == static_cast< const SLdrDataEnumValueEventCriteria& >(*it->mCriteria).x8_.GetId()) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

CChar* CRenderGOC::Character() {
  return mRenderMethod.get() != nullptr ? mRenderMethod->Character() : nullptr;
}

const CChar* CRenderGOC::GetCharacter() const {
  return mRenderMethod.get() != nullptr ? mRenderMethod->GetCharacter() : nullptr;
}

void CRenderGOC::SetupCharacterMaterialsUsingRayCast(const CStateManager& mgr, float distance) {
  CChar* const character = Character();
  if (character == nullptr) {
    return;
  }
  const CAABox& bounds = mRenderMethod->GetBindPoseRenderModelBounds();
  const float height = CMath::FastMax(0.25f, (bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY()) * 0.5f);
  const CTransform4f& xf = EntityGOC()->GetAreaTransform();
  const CVector3f up = xf.GetColumn(1);
  const CVector3f down = -up;
  const CFixedLengthRay ray(xf.GetTranslation() + up * height, static_cast< const CUnitVector3f& >(down),
                            height + distance);
  NPhysicsCollision::SRayResult result;
  NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, CExcludeCollisionFilter(CCollisionFilterList(5)),
                                     result);
  if (result.x0_ != NCollisionRayCast::kRR_Miss) {
    const int material = result.mMaterial.GetMaterialType();
    const int world = result.mMaterial.GetWorldType();
    character->SetCurrentMaterial(material);
    character->SetCurrentWorld(world);
  }
}

COMPONENT_CONSTRUCT(CRenderGOC)
COMPONENT_SIZE(CRenderGOC)
