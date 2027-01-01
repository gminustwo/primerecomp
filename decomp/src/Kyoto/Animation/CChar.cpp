#include "Kyoto/Animation/CChar.hpp"

#include "Kyoto/Alloc/CMemoryPooled.hpp"
#include "Kyoto/Animation/CActionData.hpp"
#include "Kyoto/Animation/CActionStream.hpp"
#include "Kyoto/Animation/CAnim.hpp"
#include "Kyoto/Animation/CAnimChannel.hpp"
#include "Kyoto/Animation/CAnimGraph.hpp"
#include "Kyoto/Animation/CAnimGrid.hpp"
#include "Kyoto/Animation/CAnimParms.hpp"
#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimRenderBounds.hpp"
#include "Kyoto/Animation/CAnimSecondaryPlaybackParms.hpp"
#include "Kyoto/Animation/CAnimSequence.hpp"
#include "Kyoto/Animation/CAnimStopParms.hpp"
#include "Kyoto/Animation/CAudioFxManager.hpp"
#include "Kyoto/Animation/CCharConstruct.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CCharRender.hpp"
#include "Kyoto/Animation/CCharSolver.hpp"
#include "Kyoto/Animation/CCharValues.hpp"
#include "Kyoto/Animation/CGraphAnim.hpp"
#include "Kyoto/Animation/CNamedNodeId.hpp"
#include "Kyoto/Animation/CPASDatabase.hpp"
#include "Kyoto/Animation/CParticleFxManager.hpp"
#include "Kyoto/Animation/CTimeMath.hpp"
#include "Kyoto/Basics/CFnvHash.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Particles/CParticleExternalData.hpp"

typedef rstl::ncrc_ptr< CSkinnedModelSceneNodeProxy > TModelProxy;

static long sLastId; // of a character
static TModelProxy sNoModelProxy;

// The game asks for these also when there is no character. The names are guesses.
static inline CAnimGraph* GraphOf(const CChar* chr) {
  return chr != nullptr ? const_cast< CChar* >(chr)->Graph() : nullptr;
}
static inline CEventData* EventsOf(const CChar* chr) {
  return chr != nullptr ? const_cast< CChar* >(chr)->EventData() : nullptr;
}
static inline CCharRender* RenderOf(const CChar* chr) {
  return chr != nullptr ? const_cast< CChar* >(chr)->RenderOrNull() : nullptr;
}
static inline CParticleFxManager* ParticleFxOf(const CChar* chr) {
  const CEventData* const events = EventsOf(chr);
  return events != nullptr ? events->ParticleFx() : nullptr;
}
static inline CAudioFxManager* AudioFxOf(const CChar* chr) {
  const CEventData* const events = EventsOf(chr);
  return events != nullptr ? events->AudioFx() : nullptr;
}
static inline CAnimChannel* FirstChannelOf(const CAnimGraph* graph) {
  return graph != nullptr && graph->GetChannelCount() > 0 ? graph->GetChannel(0) : nullptr;
}
static inline CGraphAnim* MainAnimOf(const CChar* chr) {
  const CAnimChannel* const channel = FirstChannelOf(GraphOf(chr));
  return channel != nullptr ? channel->FindRightMostAnim(true) : nullptr;
}
static inline CGraphAnim* FindAnimOf(const CChar* chr, int anim) {
  if (const CAnimGraph* const graph = GraphOf(chr)) {
    for (CAnimChannel* channel = graph->GetFirstChannel(); channel != nullptr; channel = channel->GetNextChannel()) {
      if (CGraphAnim* const found = CGraphNodeStructure::Of(channel).FindRightMostWithAnimId(channel, anim)) {
        return found;
      }
    }
  }
  return nullptr;
}

// The number is there either way.
static inline rstl::optional_object< int > IntIf(bool valid, int value) {
  rstl::optional_object< int > result(value);
  if (!valid) {
    result.clear();
  }
  return result;
}

static inline CTransform4f ScaleAxes(const CTransform4f& xf, const CVector3f& scale) {
  const float x = scale.GetX(), y = scale.GetY(), z = scale.GetZ();
  return CTransform4f(xf.Get(0, 0) * x, xf.Get(0, 1) * y, xf.Get(0, 2) * z, xf.Get(0, 3), xf.Get(1, 0) * x, xf.Get(1, 1) * y,
                      xf.Get(1, 2) * z, xf.Get(1, 3), xf.Get(2, 0) * x, xf.Get(2, 1) * y, xf.Get(2, 2) * z, xf.Get(2, 3));
}

// From seconds to frames of an animation.
static inline float ToNative(float seconds) {
  return __builtin_floorf(seconds * CTimeMath::skNativePrecisionScale32 + 0.5f) * CTimeMath::skNativePrecisionIntInv32;
}

CChar::CChar(const CCharConstruct& construct)
: mInfo(construct.mInfo->operator->())
, mAnimGraph(construct.PtrOffset(this, construct.mAnimGraph))
, mPose(construct.PtrOffset(this, construct.mPose))
, mEventData(construct.PtrOffset(this, construct.mEventData))
, mRender(construct.PtrOffset(this, construct.mRender))
, mActorInfo(construct.PtrOffset(this, construct.mActorInfo))
, mActive(construct.mActive)
, mSubCharacter(-1)
, mStateManagerType(construct.mStateManagerType)
, mRandom(construct.xc_) {
  Pose()->InitCharacter(*this);
  if (CEventData* const events = EventData()) {
    events->InitCharacter(*this);
  }
  Graph()->InitCharacter(*this);
  if (CCharRender* const render = RenderOrNull()) {
    render->InitCharacter(*this);
  }
  ActorInfo()->InitCharacter(*this);
  int idx = construct.mSubChar;
  if (idx < 0 || idx >= mInfo->GetSubCharCount()) {
    idx = 0;
  }
  SelectSubCharacter_Internal(idx, mInfo->GetAbsContext().mNodes->GetNodeIdByName(CCharValues::skSubCharVarName));
}

CChar::~CChar() {
  if (CCharRender* const render = RenderOf(this)) {
    render->~CCharRender();
  }
  if (CEventData* const events = EventsOf(this)) {
    events->~CEventData();
  }
  Graph()->~CAnimGraph();
  Pose()->~CCharPose();
  ActorInfo()->~CCharExtData();
}

int CChar::GetNodeIdByName(const CStringHashedCase& name, NAnim::EAttrSpace space) const {
  if (space == NAnim::kAS_Unknown0) {
    return mInfo->GetAnimContext().mNodes->GetNodeIdByName(name);
  }
  if (space == NAnim::kAS_Unknown2) {
    uint node = mInfo->GetAnimContext().mNodes->GetNodeIdByName(name);
    if (node != uint(-1)) {
      node = (node & ~(7 << 21)) | CCharPose::kS_Relative << 21;
    }
    return node;
  }
  return space == NAnim::kAS_Any ? int(mInfo->GetAbsContext().mNodes->GetNodeIdByName(name)) : -1;
}

void CChar::SelectSubCharacter_Internal(int idx, uint node) {
  mSubCharacter = idx;
  Pose()->SetDwordValue(node, mSubCharacter);
  mInfo->GetSubChar(mSubCharacter).SetVars(*this);
}

void CChar::Reset() {
  if (CEventData* const events = EventsOf(this)) {
    events->Reset(*this);
  }
  Graph()->Reset(*this);
  Pose()->Reset(*this);
}

bool CChar::PlayAnimation(const CAnimPlaybackParms& parms) { return PlayAnim(parms) != -1; }

int CChar::PlayAnim(const CAnimPlaybackParms& parms) {
  if (CAnimGraph* const graph = GraphOf(this)) {
    const CAnim* const anim = mInfo->GetAnimByIdx(parms.mAnim);
    if (anim == nullptr) {
      return -1;
    }
    if (anim->GetType() == NAnim::kAT_Grid && parms.mHasGridParameters) {
      static_cast< const CAnimGrid* >(anim)->SetGridParams(*this, parms.mGridParameters);
    }
    CAnimParms how(parms.mAnim);
    how.mNoTransition = parms.mSnap;
    how.mLoop = parms.mLoop;
    how.mNoFade = parms.x1e_;
    if (parms.mTimeOffset != 0.f) {
      how.mRate = 0.f;
      how.mTimeOffset = parms.mTimeOffset * CTimeMath::skNativeRate32;
    }
    if (anim->HasLoop()) {
      how.mLoop = anim->GetLoop();
    }
    if (parms.mDuration != 0.f) {
      const float duration = anim->GetNativeDuration(*this);
      if (duration >= 0.f) {
        how.mHasRate = true;
        how.mRate = duration / (parms.mDuration * CTimeMath::skNativeRate32);
      }
    }
    if (parms.mRate != 1.f && parms.mRate > 0.f) {
      how.mHasRate = true;
      how.mRate = parms.mRate;
    }
    if (graph->PlayAnim(*this, how) && how.mResult != nullptr) {
      return how.mResult->GetId();
    }
  }
  return -1;
}

bool CChar::PlaySecondaryAnimation(const CAnimSecondaryPlaybackParms& parms) {
  CAnimGraph* const graph = GraphOf(this);
  if (graph == nullptr) {
    return false;
  }
  const CAnim* const anim = mInfo->GetAnimByIdx(parms.mAnim);
  if (anim == nullptr) {
    return false;
  }
  if (anim->GetType() == NAnim::kAT_Grid && parms.mHasGridParameters) {
    static_cast< const CAnimGrid* >(anim)->SetGridParams(*this, parms.mGridParameters);
  }
  CAnimParms how(parms.mAnim);
  how.mLoop = parms.mLoop;
  if (anim->GetChannel() == 0) {
    if (const CCharInfo::SChannel* const channel = mInfo->GetChannelByName(CAnimValues::skSecondaryChannelName)) {
      how.mChannel = channel->x0_;
    }
  }
  if (!graph->PlayAnim(*this, how)) {
    return false;
  }
  if (parms.mRate != 1.f) {
    SetSecondaryWeight(parms.mAnim, parms.mRate);
  }
  return true;
}

// The first channel after the main one.
static inline CAnimChannel* SecondaryChannelOf(const CAnimGraph& graph) {
  CAnimChannel* const channel = graph.GetFirstChannel();
  return channel != nullptr && channel->GetIdx() == 0 ? channel->GetNextChannel() : channel;
}

bool CChar::SetSecondaryWeight(int anim, float weight) {
  const CAnimGraph* const graph = GraphOf(this);
  if (graph == nullptr) {
    return false;
  }
  CAnimChannel* channel = SecondaryChannelOf(*graph);
  CGraphNodePath path(
      static_cast< const CGraphNode** >(__builtin_alloca(CGraphNodePath::sPathAllocDepth * sizeof(const CGraphNode*))),
      CGraphNodePath::sPathAllocDepth);
  for (; channel != nullptr; channel = channel->GetNextChannel()) {
    if (const CGraphNodePath* const found = channel->GetAnimPath(anim, path)) {
      CGraphNode* const node = found->GetDepth() != 0 ? found->GetNode(0) : nullptr;
      static_cast< CGraphAnim* >(node)->SetAnimBlend(weight);
      return true;
    }
  }
  return false;
}

float CChar::GetSecondaryWeight(int anim) {
  const CAnimGraph* const graph = GraphOf(this);
  if (graph == nullptr) {
    return 0.f;
  }
  CAnimChannel* channel = SecondaryChannelOf(*graph);
  CGraphNodePath path(
      static_cast< const CGraphNode** >(__builtin_alloca(CGraphNodePath::sPathAllocDepth * sizeof(const CGraphNode*))),
      CGraphNodePath::sPathAllocDepth);
  for (; channel != nullptr; channel = channel->GetNextChannel()) {
    if (const CGraphNodePath* const found = channel->GetAnimPath(anim, path)) {
      return static_cast< CGraphAnim* >(found->GetNode(0))->GetAnimBlend();
    }
  }
  return 0.f;
}

bool CChar::StopAnim(const CAnimStopParms& parms) {
  CAnimGraph* const graph = GraphOf(this);
  return graph != nullptr && graph->StopAnim(*this, parms);
}

bool CChar::StopChannel(int channel, const CAnimStopParms& parms) {
  if (parms.GetAnim() != -1) {
    return StopAnim(parms);
  }
  if (CAnimGraph* const graph = GraphOf(this)) {
    if (const CGraphAnim* const anim = graph->GetChannel(channel)->FindRightMostAnim(true)) {
      CAnimStopParms now(parms);
      now.SetAnim(anim->GetAnim()->GetId());
      return graph->StopAnim(*this, now);
    }
  }
  return true;
}

bool CChar::DelSecondaryAnimation(int anim, bool blend, bool force) {
  CAnimGraph* const graph = GraphOf(this);
  return graph != nullptr && graph->StopAnim(*this, CAnimStopParms(anim, force, blend));
}

bool CChar::ClearSecondaryAnimations() {
  if (CAnimGraph* const graph = GraphOf(this)) {
    graph->ClearSecondaryChannels(*this);
  }
  return true;
}

bool CChar::IsSecondaryAnimationActive(int anim) const {
  const CAnimGraph* const graph = GraphOf(this);
  return graph != nullptr && graph->GetFirstAnimInst(anim) != nullptr;
}

bool CChar::IsSecondaryAnimationOver(int anim, float dt) const {
  if (const CAnimGraph* const graph = GraphOf(this)) {
    for (CAnimChannel* channel = graph->GetFirstChannel(); channel != nullptr; channel = channel->GetNextChannel()) {
      if (channel->GetIdx() != 0 && !channel->IsAnimOver(*this, anim, ToNative(dt / graph->GetRate()))) {
        return false;
      }
    }
  }
  return true;
}

void CChar::EnableLooping_Deprecated(bool enable) {
  if (CGraphAnim* const anim = MainAnimOf(this)) {
    anim->SetLooping(CAnimValues::ELoopFlags(enable), CAnimValues::kLF_Loop);
  }
}

bool CChar::EnableLoopingExt(int anim) {
  if (CGraphAnim* const found = FindAnimOf(this, anim)) {
    found->SetLooping(CAnimValues::kLF_Loop, CAnimValues::kLF_Loop);
    return true;
  }
  return false;
}

bool CChar::DisableLoopingExt(int anim) {
  if (CGraphAnim* const found = FindAnimOf(this, anim)) {
    found->SetLooping(CAnimValues::kLF_None, CAnimValues::kLF_Loop);
    return true;
  }
  return false;
}

void CChar::DisableLooping_Deprecated() {
  if (CGraphAnim* const anim = MainAnimOf(this)) {
    anim->SetLooping(CAnimValues::kLF_None, CAnimValues::kLF_Loop);
  }
}

bool CChar::GetLooping() const {
  const CGraphAnim* const anim = MainAnimOf(this);
  return anim != nullptr && anim->GetLooping() != 0;
}

bool CChar::EnableAudioEvents(bool enable) {
  if (CAudioFxManager* const fx = AudioFxOf(this)) {
    fx->SetEnabled(enable);
    return true;
  }
  return false;
}

bool CChar::EnableParticleEvents(bool enable) {
  if (CParticleFxManager* const fx = ParticleFxOf(this)) {
    fx->SetEnabled(enable);
    return true;
  }
  return false;
}

bool CChar::AdvanceAnim(double dt, CRandom16* random) {
  CRandom16& used = random != nullptr ? *random : mRandom;
  used.Next();
  mRandom.SetSeed(used.GetSeed());
  if (CAnimGraph* const graph = GraphOf(this)) {
    graph->Advance(*this, static_cast< float >(dt) * CTimeMath::skNativeRate32);
    if (CEventData* const events = EventsOf(this)) {
      events->AdvanceEventQueue(*this, events->Queue(CEventData::kQ_Update));
    }
  }
  return true;
}

// What the animations and then the operations make of it.
static inline void SolvePose(CChar& chr) {
  if (chr.Pose()->HasUpdateFlags(CCharPose::kUF_Apply)) {
    chr.Pose()->ClearUpdateFlags(CCharPose::kUF_Apply);
    chr.Graph()->ApplyResults(chr);
  }
}

void CChar::AdvanceEffects(double dt, NParticle::TUpdateFlags flags) {
  if (CEventData* const events = EventsOf(this)) {
    SolvePose(*this);
    Pose()->Solve(*this);
    const CTime32 time(ToNative(static_cast< float >(dt)));
    events->AdvanceEventQueue(*this, events->Queue(CEventData::kQ_Advance));
    if (CParticleFxManager* const fx = events->ParticleFx()) {
      Render()->SetUpdatesParticles((flags.GetBits() & 1) != 0);
      fx->Update(*this, time);
    }
    if (CAudioFxManager* const fx = events->AudioFx()) {
      fx->Update(*this, time);
    }
  }
}

void CChar::BuildPose() {
  if (GraphOf(this) != nullptr) {
    SolvePose(*this);
  }
  Pose()->Solve(*this);
}

bool CChar::PreRender(NAnim::EShouldRender render) {
  CCharRender* const own = RenderOf(this);
  return own != nullptr && own->PreRender(*this, render);
}

TModelProxy CChar::CreateRenderProxy(IObjectStore& store, const rstl::rc_ptr< ICharRenderProxyBuilder >& builder, int model,
                                     bool active) {
  if (CCharRender* const render = RenderOf(this)) {
    return NSceneNodeProxy::make_scene_node_proxy_ptr(builder->Build(render->GetScene(), store, mInfo->GetModelId(model),
                                                                     mInfo->GetId(), GetModelToWorld(), active)
                                                          .release());
  }
  return TModelProxy();
}

void CChar::InitRenderProxy(IObjectStore& store, const rstl::rc_ptr< ICharRenderProxyBuilder >& builder, bool active) {
  if (CCharRender* const render = RenderOf(this)) {
    mActive = active;
    render->Shared().SetRenderProxyBuilder(builder);
    const int model = render->GetSelectedModelIdx();
    if (model >= 0) {
      render->SetRenderProxy(model, CreateRenderProxy(store, builder, model, render->IsShown(*this)));
    }
  }
}

TModelProxy& CChar::SelectedModelProxy() {
  if (CCharRender* const render = RenderOf(this)) {
    if (render->GetSelectedModelIdx() >= 0) {
      return render->Proxies()[static_cast< uchar >(render->GetSelectedModelIdx())];
    }
  }
  return sNoModelProxy;
}

const TModelProxy& CChar::GetSelectedModelProxy() const { return const_cast< CChar* >(this)->SelectedModelProxy(); }

void CChar::SetRelCoords(int node, const CCoords& coords) {
  if (node != -1) {
    Pose()->SetRelCoords(node, coords);
  }
}

CCoords CChar::GetRelCoords(int node) const { return node != -1 ? GetPose().GetRelCoords(node) : CCoords::sIdentity; }

int CChar::GetNodeIdByHash(uint hash, NAnim::EAttrSpace space) const {
  switch (space) {
  case NAnim::kAS_Unknown0:
  case NAnim::kAS_Unknown1:
    return mInfo->GetAnimContext().mNodes->GetNodeIdByHash(hash);
  case NAnim::kAS_Unknown2: {
    uint node = mInfo->GetAnimContext().mNodes->GetNodeIdByHash(hash);
    if (node != uint(-1)) {
      node = (node & ~(7 << 21)) | CCharPose::kS_Relative << 21;
    }
    return node;
  }
  case NAnim::kAS_Any:
    return mInfo->GetAbsContext().mNodes->GetNodeIdByHash(hash);
  }
  return -1;
}

int CChar::GetNodeId(const rstl::string& name, NAnim::EAttrSpace space) const {
  return GetNodeIdByHash(CFnvHash::GetStringHash32(name.data(), name.size(), CFnvHash::skStart32), space);
}

int CChar::GetRealId(const rstl::string& name) const {
  return mInfo->GetAbsContext().mNodes->GetNodeIdByHash(
      CFnvHash::GetStringHash32(name.data(), name.size(), CFnvHash::skStart32));
}

const CCoordsNoScale* CChar::GetAdvanceMovement(uchar& parts) {
  parts = Pose()->GetMovementParts();
  return parts != 0 ? Pose()->Movement() : nullptr;
}

const CCoordsNoScale* CChar::GetAdvanceMovement() const { return const_cast< CChar* >(this)->Pose()->Movement(); }

float CChar::SetPlaybackRate(float rate) {
  CAnimGraph* const graph = GraphOf(this);
  if (graph == nullptr) {
    return 1.f;
  }
  rate = CTimeMath::Round(rate);
  const float previous = graph->GetRate();
  if (rate != previous && !(rate < 0.f)) {
    graph->SetRate(rate);
  }
  return previous;
}

float CChar::GetPlaybackRate() const {
  const CAnimGraph* const graph = GraphOf(this);
  return graph != nullptr ? graph->GetRate() : 1.f;
}

bool CChar::SetAnimRate(int anim, float rate) {
  if (rate <= 0.f) {
    return false;
  }
  if (CGraphAnim* const found = FindAnimOf(this, anim)) {
    found->SetAnimRate(rate);
  }
  return true;
}

void CChar::SetChannelRate(int channel, float rate) {
  if (channel >= 0 && channel < Graph()->GetChannelCount()) {
    if (CAnimChannel* const own = Graph()->GetChannel(channel)) {
      rate = CTimeMath::Round(rate);
      if (rate != own->GetRate() && !(rate < 0.f)) {
        own->SetRate(rate);
      }
    }
  }
}

float CChar::GetAnimationDuration(uint anim, const CVector2f*) const {
  const rstl::optional_object< double > duration = mInfo->GetAnimDurationNative(*this, anim);
  return duration.valid() ? static_cast< float >(*duration * CTimeMath::skNativeRateInv64) : -1.f;
}

float CChar::GetAverageVelocity(int anim, const CVector2f* gridParameters) const {
  if (const CAnim* const found = mInfo->GetAnimByIdx(anim)) {
    if (gridParameters != nullptr && found->GetType() == NAnim::kAT_Grid) {
      static_cast< const CAnimGrid* >(found)->SetGridParams(*const_cast< CChar* >(this), *gridParameters);
    }
    return found->GetAvgVelocityMag(*this) * CTimeMath::skNativeRate32;
  }
  return 0.f;
}

const CCoordsNoScale* CChar::GetAverageMovement(int anim, CCoordsNoScale* to) const {
  if (to != nullptr) {
    if (const CAnim* const found = mInfo->GetAnimByIdx(anim)) {
      // Rotation or translation.
      return (found->GetAvgMovement(to, *this) & 5) != 0 ? to : nullptr;
    }
  }
  return nullptr;
}

int CChar::GetAnimMetaTypeById(int anim) const {
  if (const CAnim* const found = mInfo->GetAnimByIdx(anim)) {
    if (found->GetType() == NAnim::kAT_Grid) {
      return 3;
    }
    if (found->GetType() == NAnim::kAT_Sequence) {
      return static_cast< const CAnimSequence* >(found)->ContainsRandom() ? 0 : 1;
    }
  }
  return -1;
}

bool CChar::IsAnimOverExt(int anim, float dt) const {
  if (const CAnimGraph* const graph = GraphOf(this)) {
    for (CAnimChannel* channel = graph->GetFirstChannel(); channel != nullptr; channel = channel->GetNextChannel()) {
      if (!channel->IsAnimOver(*this, anim, ToNative(dt / graph->GetRate()))) {
        return false;
      }
    }
  }
  return true;
}

bool CChar::IsAnimTimeRemaining(float dt) const {
  const CAnimGraph* const graph = GraphOf(this);
  const CAnimChannel* const channel = FirstChannelOf(graph);
  return channel != nullptr && !channel->IsAnimOver(*this, -1, ToNative(dt / graph->GetRate()));
}

bool CChar::IsAnimOver(float dt) const {
  const CAnimGraph* const graph = GraphOf(this);
  const CAnimChannel* const channel = FirstChannelOf(graph);
  return channel == nullptr || channel->IsAnimOver(*this, -1, ToNative(dt / graph->GetRate()));
}

rstl::optional_object< float > CChar::GetAnimTimeRemaining(bool cycles) const {
  if (const CGraphAnim* const anim = MainAnimOf(this)) {
    rstl::optional_object< float > time = anim->GetTimeRemaining(*this, cycles);
    if (time.valid()) {
      time = *time / GetGraph()->GetRate() * CTimeMath::skNativeRateInv32;
    }
    return time;
  }
  return 0.f;
}

rstl::optional_object< float > CChar::GetAnimTimeRemainingExt(int anim, bool cycles) const {
  const CAnimChannel* const channel = FirstChannelOf(GraphOf(this));
  if (const CGraphAnim* const found =
          channel != nullptr ? CGraphNodeStructure::Of(channel).FindRightMostWithAnimId(channel, anim) : nullptr) {
    rstl::optional_object< float > time = found->GetTimeRemaining(*this, cycles);
    if (time.valid()) {
      time = *time / GetGraph()->GetRate() * CTimeMath::skNativeRateInv32;
    }
    return time;
  }
  return 0.f;
}

rstl::optional_object< double > CChar::GetRightMostAnimationPhase(bool cycles) const {
  if (const CGraphAnim* const anim = MainAnimOf(this)) {
    return static_cast< double >(anim->GetPhase(*this, cycles));
  }
  return {};
}

rstl::optional_object< double > CChar::GetRightMostAnimationCyclePhase() const { return GetRightMostAnimationPhase(true); }

rstl::optional_object< int > CChar::GetRightMostAnimationId() const {
  if (const CGraphAnim* const anim = MainAnimOf(this)) {
    return static_cast< int >(anim->GetAnim()->GetId());
  }
  return {};
}

void CChar::ClearAllEffects() {
  if (CEventData* const events = EventsOf(this)) {
    if (CParticleFxManager* const fx = events->ParticleFx()) {
      fx->DestroyEffects();
    }
    if (CAudioFxManager* const fx = events->AudioFx()) {
      fx->DestroyEffects();
    }
  }
}

bool CChar::SetModulationColorAllActiveEffects(const CColor4f& color) {
  CParticleFxManager* const fx = ParticleFxOf(this);
  return fx == nullptr || fx->SetModulationColorAllActiveEffects(color);
}

bool CChar::StopAllLoopedSounds() {
  if (CAudioFxManager* const fx = AudioFxOf(this)) {
    fx->StopAllLoopedSounds();
  }
  return true;
}

bool CChar::PauseLoopedSounds() {
  if (CAudioFxManager* const fx = AudioFxOf(this)) {
    fx->PauseLoopedSounds();
  }
  return true;
}

bool CChar::UnpauseLoopedSounds() {
  if (CAudioFxManager* const fx = AudioFxOf(this)) {
    fx->UnpauseLoopedSounds();
  }
  return true;
}

bool CChar::ClearParticleFx() {
  if (CParticleFxManager* const fx = ParticleFxOf(this)) {
    fx->DestroyEffects();
  }
  return true;
}

bool CChar::SetPhase(double phase) {
  if (CGraphAnim* const anim = MainAnimOf(this)) {
    phase = 0.0 - phase >= 0.0 ? 0.0 : phase;
    anim->SetPhase(*this, phase - 1.0 >= 0.0 ? 1.0 : phase);
    return true;
  }
  return false;
}

bool CChar::SetGridParameters(int anim, const CVector2f& parameters) {
  const CAnim* const found = mInfo->GetAnimByIdx(anim);
  if (found == nullptr || found->GetType() != NAnim::kAT_Grid) {
    return false;
  }
  static_cast< const CAnimGrid* >(found)->SetGridParams(*this, parameters);
  return true;
}

bool CChar::SetSecondaryGridParameters(int anim, const CVector2f& parameters) { return SetGridParameters(anim, parameters); }

bool CChar::ApplyVariables(bool apply) {
  if (CAnimGraph* const graph = GraphOf(this)) {
    graph->UpdateParams(*this);
    if (apply) {
      Pose()->SetUpdateFlags(CCharPose::kUF_Apply);
    }
  }
  return true;
}

int CChar::GetStateId(const rstl::string& name) const {
  return mInfo->GetAbsContext().mNodes->GetNodeIdByName(CStringHashedCase(name));
}

void CChar::MatchStateBits(const CChar& other) {
  const CCharInfo::SAbsContext& context = mInfo->GetAbsContext();
  for (uint i = 0; i < context.mNodeCount; ++i) {
    const uint node = context.mNodes->mNodes[i];
    if ((node >> 30 & 1) != 0) {
      const CStringHashedCase& name = context.mNodes->GetNodeNameEntryByIdx(i)->mName;
      const uint theirs = other.mInfo->GetAbsContext().mNodes->GetNodeIdByName(name);
      if (theirs != uint(-1)) {
        Pose()->SetStateBit(node, other.GetPose().GetStateBit(theirs));
      }
    }
  }
}

CPASSearchResult CChar::FindBestPASAnimation(const CPASAnimParmData& data, CRandom16& random, int ignore) const {
  if (const CAnimGraph* const graph = GraphOf(this)) {
    if (const CPASDatabase* const database = graph->GetParamDatabase()) {
      return database->FindBestAnimation(data, random, ignore);
    }
  }
  return CPASSearchResult(0.f, -1, -1);
}

CPASSearchResult CChar::FindFirstPASAnimation(const CPASAnimParmData& data, float weight) const {
  if (const CAnimGraph* const graph = GraphOf(this)) {
    if (const CPASDatabase* const database = graph->GetParamDatabase()) {
      return database->FindFirstAnimation(data, weight, -1);
    }
  }
  return CPASSearchResult(0.f, -1, -1);
}

bool CChar::FindAnyPASAnimation(int state) const {
  if (const CAnimGraph* const graph = GraphOf(this)) {
    if (const CPASDatabase* const database = graph->GetParamDatabase()) {
      const CPASAnimState* const found = database->FindAnimState(state);
      return found != nullptr && found->GetNumAnims() != 0;
    }
  }
  return false;
}

int CChar::GetNumAnimStates() const {
  if (const CAnimGraph* const graph = GraphOf(this)) {
    if (const CPASDatabase* const database = graph->GetParamDatabase()) {
      return database->GetNumAnimStates();
    }
  }
  return 0;
}

rstl::optional_object< float > CChar::GetPASAnimParmWeight(int state, int parm) const {
  if (const CAnimGraph* const graph = GraphOf(this)) {
    const CPASDatabase* const database = graph->GetParamDatabase();
    if (database != nullptr && database->HasAnimState(state)) {
      return database->GetAnimState(state)->GetParameterInfo(parm).GetParameterWeight();
    }
  }
  return {};
}

const char* CChar::GetAnimNameById(int anim) const {
  const CPooledName* const name = mInfo->GetAnimNameById(anim);
  return name != nullptr && name->IsValid() ? name->c_str() : "";
}

const CPooledName* CChar::GetAnimPooledNameById(int anim) const { return mInfo->GetAnimNameById(anim); }

void CChar::SetActiveAnchor(int node) {
  if (Pose()->GetActiveAnchor() != uint(node)) {
    Pose()->SetActiveAnchor(*this, node);
    Graph()->SetActiveAnchor(*this, node);
    SolvePose(*this);
    Pose()->Solve(*this);
  }
}

int CChar::GetActiveAnchor() const { return GetPose().GetActiveAnchor(); }

rstl::optional_object< bool > CChar::GetBoolValue(int node) const {
  if (node != -1) {
    return GetPose().GetStateBit(node);
  }
  return {};
}

bool CChar::GetInt32Value(int node, int& value) const {
  return node != -1 && GetPose().GetDwordValue_Raw(node, reinterpret_cast< uint& >(value));
}

bool CChar::SetInt32Value(int node, int value) {
  if (node != -1) {
    Pose()->SetDwordValueExt(node, value);
    return true;
  }
  return false;
}

bool CChar::SetEnumValueById(const CVarNodeId& node, const CGuid& id) {
  if (const CCharInfo::SIdSet* const ids = mInfo->GetIdSetForNodeId(node.mNode)) {
    const rstl::optional_object< int > idx = ids->FindIdx(id);
    if (idx.valid()) {
      return SetInt32Value(node.mNode, *idx);
    }
  }
  return false;
}

bool CChar::GetReal32Value(int node, float& value) const {
  return node != -1 && GetPose().GetDwordValue_Raw(node, reinterpret_cast< uint& >(value));
}

bool CChar::SetReal32Value(int node, float value) {
  if (node != -1) {
    Pose()->SetDwordValueExt(node, reinterpret_cast< const uint& >(value));
    return true;
  }
  return false;
}

static inline int GetIntOf(const CChar& chr, const CStringHashedCase& name) {
  const uint node = chr.GetInfo()->GetAbsContext().mNodes->GetNodeIdByName(name);
  uint value = 0;
  if (node != uint(-1) && chr.GetPose().GetDwordValue_Raw(node, value)) {
    return value;
  }
  return 0;
}
static inline void SetIntOf(CChar& chr, const CStringHashedCase& name, int value) {
  const uint node = chr.GetInfo()->GetAbsContext().mNodes->GetNodeIdByName(name);
  if (node != uint(-1)) {
    chr.Pose()->SetDwordValueExt(node, value);
  }
}

int CChar::GetCurrentMaterial() const { return GetIntOf(*this, CCharValues::skMaterialVarName); }

void CChar::SetCurrentMaterial(int material) { SetIntOf(*this, CCharValues::skMaterialVarName, material); }

int CChar::GetCurrentWorld() const { return GetIntOf(*this, CCharValues::skWorldVarName); }

void CChar::SetCurrentWorld(int world) { SetIntOf(*this, CCharValues::skWorldVarName, world); }

rstl::optional_object< int > CChar::GetEffectId(const CStringHashedCase& name) const {
  if (const CActionData* const events = mInfo->GetEvents()) {
    const int effect = events->GetExtIdxByHash(name.GetHash());
    return IntIf(effect != -1, effect);
  }
  return {};
}

rstl::optional_object< int > CChar::GetEffectId(const rstl::string& name) const {
  if (const CActionData* const events = mInfo->GetEvents()) {
    const int effect =
        events->GetExtIdxByHash(CFnvHash::GetStringHash32(name.data(), name.size(), CFnvHash::skStart32));
    return IntIf(effect != -1, effect);
  }
  return {};
}

static inline bool RunExtAction(CChar& chr, int effect, int which) {
  if (const CActionData* const events = chr.GetInfo()->GetEvents()) {
    if (const CActionStream* const action = events->GetExtActionByIdx(effect, which)) {
      const CEventId id = {uint(1 << 31 | CEventData::kQ_Advance << 27 | 0x7ffffff)};
      action->Run(chr, SQueuedEvent(id, -1));
      return true;
    }
  }
  return false;
}

bool CChar::SetLoopingEffectState(int effect, bool active, bool, const rstl::strong_ptr< CCoords >*) {
  return RunExtAction(*this, effect, active);
}

bool CChar::PlayOneShotEffect(int effect, bool, const rstl::strong_ptr< CCoords >*, const int*) {
  return RunExtAction(*this, effect, 1);
}

void CChar::SetPauseAnimation(bool pause) {
  if (CAnimGraph* const graph = GraphOf(this)) {
    graph->SetPaused(pause);
  }
}

bool CChar::GetPauseAnimation() const {
  const CAnimGraph* const graph = GraphOf(this);
  return graph != nullptr && graph->IsPaused();
}

const CObjectTag& CChar::GetObjectTag() const { return GetActorInfo()->mInfo.GetObjectTag(); }

const CObjectId& CChar::GetObjectId() const { return GetObjectTag().GetId(); }

void CChar::SetCharToLocal(const CCoords& coords) {
  CCharPose& pose = *Pose();
  pose.CharToLocal() = coords;
  pose.SetHasCharToLocal(true);
}

void CChar::SetCharToLocalForTarget(const CTransform4f& xf) {
  if (const NGame::SObjectInfo* const info = Pose()->Ext().mObjectInfo.get()) {
    CTransform4f local = info->mTransform.GetInverse() * xf;
    const CVector3f& scale = info->mScale;
    local.LeftScaleSelfBy(CVector3f(1.f / scale.GetX(), 1.f / scale.GetY(), 1.f / scale.GetZ()));
    SetCharToLocal(CCoords::Convert(ScaleAxes(local, scale)));
  } else {
    SetCharToLocal(CCoords::Convert(xf));
  }
}

void CChar::ResetCharToLocal() { Pose()->SetHasCharToLocal(false); }

bool CChar::GetLocalBindPoseTransform(CTransform4f*, int) const { return false; }

bool CChar::SetActive(bool active, EClearEffectsOnDeactivate clear) {
  bool done = true;
  mActive = active;
  if (CEventData* const events = EventsOf(this)) {
    CParticleFxManager* const fx = events->ParticleFx();
    if (active) {
      if (fx != nullptr) {
        fx->SetActive(true);
      }
    } else {
      if (fx != nullptr) {
        if (clear == kCE_Yes) {
          done = !fx->KeepOnlyDeathEffects();
        } else {
          fx->SetActive(false);
        }
      }
      if (CAudioFxManager* const sounds = events->AudioFx()) {
        if (clear == kCE_Yes) {
          sounds->DestroyEffects();
        } else {
          sounds->StopAllLoopedSounds();
        }
      }
    }
  }
  if (CCharRender* const render = RenderOf(this)) {
    render->UpdateProxyActive(*this, render->IsShown(*this));
  }
  return done;
}

bool CChar::SetSceneGroupId(uchar id) {
  if (CCharRender* const render = RenderOf(this)) {
    render->SetSceneGroupId(id);
    return true;
  }
  return false;
}

void CChar::ConnectEventSignal(void (*const& function)(void*, const CAnimUserNotify&), void* data) {
  if (CEventData* const events = EventsOf(this)) {
    events->AddNotifySignal(function, data);
  }
}

void CChar::ConnectScriptSignal(void (*const& function)(void*, const CAnimScriptNotify&), void* data) {
  if (CEventData* const events = EventsOf(this)) {
    events->AddScriptSignal(function, data);
  }
}

rstl::optional_object< int > CChar::GetDefaultAnimId() const { return {}; }

bool CChar::PlayDefault(bool) { return false; }

const char* CChar::GetCharacterName() const { return mInfo->GetSubChar(mSubCharacter).mName.c_str(); }

const CGuid& CChar::GetSubCharacterId() const {
  return mSubCharacter >= 0 ? mInfo->GetSubChar(static_cast< uchar >(mSubCharacter)).mId : CGuid::skInvalidGuidBase;
}

const CAABox& CChar::GetStaticBounds() const {
  const CCharRender* const render = RenderOf(this);
  if (render == nullptr || render->GetSelectedModelIdx() < 0) {
    return CAABox::skZeroBox;
  }
  const CCharInfo::SModelNode& node = mInfo->GetModel(static_cast< uchar >(render->GetSelectedModelIdx()));
  if (node.mStaticBounds == nullptr) {
    if (!node.mModel->HasLoaded()) {
      return CAABox::skZeroBox;
    }
    node.InitStaticBounds(
        *mInfo, static_cast< TObjOwnerDerivedFromIObj< CRenderModel >* >(node.mModel->GetObj())->GetOwned()->GetBounds());
  }
  return node.mBounds;
}

CParticleExternalData* CChar::ParticleExternalData() {
  CParticleFxManager* const fx = ParticleFxOf(this);
  return fx != nullptr ? fx->GetExternalData().get() : nullptr;
}

const rstl::intrusive_ptr< CParticleExternalData >& CChar::GetParticleExternalData() const {
  if (const CParticleFxManager* const fx = ParticleFxOf(this)) {
    return fx->GetExternalData();
  }
  static const rstl::intrusive_ptr< CParticleExternalData > skNone;
  return skNone;
}

void CChar::SetSubCharacterIdx(int idx) {
  if (idx >= 0 && idx < mInfo->GetSubCharCount() && idx != mSubCharacter) {
    SelectSubCharacter_Internal(idx, mInfo->GetAbsContext().mNodes->GetNodeIdByName(CCharValues::skSubCharVarName));
  }
}

bool CChar::SelectSubCharacter(const CGuid& id) {
  if (RenderOf(this) == nullptr) {
    return false;
  }
  const int idx = mInfo->GetSubCharIdxById(id);
  if (idx < 0) {
    return false;
  }
  SetSubCharacterIdx(idx);
  return true;
}

bool CChar::SelectSubCharacterByName(const CStringHashedCase& name) {
  const int idx = mInfo->GetSubCharIdxByName(name);
  if (idx < 0) {
    return false;
  }
  SetSubCharacterIdx(idx);
  return true;
}

bool CChar::SelectSubCharacterByCRC32(uint crc) {
  const int idx = mInfo->GetSubCharIdxByCRC32(crc);
  if (idx < 0) {
    return false;
  }
  SetSubCharacterIdx(idx);
  return true;
}

bool CChar::EnableAuxModel(int model, bool enable) {
  CCharRender* const render = RenderOf(this);
  return render != nullptr && render->EnableAuxModel(*this, model, enable);
}

void CChar::SelectSkinByIdx_Internal(int idx, uint node) {
  if (CCharRender* const render = RenderOf(this)) {
    Pose()->SetDwordValue(node, idx);
    render->SetSelectedModelIdx(*this, idx);
  }
}

bool CChar::SelectModelByIdx(int model) {
  if (model < mInfo->GetModelCount()) {
    SelectSkinByIdx_Internal(model, mInfo->GetAbsContext().mNodes->GetNodeIdByName(CCharValues::skSkinVarName));
    return true;
  }
  return false;
}

void CChar::UpdateRenderBounds() {
  if (const CCharRender* const render = RenderOf(this)) {
    if (CAnimRenderBounds* const bounds = render->RenderBounds()) {
      bounds->Update(this);
    }
  }
}

bool CChar::HasNotifyEvents() const {
  const CActionData* const events = mInfo->GetEvents();
  return events != nullptr && events->HasUserEvents();
}

bool CChar::HasScriptEvents() const {
  const CActionData* const events = mInfo->GetEvents();
  return events != nullptr && events->HasScriptEvents();
}

bool CChar::HasEffects() const {
  const CActionData* const events = mInfo->GetEvents();
  return events != nullptr && (events->HasSounds() || events->HasParticles());
}

rstl::optional_object< int > CChar::GetSelectedModelIdx() const {
  if (const CCharRender* const render = RenderOf(this)) {
    const int model = render->GetSelectedModelIdx();
    return IntIf(model >= 0, model);
  }
  return {};
}

const char* CChar::GetModelNameByIdx(int model) {
  if (model >= 0 && model < mInfo->GetModelCount()) {
    const CPooledName& name = mInfo->GetModel(model).mName;
    if (name.IsValid()) {
      return name.c_str();
    }
  }
  return "";
}

bool CChar::AreEffectsDeletable() const {
  const CParticleFxManager* const fx = ParticleFxOf(this);
  return fx == nullptr || fx->IsDeletable();
}

CActorInfoProxy* CChar::ActorInfoProxy() { return ActorInfo()->mProxy; }

void CChar::InitActorInfoProxy(CActorInfoProxy* proxy) { ActorInfo()->SetActorProxy(*this, proxy); }

void CChar::DestroyUserEventSignals() {}

bool CChar::KeepOnlyDeathEffects() {
  CParticleFxManager* const fx = ParticleFxOf(this);
  return fx != nullptr && fx->KeepOnlyDeathEffects();
}

bool CChar::ClearRenderProxy() {
  if (CCharRender* const render = RenderOf(this)) {
    render->ClearRenderProxy();
  }
  return true;
}

void CChar::SelectParamDatabase_Internal(int idx, uint node) {
  if (idx >= 0 && idx < mInfo->GetAnimParamCount()) {
    Pose()->SetDwordValue(node, idx);
    Graph()->SetParamDatabase(mInfo->GetAnimParams(idx).mDatabase.get());
  }
}

const void* CChar::SelectParamDatabaseByIdx(int idx) {
  if (const CAnimGraph* const graph = GraphOf(this)) {
    if (idx >= 0 && idx < mInfo->GetAnimParamCount()) {
      SelectParamDatabase_Internal(idx,
                                   mInfo->GetAbsContext().mNodes->GetNodeIdByName(CCharValues::skAnimParamVarName));
    }
    return graph->GetParamDatabase();
  }
  return nullptr;
}

int CChar::GetActiveParamDatabaseIdx() const {
  if (const CAnimGraph* const graph = GraphOf(this)) {
    for (int i = 0; i < mInfo->GetAnimParamCount(); ++i) {
      if (mInfo->GetAnimParams(i).mDatabase.get() == graph->GetParamDatabase()) {
        return i;
      }
    }
  }
  return -1;
}

const void* CChar::GetParameterNodeByIdx(int idx) {
  // The game lets the first number that is too high through as well.
  return idx >= 0 && idx <= mInfo->GetAnimParamCount() ? &mInfo->GetAnimParams(idx) : nullptr;
}

const void* CChar::SelectParamDatabaseBySubCharName_Deprecated(const CStringHashedCase& name) {
  if (const CCharInfo::SSubChar* const found = mInfo->GetSubCharByName(name)) {
    const rstl::optional_object< int > idx = found->FindComplexIntVarByHash(CCharValues::skAnimParamVarName.GetHash());
    if (idx.valid()) {
      return SelectParamDatabaseByIdx(*idx);
    }
    return Graph()->GetParamDatabase();
  }
  return nullptr;
}

SSharedNotifyData* CChar::UseSharedNotifyData() {
  if (CEventData* const events = EventsOf(this)) {
    SSharedNotifyData* const shared = events->Signals().GetSharedData();
    return shared != nullptr ? shared : events->Signals().AllocSharedData();
  }
  return nullptr;
}

rstl::intrusive_ptr< CCharSolver > CChar::GetProceduralByHash(uint name) const { return GetPose().GetProceduralByHash(name); }

rstl::intrusive_ptr< CCharSolver > CChar::GetProcedural(const CStringHashedCase& name) const {
  return GetPose().GetProcedural(name);
}

bool CChar::AddProcedural(const rstl::intrusive_ptr< CCharSolver >& solver) {
  if (solver.get() != nullptr) {
    Pose()->Ext().AddProcedural(solver);
    return true;
  }
  return false;
}

static inline CCharDebugData* DebugDataOf(CChar* chr) { return chr != nullptr ? chr->ActorInfo()->DebugData() : nullptr; }

bool CChar::EnableRagdoll(bool enable) {
  if (CCharDebugData* const data = DebugDataOf(this)) {
    data->mRagdoll = enable;
  }
  return true;
}

void CChar::SetDebugName(const char* name) {
  if (CCharDebugData* const data = DebugDataOf(this)) {
    data->mName = name;
  }
}

void CChar::SetOwnerEntityAreaAssetId(const CObjectId& id) {
  if (CEventData* const events = EventsOf(this)) {
    events->SetAreaAssetId(id);
  }
}

const CObjectId& CChar::GetOwnerEntityAreaAssetId() const {
  const CEventData* const events = EventsOf(this);
  return events != nullptr && events->GetAreaAssetId().valid() ? *events->GetAreaAssetId() : CObjectId::Invalid();
}

CAnimChannel* CChar::ChannelByName(const CStringHashedCase& name) {
  if (const CCharInfo::SChannel* const channel = mInfo->GetChannelByName(name)) {
    const ushort idx = channel->x0_;
    if (idx < Graph()->GetChannelCount()) {
      return Graph()->GetChannel(idx);
    }
  }
  return nullptr;
}

rstl::optional_object< int > CChar::GetChannelIdxByName(const CStringHashedCase& name) const {
  if (const CCharInfo::SChannel* const channel = mInfo->GetChannelByName(name)) {
    return static_cast< int >(static_cast< ushort >(channel->x0_));
  }
  return {};
}

CTime32 CChar::FindTimeOfUserEvent_Deprecated(uint event) {
  if (const CGraphAnim* const anim = MainAnimOf(this)) {
    return CGraphAnim::FindTimeOfUserEvent_Deprecated(*this, anim, event);
  }
  return CTime32::sInvalid;
}

CTransform4f CChar::GetModelToWorld() const {
  const NGame::SObjectInfo& info = GetPose().GetObjectInfo();
  const CTransform4f xf = ScaleAxes(info.mTransform, info.mScale);
  if (GetPose().HasCharToLocal()) {
    return xf * const_cast< CChar* >(this)->Pose()->CharToLocal().BuildTransform();
  }
  return xf;
}

CVector3f CChar::GetOffset(int node) const { return (GetModelToWorld() * GetAbsTransform(node)).GetTranslation(); }

CTransform4f CChar::GetTransform(int node) const { return GetModelToWorld() * GetAbsTransform(node); }

CTransform4f CChar::GetAbsTransform(int node) const {
  return node != -1 ? GetPose().GetAbsTransform(node) : CTransform4f::skIdentity;
}

CTransform4f CChar::GetLegacyTransform(int node) const {
  CTransform4f xf = GetAbsTransform(node);
  if (const CTransform4f* const inverse = mInfo->GetRenderContext().GetLegacyAbsInv(node)) {
    xf = xf.MultiplyRotation(*inverse);
  }
  return xf;
}

CCharExtData::CCharExtData(const CCharConstruct& construct)
: mId(__atomic_add_fetch(&sLastId, 1, __ATOMIC_ACQ_REL)), mInfo(*construct.mInfo), mOwnerId(construct.mOwner), mDebugData(0), mProxy(nullptr) {
  mDebugData = construct.PtrOffset(this, construct.mStateData);
}

CCharExtData::~CCharExtData() {
  if (CActorInfoProxy* const proxy = mProxy) {
    mProxy = nullptr;
    CMemoryPooled::FreePooled(proxy);
  }
}

void CCharExtData::InitCharacter(CChar&) {}

void CCharExtData::SetActorProxy(CChar& chr, CActorInfoProxy* proxy) {
  CActorInfoProxy* const old = mProxy;
  if (old == proxy) {
    return;
  }
  mProxy = proxy;
  if (old != nullptr) {
    CMemoryPooled::FreePooled(old);
  }
  if (CParticleFxManager* const fx = chr.ParticleFx()) {
    fx->SetActorProxy(proxy);
  }
}

CCharDebugData::CCharDebugData(CCharConstruct& construct) : mName(construct.mDebugName), mRagdoll(false), x9_(false) {}

CCharDebugData::~CCharDebugData() {}
