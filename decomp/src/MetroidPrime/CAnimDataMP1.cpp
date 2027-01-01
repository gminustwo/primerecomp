#include "MetroidPrime/CAnimDataMP1.hpp"

#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimChannel.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimRenderBounds.hpp"
#include "Kyoto/Animation/CAnimResMPT.hpp"
#include "Kyoto/Animation/CAnimSecondaryPlaybackParms.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharAnimTime.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CCharValues.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/Animation/CGraphNode.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CPooledName.hpp"
#include "Kyoto/Animation/CSegId.hpp"
#include "Kyoto/Animation/CTime32.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeProxy.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"
#include "MetroidPrime/CAnimPlaybackParmsMP1.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "Reprimed.hpp"

const char* const CAnimDataMP1::skSkeletonRoot = "Skeleton_Root";
const CStringHashedCase CAnimDataMP1::skSkeletonRootStringHashedCase = string_hashed_case_l(skSkeletonRoot);
const CStringHashedCase CAnimDataMP1::skRelativeRootStringHashedCase = string_hashed_case_l("root.anchorBlend");
const CStringHashedCase CAnimDataMP1::skLegacyRelativeRootStringHashedCase = string_hashed_case_l("character.anchorBlend");

namespace {
const CAABox* render_bounds(CChar& chr) {
  CAnimRenderBounds* bounds = chr.Render()->RenderBounds();
  return bounds != nullptr ? bounds->Update(&chr) : nullptr;
}

// The animation the character started last, or null.
CGraphAnim* right_most_anim(const CChar& chr) {
  const CAnimGraph* graph = chr.GetGraph();
  if (graph->GetChannelCount() <= 0) {
    return nullptr;
  }
  const CGraphNode* const channel = graph->GetChannel(0);
  return channel != nullptr ? CGraphNodeStructure::Of(channel).FindRightMostAnim(channel, true) : nullptr;
}

inline bool is_node(uint node) { return node != 0 && node != uint(-1); }
} // namespace

CAnimDataMP1::CAnimDataMP1(const rstl::ncrc_ptr< CChar >& character, ETransformMode mode)
: mChar(character)
, mTransformMode(mode)
, x1c_(-1)
, mAnimating(false)
, x21_(false)
, mDelayEffects(false)
, mEnabledModels(0)
, mLastPreRender(uint(-1))
, mEffectsDelay(0.f) {
  if (mChar->HasNotifyEvents()) {
    mChar->ConnectEventSignal(&CAnimDataMP1::OnUserEvent, this);
  }
}

void CAnimDataMP1::OnUserEvent(void* self, const CAnimUserNotify& notify) {
  const CAnimDataMP1* anim = static_cast< const CAnimDataMP1* >(self);
  if (anim->mUserEventSignal.get() != nullptr && notify.GetShared() != nullptr) {
    CStateManager* mgr = notify.GetShared()->mStateManager;
    const float dt = PORT_TIME_STEP;
    anim->mUserEventSignal->Send(*mgr, CInt32POINodeMP1(anim, &notify, dt), EUserEventType(notify.GetType()), dt);
  }
}

CAnimDataMP1::~CAnimDataMP1() {}

void CAnimDataMP1::Shutdown(CEntityGOC& entity, CStateManager&) {
  const NGame::SObjectInfo& placement = entity.Placement();
  if (&placement == &mChar->GetPose().GetObjectInfo()) {
    entity.RestoreGameObjectPtr(placement);
  }
}

CAdvancementDeltas CAnimDataMP1::Advance(float dt, const CStateManager&, CRandom16* random) {
  CChar* chr = mChar.get();
  x21_ = false;
  chr->AdvanceAnim(dt, random);
  if (chr->IsAnimOver(0.f)) {
    mAnimating = false;
  }
  uchar parts = 0;
  const CCoordsNoScale* movement = mChar->GetAdvanceMovement(parts);
  if (movement == nullptr) {
    return CAdvancementDeltas();
  }
  return CAdvancementDeltas(movement->GetTranslation(), movement->GetRotation());
}

void CAnimDataMP1::AdvanceEffects(float dt) { mChar->AdvanceEffects(dt, NParticle::DefaultUpdateFlags()); }

void CAnimDataMP1::AdvanceEffectsWithDelay(float dt) { mEffectsDelay += dt; }

void CAnimDataMP1::AdvanceDelayedEffects() {
  if (mDelayEffects) {
    AdvanceEffects(mEffectsDelay);
    mEffectsDelay = 0.f;
  }
}

rstl::single_ptr< ISlot > CAnimDataMP1::ConnectUserEventCallback(const TUserEventCallback& callback,
                                                                 CStateManager& mgr) {
  if (!mChar->HasNotifyEvents()) {
    return rstl::single_ptr< ISlot >(nullptr);
  }
  if (mUserEventSignal.get() == nullptr) {
    mUserEventSignal.reset(NEW TUserEventSignal);
  }
  if (SSharedNotifyData* shared = mChar->UseSharedNotifyData()) {
    shared->mStateManager = &mgr;
  }
  return mUserEventSignal->Connect(callback);
}

void CAnimDataMP1::PreRender(const CStateManager& mgr) {
  if (mLastPreRender != uint(mgr.GetFrameCount())) {
    mChar->PreRender(NAnim::kSR_Yes);
  }
}

bool CAnimDataMP1::IsAnimTimeRemaining(float time) const { return mChar->IsAnimTimeRemaining(time); }

int CAnimDataMP1::GetDefaultState() const {
  const int idx = mChar->GetActiveParamDatabaseIdx();
  if (idx >= 0) {
    const CCharInfo::SAnimParamNode* node =
        static_cast< const CCharInfo::SAnimParamNode* >(mChar->GetParameterNodeByIdx(idx));
    if (node->mLegacyId != 0) {
      return node->mLegacyId;
    }
    const CPASDatabase* database = node->mDatabase.get();
    if (database != nullptr && database->GetNumAnimStates() != 0) {
      return database->GetAnimStateByIndex(0).GetStateId();
    }
  }
  return 0;
}

bool CAnimDataMP1::IsAnimOver() const { return mChar.get() == nullptr || mChar->IsAnimOver(0.f); }

void CAnimDataMP1::SetPlaybackRate(float rate) const {
  if (mChar.get() != nullptr) {
    mChar->SetPlaybackRate(rate);
  }
}

void CAnimDataMP1::MultiplyPlaybackRate(float rate) {
  if (mChar.get() != nullptr) {
    SetPlaybackRate(mChar->GetPlaybackRate() * rate);
  }
}

float CAnimDataMP1::GetPlaybackRate() const { return mChar->GetPlaybackRate(); }

void CAnimDataMP1::SetPhase(float phase) { mChar->SetPhase(phase); }

void CAnimDataMP1::SetEffectState(const rstl::string& name, bool active, CStateManager&) {
  const rstl::optional_object< int > effect = mChar->GetEffectId(name);
  if (effect.valid()) {
    mChar->SetLoopingEffectState(*effect, active, false, nullptr);
  }
}

void CAnimDataMP1::SetEffectComponentExternalParam(const rstl::string&, int index, float value) {
  if (CParticleExternalData* data = mChar->ParticleExternalData()) {
    data->mVars[index] = value;
  }
}

CTransform4f CAnimDataMP1::GetLocatorTransform(int node) const {
  if (mChar.get() != nullptr && node != -1) {
    mChar->BuildPose();
    return mChar->GetLegacyTransform(node);
  }
  return CTransform4f::skIdentity;
}

CTransform4f CAnimDataMP1::GetLocatorTransform(const CSegId& id) const { return GetLocatorTransform(id.GetId()); }

CTransform4f CAnimDataMP1::GetLocatorTransform(const rstl::string& name) const {
  if (mChar.get() != nullptr && !name.empty()) {
    const int node = mChar->GetNodeId(name, NAnim::kAS_Any);
    if (node != -1) {
      return GetLocatorTransform(node);
    }
  }
  return CTransform4f::skIdentity;
}

CSegId CAnimDataMP1::GetLocatorSegId(const rstl::string& name) const {
  return GetLocatorSegId(CStringHashedCase(name));
}

CSegId CAnimDataMP1::GetLocatorSegId(const CStringHashedCase& name) const {
  return CSegId(mChar.get() != nullptr ? mChar->GetNodeIdByName(name, NAnim::kAS_Any) : -1);
}

float CAnimDataMP1::GetAverageVelocity(int anim) const {
  return mChar.get() != nullptr ? mChar->GetAverageVelocity(anim, nullptr) : 0.f;
}

CAABox CAnimDataMP1::GetBoundingBox() const {
  if (const CAABox* bounds = render_bounds(*mChar)) {
    return bounds->GetTransformedAABox(mChar->GetTransform(-1).GetInverse());
  }
  return CAABox(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f));
}

CAABox CAnimDataMP1::GetBoundsWS() const {
  if (const CAABox* bounds = render_bounds(*mChar)) {
    return *bounds;
  }
  const CVector3f at = mChar->GetPose().GetObjectInfo().mTransform.GetTranslation();
  return CAABox(at, at);
}

CAABox CAnimDataMP1::GetCollisionBoundsWSR_LT() const {
  const CAABox bounds = GetBoundsWS();
  const CVector3f at = mChar->GetPose().GetObjectInfo().mTransform.GetTranslation();
  return CAABox(bounds.GetMinPoint() - at, bounds.GetMaxPoint() - at);
}

CAABox CAnimDataMP1::GetBoundingBox(const CTransform4f& xf) const { return GetBoundingBox().GetTransformedAABox(xf); }

void CAnimDataMP1::InitializeEffects(CStateManager&, TAreaId, const CVector3f&) {}

void CAnimDataMP1::SetSceneGroupId(uchar id) { mChar->SetSceneGroupId(id); }

float CAnimDataMP1::GetAnimationDuration(int anim) const { return mChar->GetAnimationDuration(anim, nullptr); }

rstl::optional_object< CObjectId > CAnimDataMP1::GetSubCharacterModelIdByName(const CStringHashedCase& name,
                                                                              bool) const {
  const CCharInfo* info = mChar->GetInfo();
  if (const CCharInfo::SSubChar* subChar = info->GetSubCharByName(name)) {
    const rstl::optional_object< int > model =
        subChar->FindComplexIntVarByHash(CCharValues::skSkinVarName.GetHash());
    if (model.valid() && *model >= 0) {
      return info->GetModelId(*model);
    }
  }
  return rstl::optional_object< CObjectId >();
}

int CAnimDataMP1::PickModelIdx(EWhichModel which) const {
  int model = -1;
  switch (which) {
  case kWM_XRay:
    if (mXRayModel.valid()) {
      model = *mXRayModel;
    }
    break;
  case kWM_Thermal:
  case kWM_ThermalHot:
    if (mInfraModel.valid()) {
      model = *mInfraModel;
    }
    break;
  case kWM_Frozen:
    if (mFrozenModel.valid()) {
      model = *mFrozenModel;
    }
    break;
  default:
    break;
  }
  if (model != -1) {
    return model;
  }
  const rstl::optional_object< int > selected = mChar->GetSelectedModelIdx();
  return selected.valid() ? *selected : -1;
}

bool CAnimDataMP1::HasModelType(EWhichModel which) const {
  switch (which) {
  case kWM_XRay:
    return mXRayModel.valid();
  case kWM_Thermal:
  case kWM_ThermalHot:
    return mInfraModel.valid();
  case kWM_Frozen:
    return mFrozenModel.valid();
  default:
    return mChar.get() != nullptr && mChar->GetSelectedModelIdx().valid();
  }
}

CSkinnedModelSceneNodeProxyMP1* CAnimDataMP1::PickRenderProxy(EWhichModel which) const {
  const int model = PickModelIdx(which);
  if (model < 0) {
    return nullptr;
  }
  CSkinnedModelSceneNodeProxy* proxy = mChar->Render()->RenderProxy(model).get();
  if (proxy == nullptr) {
    proxy = mChar->SelectedModelProxy().get();
  }
  return static_cast< CSkinnedModelSceneNodeProxyMP1* >(proxy);
}

CSkinnedModelSceneNodeProxyMP1* CAnimDataMP1::PickRenderProxy(const CObjectId& model) const {
  const rstl::optional_object< int > idx = mChar->GetInfo()->GetModelIdxByObjId(model);
  if (idx.valid()) {
    return static_cast< CSkinnedModelSceneNodeProxyMP1* >(mChar->Render()->RenderProxy(*idx).get());
  }
  return nullptr;
}

void CAnimDataMP1::SetSkinnedModel(const CObjectId& model) {
  const rstl::optional_object< int > idx = mChar->GetInfo()->GetModelIdxByObjId(model);
  if (idx.valid()) {
    mChar->SelectModelByIdx(*idx);
  }
}

rstl::optional_object< int > CAnimDataMP1::EnableSkinnedModel(const CObjectId& model) {
  const rstl::optional_object< int > idx = mChar->GetInfo()->GetModelIdxByObjId(model);
  if (idx.valid()) {
    CChar* chr = mChar.get();
    mEnabledModels |= 1u << *idx;
    chr->Render()->EnableAuxModel(*chr, *idx, true);
    return *idx;
  }
  return rstl::optional_object< int >();
}

void CAnimDataMP1::SetXRayModel(const CObjectId& model) {
  mXRayModel = EnableSkinnedModel(model);
  if (mXRayModel.valid()) {
    mChar->Render()->RenderProxy(*mXRayModel)->RenderState().mOverrides |= CModelRenderState::kOM_UnsortedDepthFirst;
  }
}

void CAnimDataMP1::SetInfraModel(const CObjectId& model) { mInfraModel = EnableSkinnedModel(model); }

void CAnimDataMP1::SetFrozenModel(const CObjectId& model) { mFrozenModel = EnableSkinnedModel(model); }

bool CAnimDataMP1::InitAnim(const CAnimResMPT& res) {
  const rstl::optional_object< CObjectId > thermal =
      GetSubCharacterModelIdByName(CCharValuesMPT::skThermalSkinName, false);
  if (thermal.valid()) {
    SetInfraModel(*thermal);
  }
  int anim;
  const CStringHashedCase& name = res.GetDefaultAnim();
  if (name.GetString().empty()) {
    const int idx = mChar->GetSubCharacterIdx();
    if (idx < 0) {
      return false;
    }
    const CCharInfo::SSubChar& subChar = mChar->GetInfo()->GetSubChar(uchar(idx));
    const rstl::optional_object< int > ice =
        subChar.FindComplexIntVarByHash(CCharValuesMPT::skIceSkinVarName.GetHash());
    if (ice.valid()) {
      mFrozenModel = ice;
      mChar->EnableAuxModel(*ice, true);
    }
    const rstl::optional_object< int > first =
        subChar.FindComplexIntVarByHash(CCharValues::skDefaultAnimVarName.GetHash());
    if (!first.valid() || *first < 0) {
      return false;
    }
    anim = *first;
  } else {
    if (name == CAnimResMPT::skInvalidAnimation) {
      return true;
    }
    const rstl::optional_object< int > found = mChar->GetInfo()->GetAnimIdByNameHash(name.GetHash());
    if (!found.valid()) {
      return false;
    }
    anim = *found;
  }
  CAnimPlaybackParms parms(anim, res.GetIsLoop());
  parms.SetSnap(true);
  mChar->PlayAnim(parms);
  x21_ = true;
  x1c_ = anim;
  return true;
}

void CAnimDataMP1::SetAnimation(const CAnimPlaybackParmsMP1& parms) {
  if (!x21_ || parms.GetAnimationId() != x1c_) {
    SetPlaybackRate(1.f);
    CAnimPlaybackParms play(parms.GetAnimationId(), false);
    x1c_ = parms.GetAnimationId();
    switch (parms.GetLoop()) {
    case CAnimPlaybackParmsMP1::kL_Yes:
      play.SetLoop(true);
      break;
    case CAnimPlaybackParmsMP1::kL_No:
      play.SetLoop(false);
      break;
    case CAnimPlaybackParmsMP1::kL_Default:
      play.SetLoop(mChar->GetLooping());
      break;
    }
    play.SetSnap(parms.GetNoTransition());
    mChar->PlayAnim(play);
    mAnimating = true;
    x21_ = true;
  } else if (parms.GetLoop() == CAnimPlaybackParmsMP1::kL_Yes) {
    mChar->EnableLooping_Deprecated(true);
  } else if (parms.GetLoop() == CAnimPlaybackParmsMP1::kL_No) {
    mChar->EnableLooping_Deprecated(false);
  }
}

bool CAnimDataMP1::AddAdditiveAnimation(uint anim, float weight, bool active, bool) {
  CAnimSecondaryPlaybackParms parms(anim, active, false);
  parms.SetRate(weight);
  return mChar->PlaySecondaryAnimation(parms);
}

void CAnimDataMP1::DelAdditiveAnimation(uint anim) { mChar->DelSecondaryAnimation(anim, false, true); }

void CAnimDataMP1::SetAdditiveAnimationWeight(int anim, float weight) { mChar->SetSecondaryWeight(anim, weight); }

float CAnimDataMP1::GetAdditiveAnimationWeight(int anim) const { return mChar->GetSecondaryWeight(anim); }

bool CAnimDataMP1::IsAdditiveAnimation(uint anim) const {
  const CAnim* found = mChar->GetInfo()->GetAnimByIdx(anim);
  return found != nullptr && (found->IsAdditive() || found->GetChannel() != 0);
}

bool CAnimDataMP1::IsAdditiveAnimationActive(int anim) const { return mChar->IsSecondaryAnimationActive(anim); }

void CAnimDataMP1::DisableLooping() {
  mChar->DisableLooping_Deprecated();
  mAnimating = true;
}

bool CAnimDataMP1::ExpectedLoopState(bool loop) const {
  if (mChar.get() == nullptr) {
    return false;
  }
  const CGraphAnim* anim = right_most_anim(*mChar);
  if (anim == nullptr) {
    return false;
  }
  if (anim->GetAnim() != nullptr && anim->GetAnim()->HasLoop()) {
    return true;
  }
  return (anim->GetLooping() == 0) != loop;
}

bool CAnimDataMP1::GetIsLoop() const {
  if (mChar.get() == nullptr) {
    return false;
  }
  const CGraphAnim* anim = right_most_anim(*mChar);
  return anim != nullptr && anim->GetLooping() != 0;
}

void CAnimDataMP1::BuildPose() { mChar->BuildPose(); }

int CAnimDataMP1::GetCurrentAnimation() const {
  const rstl::optional_object< int > anim = mChar->GetRightMostAnimationId();
  return anim.valid() ? *anim : -1;
}

int CAnimDataMP1::GetAnimIdByName(const CStringHashedCase& name) const {
  const rstl::optional_object< int > anim = mChar->GetInfo()->GetAnimIdByNameHash(name.GetHash());
  return anim.valid() ? *anim : -1;
}

float CAnimDataMP1::GetAnimTimeRemainingExt(int channel) const {
  const rstl::optional_object< float > time = mChar->GetAnimTimeRemainingExt(channel, false);
  return time.valid() ? *time : 0.f;
}

float CAnimDataMP1::GetAnimTimeRemaining(bool cycles) const {
  const rstl::optional_object< float > time = mChar->GetAnimTimeRemaining(cycles);
  return time.valid() ? *time : 0.f;
}

float CAnimDataMP1::GetSecondaryTimeRemaining(int channel) const {
  if (mChar.get() != nullptr) {
    if (const CGraphAnim* anim = mChar->GetGraph()->GetFirstAnimInst(channel)) {
      const rstl::optional_object< float > time = anim->GetTimeRemaining(*mChar, true);
      return time.valid() ? *time : 0.f;
    }
  }
  return 0.f;
}

CAnimDataMP1* CAnimDataMP1::Clone(const CAnimDataMP1&) { return nullptr; }

CVector3f CAnimDataMP1::GetPoseOffset(const CSegId& id) { return GetLocatorTransform(id.GetId()).GetTranslation(); }

const void* CAnimDataMP1::GetRequiredActiveParamDataBase() const {
  return mChar.get() != nullptr ? mChar->GetGraph()->GetParamDatabase() : nullptr;
}

bool CAnimDataMP1::HasAnimState(int state) const {
  const CPASDatabase* database = static_cast< const CPASDatabase* >(GetRequiredActiveParamDataBase());
  return database != nullptr && database->HasAnimState(state);
}

const CPASAnimState* CAnimDataMP1::GetAnimState(int state) const {
  return static_cast< const CPASDatabase* >(GetRequiredActiveParamDataBase())->GetAnimState(state);
}

CPASSearchResult CAnimDataMP1::FindBestPASAnimation(const CPASAnimParmData& parms, CRandom16& random,
                                                            int ignore) const {
  return mChar->FindBestPASAnimation(parms, random, ignore);
}

CPASSearchResult CAnimDataMP1::FindBestPASAnimation(const CPASAnimParmData& parms, int ignore) const {
  CRandom16 random(0x1234);
  return mChar->FindBestPASAnimation(parms, random, ignore);
}

CPASSearchResult CAnimDataMP1::FindFirstPASAnimation(const CPASAnimParmData& parms, float weight) const {
  return mChar->FindFirstPASAnimation(parms, weight);
}

bool CAnimDataMP1::CanRenderUnsorted() const { return true; }

void CAnimDataMP1::SetModulationColorAllActiveEffects(const CColor4f& color) {
  if (mChar.get() != nullptr) {
    mChar->SetModulationColorAllActiveEffects(color);
  }
}

void CAnimDataMP1::Particle_SetUpdatesEnabled(bool enable) {
  if (mChar.get() != nullptr) {
    mChar->EnableParticleEvents(enable);
  }
}

CSegId CAnimDataMP1::ConvertAbsToRel(const CSegId& id) const {
  const CCharInfo::SNodeSet& absNodes = *mChar->GetInfo()->GetAbsContext().mNodes;
  const int idx = absNodes.GetNodeIdxByNodeId(id.GetId());
  if (idx < 0) {
    return CSegId(-1);
  }
  uint hash = absNodes.mNames->GetHashes()[idx];
  if (hash == skSkeletonRootStringHashedCase.GetHash()) {
    hash = skRelativeRootStringHashedCase.GetHash();
  }
  const CCharInfo::SAnimContext& context = mChar->GetInfo()->GetAnimContext();
  uint node = context.mNodes->GetNodeIdByHash(hash);
  if (!is_node(node) && hash == skRelativeRootStringHashedCase.GetHash()) {
    node = context.mNodes->GetNodeIdByHash(skLegacyRelativeRootStringHashedCase.GetHash());
  }
  return CSegId(node);
}

CVector3f CAnimDataMP1::Pose_GetFromParentUnrotated(const CSegId& id) const {
  const uint node = ConvertAbsToRel(id).GetId();
  return is_node(node) ? mChar->GetRelCoords(node).GetTranslation() : CVector3f(1.f, 0.f, 0.f); // as in the game
}

void CAnimDataMP1::Pose_SetFromParentUnrotated(const CSegId& id, const CVector3f& offset) {
  const uint node = ConvertAbsToRel(id).GetId();
  if (is_node(node)) {
    const CCoords coords = mChar->GetRelCoords(node);
    mChar->SetRelCoords(node, CCoords(coords.GetRotation(), coords.GetScale(), offset));
  }
}

CQuaternion CAnimDataMP1::Pose_GetSegRotation(const CSegId& id) const {
  const uint node = ConvertAbsToRel(id).GetId();
  return is_node(node) ? mChar->GetRelCoords(node).GetRotation() : CQuaternion::sNoRotation;
}

void CAnimDataMP1::Pose_SetSegRotation(const CSegId& id, const CQuaternion& rotation) {
  const uint node = ConvertAbsToRel(id).GetId();
  if (is_node(node)) {
    const CCoords coords = mChar->GetRelCoords(node);
    mChar->SetRelCoords(node, CCoords(rotation, coords.GetScale(), coords.GetTranslation()));
  }
}

CSegId CAnimDataMP1::Pose_GetBoneParent(const CSegId& id) const {
  const CCharInfo::SAbsContext& context = mChar->GetInfo()->GetAbsContext();
  const int idx = context.mNodes->GetNodeIdxByNodeId(id.GetId());
  return CSegId(idx >= 0 ? context.mParents[idx] : -1);
}

void CAnimDataMP1::Pose_BuildTransform(const CSegId&, CTransform4f& xf) { xf = CTransform4f::skIdentity; }

void CAnimDataMP1::Pose_GetBuiltTransform(const CSegId& id, CTransform4f& xf) const {
  xf = is_node(id.GetId()) ? mChar->GetAbsTransform(id.GetId()) : CTransform4f::skIdentity;
}

bool CAnimDataMP1::Pose_IsLegacy() const {
  return is_node(mChar->GetInfo()->GetAnimContext().mNodes->GetNodeIdByHash(
      skLegacyRelativeRootStringHashedCase.GetHash()));
}

CCharAnimTime CAnimDataMP1::GetTimeOfUserEvent(EUserEventType type, const CCharAnimTime&) const {
  const CTime32 frames = mChar->FindTimeOfUserEvent_Deprecated(uint(type));
  if (frames.GetType() != kTT_Time) {
    return CCharAnimTime::Infinity();
  }
  return CCharAnimTime(frames.GetTime() * CTimeMath::skNativeRateInv32);
}

static const rstl::string skNoLocator = rstl::string_l("");

CStringHashedCase CInt32POINodeMP1::GetLocatorNameCopy() const {
  const CCharInfo::SNodeSet* const nodes = mAnimData->GetChar()->GetInfo()->GetAbsContext().mNodes;
  const int idx = nodes->GetNodeIdxByNodeId(mNotify->GetNode());
  if (idx < 0) {
    return CStringHashedCase(skNoLocator);
  }
  return CStringHashedCase(rstl::string(nodes->GetNodeNameEntryByIdx(idx)->mName.GetString().data()));
}

const char* CInt32POINodeMP1::GetLocatorName_cstr() const {
  const CCharInfo::SNodeSet* const nodes = mAnimData->GetChar()->GetInfo()->GetAbsContext().mNodes;
  const int idx = nodes->GetNodeIdxByNodeId(mNotify->GetNode());
  if (idx < 0) {
    return skNoLocator.data();
  }
  const char* const name = nodes->GetNodeNameEntryByIdx(idx)->mName.GetString().data();
  return name != nullptr ? name : skNoLocator.data();
}
