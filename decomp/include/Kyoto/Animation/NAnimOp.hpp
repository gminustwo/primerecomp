#pragma once

#include "types.h"

class CAnimDecompContext;
class CAnimFragData;
class CChar;
class CTransform4f;
namespace NAnimComp {
struct SSolveContext;
struct SStreamInst;
union STweenAddr;
} // namespace NAnimComp

// A character's file has little programs: how to get from the values of its animations to the pose, how to set its
// variables, how to unpack streams. Each step is a number and what it needs; each function here does one and returns
// where the next one is, or null at the end.
class CAnimRenderDataRef;
class CSkinnedModelSceneNodeProxy;

namespace NAnimOp {

typedef const uchar* (*FOp)(const uchar*, void*, void*);
typedef void (*FDequantOp)(CAnimDecompContext*, void*, const ushort*);

// What is before the lists of fragments that the steps get. The names of the fields are guesses.
struct SRelContext {
  CChar* mChar;
  const float* mBase; // the first pose, which the values of the animations are relative to
  CAnimFragData** mDefaults;
};
CHECK_SIZEOF(SRelContext, 0x18);
struct SAbsContext {
  CChar* mChar;
  const float* mBase;
  CAnimFragData** mDefaults;
  void* mTo; // the fragment with the bones that are worked out, and the one with their parents
  void* mFrom;
};
CHECK_SIZEOF(SAbsContext, 0x28);

CTransform4f* dst_transform(CAnimFragData** frags, ushort node);
const CTransform4f* get_transform(CAnimFragData** frags, ushort node);

const uchar* done_func(const uchar* op, void* a, void* b);

const uchar* frag_copy_std(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* frag_copy_base(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* frag_ptr_std(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* frag_ptr_base(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* context_base_rel_ptr(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* rel_bone_std(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* rel_bone_no_scale(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_context_frag_ptrs(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_bone_rel(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_bone_rel_base(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_bone_rel_inv_scale(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_bone_rel_inv_scale_base(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_bone_rel_extract_inv_scale(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_bone_rel_extract_inv_scale_base(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_bone_root(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_bone_root_base(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_blend_space(const uchar* op, CAnimFragData** to, CAnimFragData** from);
const uchar* abs_anchor(const uchar* op, CAnimFragData** to, CAnimFragData** from);

// The second one is the character, the third one the value where they get one.
const uchar* vars_set_value_uint32(const uchar* op, void* chr, void* value);
const uchar* vars_set_value_bool(const uchar* op, void* chr, void* value);
const uchar* vars_set_complex(const uchar* op, void* chr, void* value);
const uchar* vars_set_complex_pass_through(const uchar* op, void* chr, void* value);
const uchar* complex_sub_character_scale(const uchar* op, void* chr, void* value);
const uchar* complex_select_skin(const uchar* op, void* chr, void* value);
const uchar* complex_select_anim_param(const uchar* op, void* chr, void* value);
const uchar* complex_select_sub_char(const uchar* op, void* chr, void* value);

// Runs a program with one of the lists below.
void solve_op_stream(const void* functions, const uchar* op, void* a, void* b);

// Each reads the next numbers of some of a track's values: how many, then how far each is from the one before.
void dquant_rot_gen(CAnimDecompContext* context, void* values, const ushort* set);
void dquant_trans_gen(CAnimDecompContext* context, void* values, const ushort* set);
void dquant_scale_gen(CAnimDecompContext* context, void* values, const ushort* set);
void dquant_int32_and_real32_gen(CAnimDecompContext* context, void* values, const ushort* set);
void dquant_bits(CAnimDecompContext* context, void* values, const ushort* set);

float anim_sqrt_32_inl(float x);
float anim_inv_sqrt_32_inl(float x);
extern float (*sSqrtFunc)(float);
extern float (*sInvSqrtFunc)(float);

// Rotations are w, x, y, z here.
void anim_vec_lerp(float* out, const float* from, float* to, float t);
void anim_rot_lerp(float* out, const float* from, float* to, float t);
void anim_rot_lerp2(float* out, const float* from, float* to, float t); // for those far apart

// A value between two frames.
void tween_rot(NAnimComp::STweenAddr addr, float time, const NAnimComp::SStreamInst* stream, float* out);
void tween_vec3(NAnimComp::STweenAddr addr, float time, const NAnimComp::SStreamInst* stream, float* out);
void tween_real32(NAnimComp::STweenAddr addr, float time, const NAnimComp::SStreamInst* stream, float* out);
void tween_int32(NAnimComp::STweenAddr addr, float time, const NAnimComp::SStreamInst* stream, int* out);

const uchar* tween_real32_op(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags);
const uchar* tween_int32_op(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags);
const uchar* tween_bool_words_op(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags);
const uchar* tween_update_move(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags);
const uchar* tween_solve(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags);
const uchar* tween_rot_for_coords(const uchar* op, NAnimComp::SSolveContext* context, float* out);
const uchar* tween_scale_for_coords(const uchar* op, NAnimComp::SSolveContext* context, float* out);
const uchar* tween_trans_for_coords(const uchar* op, NAnimComp::SSolveContext* context, float* out);
const uchar* tween_coords_op(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags);
const uchar* tween_coords_no_scale_op(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags);

extern const FDequantOp sDequantOpSet[6]; // by NAnimComp::ETrackKind
extern const FOp sTweenFuncSet[7];
extern const FOp sRelFuncSet[5];
extern const FOp sAbsFuncSet[17];
extern const FOp sVarsFuncSet[5];
extern const FOp sComplexFuncSet[5];
extern const FOp sRenderFuncSet[4];

// What the operations for a model's node need.
struct SRenderProxyUpdateContext {
  CChar* mChar;
  const CTransform4f* mModelToWorld;
  const CAnimRenderDataRef* mData;
};

const uchar* update_render_proxies(const uchar* op, SRenderProxyUpdateContext* ctx, CSkinnedModelSceneNodeProxy* node);
const uchar* set_custom_var_int32(const uchar* op, SRenderProxyUpdateContext* ctx, CSkinnedModelSceneNodeProxy* node);
const uchar* set_custom_var_real32(const uchar* op, SRenderProxyUpdateContext* ctx, CSkinnedModelSceneNodeProxy* node);

} // namespace NAnimOp
