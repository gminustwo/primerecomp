#include "Kyoto/Animation/NFxOp.hpp"

#include "Kyoto/Animation/CActionData.hpp"
#include "Kyoto/Animation/CActionStream.hpp"
#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CAnimSignalEvent.hpp"
#include "Kyoto/Animation/CAudioFxManager.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/CEventData.hpp"
#include "Kyoto/Animation/CEventId.hpp"
#include "Kyoto/Animation/CParticleFxManager.hpp"
#include "Kyoto/Animation/SNodeRef.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/new.hpp"

namespace NFxOp {

static uchar sParticleSignals = 1;
static uchar sAudioSignals = 1;

int char_filterset_bool_op(const uchar* ops, CChar* chr, void* data) {
  const uchar subCharacter = chr->GetSubCharacterIdx();
  const uint count = *ops++;
  for (ulong i = 0; i < count; ++i) {
    if (ops[i] == subCharacter) {
      return 1;
    }
  }
  return 0;
}

int weight_bool_op(const uchar* ops, CChar* chr, void* data) {
  const float value = float(chr->GetRandom().GetSeed() & 0xfffffff) * CRandom16::skRangeMult;
  return !(Read< float >(ops) < value);
}

int true_bool_op(const uchar* ops, CChar* chr, void* data) { return 1; }

static inline void RunAction(const CEventData* events, short action, CChar& chr, const SQueuedEvent& event) {
  if (const CActionStream* const stream = events->GetActions()->GetAction(action)) {
    stream->Run(chr, event);
  }
}

const int signal_conditional_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event) {
  if (const CEventData* const events = chr.EventData()) {
    if (sConditionalSet[*action->GetData(1)](action->GetData(5), &chr, nullptr) != 0) {
      RunAction(events, action->Get< short >(3), chr, event);
    }
  }
  return -1;
}

const int signal_compound_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event) {
  if (const CEventData* const events = chr.EventData()) {
    for (ulong i = 0; i < *action->GetData(1); ++i) {
      RunAction(events, action->Get< short >(2 + int(i) * 2), chr, event);
    }
  }
  return -1;
}

const int signal_user_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event) {
  if (CEventData* const events = chr.EventData()) {
    CAnimSignalEvent& signals = events->Signals();
    const CAnimUserNotify notify(signals.GetSharedData(), *action->GetData(5), action->Get< int >(1), action->Get< int >(9),
                                 action->Get< int >(13));
    signals.SignalUser(notify);
  }
  return -1;
}

const int signal_script_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event) {
  if (CEventData* const events = chr.EventData()) {
    CAnimSignalEvent& signals = events->Signals();
    const CAnimScriptNotify notify(signals.GetSharedData(), *action->GetData(1), action->Get< uint >(9),
                                   action->Get< uint >(5), action->Get< uint >(13));
    signals.SignalScript(notify);
  }
  return -1;
}

const int signal_particle_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event) {
  CParticleFxManager* const manager = chr.EventData()->ParticleFx();
  if (manager != nullptr && (manager->GetEnabled() & sParticleSignals) != 0) {
    SFxContext ctx(manager, &chr, event.mAnim);
    return sSignalFxSet[*action->GetData(1)](action->GetData(2), &ctx, manager);
  }
  return -1;
}

const int particle_stop_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event) {
  if (CParticleFxManager* const manager = chr.EventData()->ParticleFx()) {
    manager->StopInstances(action->Get< short >(1));
  }
  return -1;
}

const int signal_audio_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event) {
  CAudioFxManager* const manager = chr.EventData()->AudioFx();
  if (manager != nullptr && (manager->GetEnabled() & sAudioSignals) != 0) {
    SFxContext ctx(manager, &chr, event.mAnim);
    return sConstructFxSet[*action->GetData(1)](action->GetData(2), &ctx, manager);
  }
  return -1;
}

const int audio_stop_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event) {
  if (CAudioFxManager* const manager = chr.EventData()->AudioFx()) {
    manager->StopInstances(action->Get< short >(1));
  }
  return -1;
}

int construct_time_ref(const uchar* ops, SFxContext* ctx, void* data) {
  SNodeRefTime* const ref = static_cast< SNodeRefTime* >(ctx->mInst->GetRef());
  const float duration = Read< float >(ops);
  ref->mDuration = duration;
  ref->mLeft = duration;
  return RunNext(ops + 4, ctx, ctx->mData);
}

int construct_anim_ref(const uchar* ops, SFxContext* ctx, void* data) {
  ::new (ctx->mInst->GetRef()) SNodeRefAnim(int(reinterpret_cast< long >(data)));
  return RunNext(ops, ctx, ctx->mData);
}

// Where a node of the finished pose is.
static inline const CTransform4f& GetNode(const CCharPose& pose, uint node) {
  return *CCharPose::GetValue< CTransform4f, 8 >(pose.GetSpace(CCharPose::kS_Absolute), node);
}

int construct_xform_actor(const uchar* ops, SFxContext* ctx, void* data) {
  const NGame::SObjectInfo& info = ctx->mPose->GetObjectInfo();
  CCoords* const coords = static_cast< CCoords* >(ctx->mData);
  const CVector3f& scale = info.mScale;
  CTransform4f& xf = ctx->mTransform;
  if (ops[0] == 0) {
    xf = CTransform4f(scale.GetX() * xf.Get(0, 0), scale.GetX() * xf.Get(0, 1), scale.GetX() * xf.Get(0, 2), xf.Get(0, 3),
                      scale.GetY() * xf.Get(1, 0), scale.GetY() * xf.Get(1, 1), scale.GetY() * xf.Get(1, 2), xf.Get(1, 3),
                      scale.GetZ() * xf.Get(2, 0), scale.GetZ() * xf.Get(2, 1), scale.GetZ() * xf.Get(2, 2), xf.Get(2, 3));
  }
  xf.SetTranslation(CVector3f(scale.GetX() * xf.Get(0, 3), scale.GetY() * xf.Get(1, 3), scale.GetZ() * xf.Get(2, 3)));
  xf = info.mTransform * xf;
  *coords = CCoords::Convert(xf);
  return RunNext(ops + 1, ctx, coords);
}

int construct_xform_anchor(const uchar* ops, SFxContext* ctx, void* data) {
  const CCharPose& pose = *ctx->mPose;
  const ushort node = Read< ushort >(ops);
  if (node == ushort(pose.GetActiveAnchor())) {
    ctx->mTransform = CTransform4f::skIdentity;
  } else {
    ctx->mTransform = GetNode(pose, pose.GetBlendSpaceNode()) * GetNode(pose, node).GetQuickInverse();
  }
  return RunNext(ops + 2, ctx, nullptr);
}

int construct_xform_actor_audio(const uchar* ops, SFxContext* ctx, void* data) {
  const NGame::SObjectInfo& info = ctx->mPose->GetObjectInfo();
  const CTransform4f& xf = ctx->mTransform;
  CVector3f* const position = static_cast< CVector3f* >(ctx->mData);
  *position = info.mTransform * CVector3f(xf.Get(0, 3) * info.mScale.GetX(), xf.Get(1, 3) * info.mScale.GetY(),
                                          xf.Get(2, 3) * info.mScale.GetZ());
  return RunNext(ops, ctx, ctx->mInst);
}

int construct_xform_bone_location(const uchar* ops, SFxContext* ctx, void* data) {
  const CTransform4f& node = GetNode(*ctx->mPose, Read< ushort >(ops));
  ctx->mTransform = CTransform4f(1.f, 0.f, 0.f, node.Get(0, 3), 0.f, 1.f, 0.f, node.Get(1, 3), 0.f, 0.f, 1.f, node.Get(2, 3));
  return RunNext(ops + 2, ctx, nullptr);
}

int construct_xform_bone(const uchar* ops, SFxContext* ctx, void* data) {
  ctx->mTransform = GetNode(*ctx->mPose, Read< ushort >(ops));
  return RunNext(ops + 2, ctx, nullptr);
}

int construct_xform_append_comp_offset(const uchar* ops, SFxContext* ctx, void* data) {
  ctx->mTransform.SetTranslation(ctx->mTransform * *reinterpret_cast< const CVector3f* >(ops));
  return RunNext(ops + 12, ctx, data);
}

int construct_xform_offset_rot(const uchar* ops, SFxContext* ctx, void* data) {
  CCoords* const coords = static_cast< CCoords* >(data);
  coords->mRotation = CQuaternion::Multiply(coords->mRotation, *reinterpret_cast< const CQuaternion* >(ops));
  return RunNext(ops + 16, ctx, coords);
}

int construct_xform_offset_trans(const uchar* ops, SFxContext* ctx, void* data) {
  CCoords* const coords = static_cast< CCoords* >(data);
  coords->mTranslation = coords->Transform(*reinterpret_cast< const CVector3f* >(ops));
  return RunNext(ops + 12, ctx, coords);
}

int construct_xform_scale(const uchar* ops, SFxContext* ctx, void* data) {
  CCoords* const coords = static_cast< CCoords* >(data);
  const float scale = Read< float >(ops);
  const CVector3f& now = coords->mScale;
  coords->mScale = CVector3f(scale * now.GetX(), scale * now.GetY(), scale * now.GetZ());
  return RunNext(ops + 4, ctx, coords);
}

int construct_xform_rot_clear(const uchar* ops, SFxContext* ctx, void* data) {
  ctx->mTransform.SetRotation(CMatrix3f::skIdentity);
  return RunNext(ops, ctx, data);
}

int construct_xform_keep_only_scale(const uchar* ops, SFxContext* ctx, void* data) {
  CTransform4f& xf = ctx->mTransform;
  const CVector3f scale = xf.ExtractAxisScale();
  xf = CTransform4f(scale.GetX(), 0.f, 0.f, xf.Get(0, 3), 0.f, scale.GetY(), 0.f, xf.Get(1, 3), 0.f, 0.f, scale.GetZ(),
                    xf.Get(2, 3));
  return RunNext(ops, ctx, data);
}

int construct_xform_orthonormalize(const uchar* ops, SFxContext* ctx, void* data) {
  ctx->mTransform.Orthonormalize();
  return RunNext(ops, ctx, data);
}

int spline_construct(const uchar* ops, SFxContext* ctx, void* data) {
  const uint size = Read< uint >(ops + 1);
  const uchar* const from = ops + 5;
  void* const to = reinterpret_cast< char* >(ctx->mInst) + ops[0];
  CMemoryInStream in(from, size);
  ::new (to) CMayaSpline(in, nullptr);
  return RunNext(from + size, ctx, data);
}

static inline const CMayaSpline& GetSpline(const uchar* ops, const CFxInst* inst) {
  return *reinterpret_cast< const CMayaSpline* >(reinterpret_cast< const char* >(inst) + ops[0]);
}

int spline_volume_eval(const uchar* ops, SFxContext* ctx, void* data) {
  CAudioFxInst* const inst = static_cast< CAudioFxInst* >(data);
  inst->Handle().SetVolume(GetSpline(ops, inst).EvaluateAt(inst->GetTime(), nullptr));
  return RunNext(ops + 1, ctx, inst);
}

int spline_pitchbend_eval(const uchar* ops, SFxContext* ctx, void* data) {
  CAudioFxInst* const inst = static_cast< CAudioFxInst* >(data);
  inst->Handle().SetPitchBend(GetSpline(ops, inst).EvaluateAt(inst->GetTime(), nullptr));
  return RunNext(ops + 1, ctx, inst);
}

int destruct_maya_spline(CFxManager* manager, const uchar* ops, CFxInst* inst) {
  reinterpret_cast< CMayaSpline* >(reinterpret_cast< char* >(inst) + ops[0])->~CMayaSpline();
  sDestructInstOpSet[ops[1]](manager, ops + 2, inst);
  return 1;
}

EActionOpType find_actionop_idx(FActionOp function) {
  for (int i = 0; i < 8; ++i) {
    if (sActionFuncSet[i] == function) {
      return EActionOpType(i);
    }
  }
  return EActionOpType(-1);
}

void EnableAudioSignals(bool enable) { sAudioSignals = enable; }

bool GetAudioSignalEnabled() { return sAudioSignals; }

void EnableParticlesSignals(bool enable) { sParticleSignals = enable; }

bool GetParticleSignalEnabled() { return sParticleSignals; }

const FActionOp sActionFuncSet[8] = {signal_particle_op, signal_audio_op, signal_user_op,     signal_script_op,
                                     particle_stop_op,   audio_stop_op,   signal_compound_op, signal_conditional_op};
const FConditional sConditionalSet[3] = {char_filterset_bool_op, weight_bool_op, true_bool_op};
const FSignalFx sSignalFxSet[5] = {CParticleFxManager::StopPrior_Func, CParticleFxManager::ResumePrior_Func,
                                   CParticleFxManager::UsePrior_Func, CParticleFxManager::KillPrior_Func,
                                   CParticleFxManager::IgnorePrior_Func};
const FRefInst sRefInstOpSet[2] = {SNodeRefAnim::AddRef_Func, SNodeRefTime::AddRef_Func};
const FConstructFx sConstructFxSet[32] = {
    CFxManager::GetResourceStd_Func,
    CParticleFxManager::NewInstance_Func,
    SNodeRefAnim::ConstructRef_Func,
    SNodeRefTime::ConstructRef_Func,
    CParticleFxInst::ConstructEffect_Func,
    construct_xform_bone,
    construct_xform_anchor,
    construct_xform_bone_location,
    construct_xform_rot_clear,
    construct_xform_keep_only_scale,
    construct_xform_orthonormalize,
    construct_xform_actor,
    construct_xform_actor_audio,
    construct_xform_offset_rot,
    construct_xform_offset_trans,
    construct_xform_scale,
    construct_xform_append_comp_offset,
    SNodeRefAnim::Update_Func,
    SNodeRefTime::Update_Func,
    CParticleFxInst::UpdateEffect_Func,
    CParticleFxInst::Stop_Func,
    CAudioFxManager::NewInstance_Func,
    CAudioFxInst::Play2dSound_Func,
    CAudioFxInst::Play3dSound_Func,
    CAudioFxInst::UpdateEffect_Func,
    CAudioFxInst::Stop_Func,
    CAudioFxInst::UpdatePosition_Func,
    spline_volume_eval,
    spline_pitchbend_eval,
    spline_construct,
    CAudioFxInst::SetMinMax_Func,
    CFxManager::GetResourceFromSet_Func,
};
const FDestructInst sDestructInstOpSet[4] = {CParticleFxInst::Destruct_Func, SNodeRefAnim::Destruct_Func,
                                             CAudioFxInst::Destruct_Func, destruct_maya_spline};

} // namespace NFxOp
