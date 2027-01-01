#pragma once

#include "Kyoto/Animation/CActionStream.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "types.h"

class CChar;
class CCharPose;
class CFxInst;
class CFxManager;
class CTime32;
class CToken;

// What the events of animations do: small programs that start, move and stop effects and sounds. Each operation reads
// what it needs from the program, goes on with the one after it and returns what that returns. The names of types,
// fields and the operations' numbers are guesses.
namespace NFxOp {

struct SFxContext {
  inline SFxContext(CFxManager* manager, CChar* chr, int anim)
  : mManager(manager), mInst(nullptr), mPose(nullptr), mChar(chr), mData(nullptr), mDt(nullptr), mEffect(nullptr)
  , mAnim(anim) {}
  inline SFxContext() {}

  CFxManager* mManager;
  CFxInst* mInst;
  CCharPose* mPose;
  CChar* mChar;
  void* mData; // the instance's
  const CTime32* mDt;
  CToken* mEffect;
  int mAnim; // the graph's node that it's from
  int mEffectIdx;
  CTransform4f mTransform;
};
CHECK_SIZEOF(SFxContext, 0x70);

typedef int (*FConstructFx)(const uchar* ops, SFxContext* ctx, void* data);
typedef int (*FConditional)(const uchar* ops, CChar* chr, void* data);
typedef int (*FSignalFx)(const uchar* ops, SFxContext* ctx, CFxManager* manager);
typedef int (*FRefInst)(CFxInst* inst, int anim);
typedef int (*FDestructInst)(CFxManager* manager, const uchar* ops, CFxInst* inst);

extern const FActionOp sActionFuncSet[8];
extern const FConditional sConditionalSet[3];
extern const FSignalFx sSignalFxSet[5];
extern const FRefInst sRefInstOpSet[2];
extern const FConstructFx sConstructFxSet[32];
extern const FDestructInst sDestructInstOpSet[4];

enum EConstructFx : uchar {
  kCF_ParticleStop = 0x14,
  kCF_AudioStop = 0x19,
};

int char_filterset_bool_op(const uchar* ops, CChar* chr, void* data);
int weight_bool_op(const uchar* ops, CChar* chr, void* data);
int true_bool_op(const uchar* ops, CChar* chr, void* data);

const int signal_conditional_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event);
const int signal_compound_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event);
const int signal_user_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event);
const int signal_script_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event);
const int signal_particle_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event);
const int particle_stop_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event);
const int signal_audio_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event);
const int audio_stop_op(const CActionStream* action, CChar& chr, const SQueuedEvent& event);

int construct_time_ref(const uchar* ops, SFxContext* ctx, void* data);
int construct_anim_ref(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_actor(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_anchor(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_actor_audio(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_bone_location(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_bone(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_append_comp_offset(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_offset_rot(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_offset_trans(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_scale(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_rot_clear(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_keep_only_scale(const uchar* ops, SFxContext* ctx, void* data);
int construct_xform_orthonormalize(const uchar* ops, SFxContext* ctx, void* data);
int spline_construct(const uchar* ops, SFxContext* ctx, void* data);
int spline_volume_eval(const uchar* ops, SFxContext* ctx, void* data);
int spline_pitchbend_eval(const uchar* ops, SFxContext* ctx, void* data);
int destruct_maya_spline(CFxManager* manager, const uchar* ops, CFxInst* inst);

EActionOpType find_actionop_idx(FActionOp function);

void EnableAudioSignals(bool enable);
bool GetAudioSignalEnabled();
void EnableParticlesSignals(bool enable);
bool GetParticleSignalEnabled();

// The game inlines these; the names are guesses.
template < typename T >
inline T Read(const uchar* ops) {
  T value;
  __builtin_memcpy(&value, ops, sizeof(T));
  return value;
}
inline int RunNext(const uchar* ops, SFxContext* ctx, void* data) { return sConstructFxSet[*ops](ops + 1, ctx, data); }

} // namespace NFxOp
