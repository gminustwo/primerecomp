#include "Kyoto/Animation/NAnimOp.hpp"

#include "Kyoto/Animation/CAnimCompStreamObj.hpp"
#include "Kyoto/Animation/CAnimFragData.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Animation/NAnimComp.hpp"
#include "Kyoto/Graphics/CSkinnedModelSceneNodeProxy.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Animation/CCoordsNoScale.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

extern "C" void* memcpy(void* to, const void* from, size_t size);

namespace NAnimOp {

template < typename T >
static inline const T& Arg(const uchar* op, int offset) {
  return *reinterpret_cast< const T* >(op + offset);
}

// The lists of the finished pose and of the one before have different contexts, but they start the same.
static inline SRelContext& RelContext(CAnimFragData** frags) { return *reinterpret_cast< SRelContext** >(frags)[-1]; }
static inline SAbsContext& AbsContext(CAnimFragData** frags) { return *reinterpret_cast< SAbsContext** >(frags)[-1]; }

// The value of a node, which is 16 bits here. Step is how many bytes there are from one to the next.
template < typename T, int Step >
static inline T* Value(CAnimFragData* const* frags, ushort node) {
  return reinterpret_cast< T* >(static_cast< char* >(frags[node & 0x1f]->GetData()) + (node >> 5) * Step);
}

template < typename T >
static inline T* At(void* data, ushort offset) {
  return reinterpret_cast< T* >(static_cast< char* >(data) + offset * 8);
}

static inline const CCoordsNoScale& Base(const SRelContext& context, ushort offset) {
  return *reinterpret_cast< const CCoordsNoScale* >(context.mBase + offset);
}
static inline const CCoordsNoScale& Base(const SAbsContext& context, ushort offset) {
  return *reinterpret_cast< const CCoordsNoScale* >(context.mBase + offset);
}

CTransform4f* dst_transform(CAnimFragData** frags, ushort node) { return Value< CTransform4f, 8 >(frags, node); }

const CTransform4f* get_transform(CAnimFragData** frags, ushort node) { return Value< CTransform4f, 8 >(frags, node); }

const uchar* done_func(const uchar*, void*, void*) { return nullptr; }

const uchar* frag_copy_std(const uchar* op, CAnimFragData** to, CAnimFragData** from) {
  memcpy(to[op[1]]->GetData(), from[op[0]]->GetData(), to[op[1]]->GetSize());
  return op + 2;
}

const uchar* frag_copy_base(const uchar* op, CAnimFragData** to, CAnimFragData**) {
  memcpy(to[op[1]]->GetData(), RelContext(to).mDefaults[op[0]]->GetData(), to[op[1]]->GetSize());
  return op + 2;
}

const uchar* frag_ptr_std(const uchar* op, CAnimFragData** to, CAnimFragData** from) {
  to[op[1]] = from[op[0]];
  return op + 2;
}

const uchar* frag_ptr_base(const uchar* op, CAnimFragData** to, CAnimFragData**) {
  to[op[1]] = RelContext(to).mDefaults[op[0]];
  return op + 2;
}

const uchar* context_base_rel_ptr(const uchar* op, CAnimFragData** to, CAnimFragData**) {
  RelContext(to).mBase = static_cast< const float* >(RelContext(to).mDefaults[op[0]]->GetData());
  return op + 1;
}

static inline CQuaternion Multiply(const CQuaternion& a, const CQuaternion& b) {
  return CQuaternion(
      a.GetScalar() * b.GetScalar() - (a.AxisX() * b.AxisX() + a.AxisY() * b.AxisY() + a.AxisZ() * b.AxisZ()),
      a.AxisX() * b.GetScalar() + a.GetScalar() * b.AxisX() + a.AxisY() * b.AxisZ() - a.AxisZ() * b.AxisY(),
      a.AxisY() * b.GetScalar() + a.GetScalar() * b.AxisY() + a.AxisZ() * b.AxisX() - a.AxisX() * b.AxisZ(),
      a.AxisZ() * b.GetScalar() + a.GetScalar() * b.AxisZ() + a.AxisX() * b.AxisY() - a.AxisY() * b.AxisX());
}

const uchar* rel_bone_std(const uchar* op, CAnimFragData** to, CAnimFragData** from) {
  const CCoordsNoScale& base = Base(RelContext(to), Arg< ushort >(op, 0));
  const ushort node = Arg< ushort >(op, 2);
  const CCoords& value = *Value< CCoords, 8 >(from, node);
  *Value< CCoords, 8 >(to, node) = CCoords(Multiply(value.mRotation, base.GetRotation()), value.mScale,
                                           value.mTranslation + base.GetTranslation());
  return op + 4;
}

const uchar* rel_bone_no_scale(const uchar* op, CAnimFragData** to, CAnimFragData** from) {
  const CCoordsNoScale& base = Base(RelContext(to), Arg< ushort >(op, 0));
  const ushort node = Arg< ushort >(op, 2);
  const CCoordsNoScale& value = *Value< CCoordsNoScale, 4 >(from, node);
  *Value< CCoordsNoScale, 4 >(to, node) = CCoordsNoScale(Multiply(value.GetRotation(), base.GetRotation()),
                                                         value.GetTranslation() + base.GetTranslation());
  return op + 4;
}

const uchar* abs_context_frag_ptrs(const uchar* op, CAnimFragData** to, CAnimFragData**) {
  SAbsContext& context = AbsContext(to);
  context.mTo = to[op[0]]->GetData();
  context.mFrom = to[op[1]]->GetData();
  return op + 2;
}

// These work out the matrix of a bone in its parent's space. The scale is that of its columns, the inverse one, which
// takes back the parent's, that of its rows.
struct SRotation { // the parts of the matrix
  inline SRotation(const CQuaternion& q) {
    const float x2 = q.AxisX() + q.AxisX();
    const float y2 = q.AxisY() + q.AxisY();
    const float z2 = q.AxisZ() + q.AxisZ();
    const float wz = q.GetScalar() * z2;
    const float zz = q.AxisZ() * z2;
    const float xx = 1.f - q.AxisX() * x2;
    const float xy = x2 * q.AxisY();
    const float xz = x2 * q.AxisZ();
    const float yz = y2 * q.AxisZ();
    const float wx = q.GetScalar() * x2;
    const float wy = q.GetScalar() * y2;
    const float yy = q.AxisY() * y2;
    m00 = 1.f - yy - zz;
    m01 = xy - wz;
    m02 = xz + wy;
    m10 = xy + wz;
    m11 = xx - zz;
    m12 = yz - wx;
    m20 = xz - wy;
    m21 = wx + yz;
    m22 = xx - yy;
  }

  float m00, m01, m02, m10, m11, m12, m20, m21, m22;
};

static inline CTransform4f Build(const CQuaternion& rotation, const CVector3f& at) {
  const SRotation r(rotation);
  return CTransform4f(r.m00, r.m01, r.m02, at.GetX(), r.m10, r.m11, r.m12, at.GetY(), r.m20, r.m21, r.m22, at.GetZ());
}

static inline CTransform4f Build(const CCoords& coords) {
  const SRotation r(coords.mRotation);
  const CVector3f& s = coords.mScale;
  const CVector3f& at = coords.mTranslation;
  return CTransform4f(r.m00 * s.GetX(), r.m01 * s.GetY(), r.m02 * s.GetZ(), at.GetX(), r.m10 * s.GetX(),
                      r.m11 * s.GetY(), r.m12 * s.GetZ(), at.GetY(), r.m20 * s.GetX(), r.m21 * s.GetY(),
                      r.m22 * s.GetZ(), at.GetZ());
}

static inline CVector3f Invert(const CVector3f& scale) {
  return CVector3f(FastReciprocalF(scale.GetX()), FastReciprocalF(scale.GetY()), FastReciprocalF(scale.GetZ()));
}

static inline CTransform4f BuildInvScale(const CQuaternion& rotation, const CVector3f& at, const CVector3f& i) {
  const SRotation r(rotation);
  return CTransform4f(r.m00 * i.GetX(), r.m01 * i.GetX(), r.m02 * i.GetX(), at.GetX(), r.m10 * i.GetY(),
                      r.m11 * i.GetY(), r.m12 * i.GetY(), at.GetY(), r.m20 * i.GetZ(), r.m21 * i.GetZ(),
                      r.m22 * i.GetZ(), at.GetZ());
}

static inline CTransform4f BuildInvScale(const CCoords& coords, const CVector3f& i) {
  const SRotation r(coords.mRotation);
  const CVector3f& s = coords.mScale;
  const CVector3f& at = coords.mTranslation;
  return CTransform4f(
      r.m00 * (s.GetX() * i.GetX()), r.m01 * (s.GetY() * i.GetX()), r.m02 * (s.GetZ() * i.GetX()), at.GetX(),
      r.m10 * (s.GetX() * i.GetY()), r.m11 * (s.GetY() * i.GetY()), r.m12 * (s.GetZ() * i.GetY()), at.GetY(),
      r.m20 * (s.GetX() * i.GetZ()), r.m21 * (s.GetY() * i.GetZ()), r.m22 * (s.GetZ() * i.GetZ()), at.GetZ());
}

const uchar* abs_bone_rel(const uchar* op, CAnimFragData** to, CAnimFragData** from) {
  SAbsContext& context = AbsContext(to);
  CTransform4f& out = *At< CTransform4f >(context.mTo, Arg< ushort >(op, 0));
  const CTransform4f& parent = *At< CTransform4f >(context.mFrom, Arg< ushort >(op, 2));
  out = parent * Build(*Value< CCoords, 8 >(from, Arg< ushort >(op, 4)));
  return op + 6;
}

const uchar* abs_bone_rel_base(const uchar* op, CAnimFragData** to, CAnimFragData**) {
  SAbsContext& context = AbsContext(to);
  CTransform4f& out = *At< CTransform4f >(context.mTo, Arg< ushort >(op, 0));
  const CTransform4f& parent = *At< CTransform4f >(context.mFrom, Arg< ushort >(op, 2));
  const CCoordsNoScale& base = Base(context, Arg< ushort >(op, 4));
  out = parent * Build(base.GetRotation(), base.GetTranslation());
  return op + 6;
}

const uchar* abs_bone_rel_inv_scale(const uchar* op, CAnimFragData** to, CAnimFragData** from) {
  SAbsContext& context = AbsContext(to);
  CTransform4f& out = *At< CTransform4f >(context.mTo, Arg< ushort >(op, 0));
  const CTransform4f& parent = *At< CTransform4f >(context.mFrom, Arg< ushort >(op, 2));
  out = parent * BuildInvScale(*Value< CCoords, 8 >(from, Arg< ushort >(op, 4)),
                               Invert(Value< CCoords, 8 >(from, Arg< ushort >(op, 6))->mScale));
  return op + 8;
}

const uchar* abs_bone_rel_inv_scale_base(const uchar* op, CAnimFragData** to, CAnimFragData** from) {
  SAbsContext& context = AbsContext(to);
  CTransform4f& out = *At< CTransform4f >(context.mTo, Arg< ushort >(op, 0));
  const CTransform4f& parent = *At< CTransform4f >(context.mFrom, Arg< ushort >(op, 2));
  const CCoordsNoScale& base = Base(context, Arg< ushort >(op, 4));
  out = parent * BuildInvScale(base.GetRotation(), base.GetTranslation(),
                               Invert(Value< CCoords, 8 >(from, Arg< ushort >(op, 6))->mScale));
  return op + 8;
}

const uchar* abs_bone_rel_extract_inv_scale(const uchar* op, CAnimFragData** to, CAnimFragData** from) {
  SAbsContext& context = AbsContext(to);
  CTransform4f& out = *At< CTransform4f >(context.mTo, Arg< ushort >(op, 0));
  const CTransform4f& parent = *At< CTransform4f >(context.mFrom, Arg< ushort >(op, 2));
  out = parent * BuildInvScale(*Value< CCoords, 8 >(from, Arg< ushort >(op, 4)), Invert(parent.ExtractAxisScale()));
  return op + 6;
}

const uchar* abs_bone_rel_extract_inv_scale_base(const uchar* op, CAnimFragData** to, CAnimFragData**) {
  SAbsContext& context = AbsContext(to);
  CTransform4f& out = *At< CTransform4f >(context.mTo, Arg< ushort >(op, 0));
  const CTransform4f& parent = *At< CTransform4f >(context.mFrom, Arg< ushort >(op, 2));
  const CCoordsNoScale& base = Base(context, Arg< ushort >(op, 4));
  out = parent * BuildInvScale(base.GetRotation(), base.GetTranslation(), Invert(parent.ExtractAxisScale()));
  return op + 6;
}

const uchar* abs_bone_root(const uchar* op, CAnimFragData** to, CAnimFragData** from) {
  *At< CTransform4f >(AbsContext(to).mTo, Arg< ushort >(op, 2)) =
      Value< CCoords, 8 >(from, Arg< ushort >(op, 0))->BuildTransform();
  return op + 4;
}

const uchar* abs_bone_root_base(const uchar* op, CAnimFragData** to, CAnimFragData**) {
  SAbsContext& context = AbsContext(to);
  const CCoordsNoScale& base = Base(context, Arg< ushort >(op, 0));
  *At< CTransform4f >(context.mTo, Arg< ushort >(op, 2)) = base.GetRotation().BuildTransform4f(base.GetTranslation());
  return op + 4;
}

const uchar* abs_blend_space(const uchar* op, CAnimFragData** to, CAnimFragData**) {
  SAbsContext& context = AbsContext(to);
  *At< CTransform4f >(context.mTo, Arg< ushort >(op, 0)) =
      *CCharPose::GetValue< CTransform4f, 8 >(to, context.mChar->Pose()->GetAnchorBlendNode());
  return op + 2;
}

const uchar* abs_anchor(const uchar* op, CAnimFragData** to, CAnimFragData**) {
  const CCharPose& pose = *AbsContext(to).mChar->Pose();
  const ushort node = Arg< ushort >(op, 0);
  CTransform4f& out = *Value< CTransform4f, 8 >(to, node);
  if (node == ushort(pose.GetActiveAnchor())) {
    out = CTransform4f(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f);
  } else {
    out = *CCharPose::GetValue< CTransform4f, 8 >(to, pose.GetBlendSpaceNode()) *
          Value< CTransform4f, 8 >(to, Arg< ushort >(op, 2))->GetInverse();
  }
  return op + 4;
}

const uchar* vars_set_value_uint32(const uchar* op, void* chr, void*) {
  *static_cast< CChar* >(chr)->Pose()->GetValue< uint, 4 >(Arg< uint >(op, 0)) = Arg< uint >(op, 5);
  return op + 9;
}

const uchar* vars_set_value_bool(const uchar* op, void* chr, void*) {
  const uint node = Arg< uint >(op, 0);
  CCharPose::SetBit(static_cast< CChar* >(chr)->Pose()->GetSpace(node >> 21 & 7), node, (op[5] & 1) != 0);
  return op + 6;
}

const uchar* vars_set_complex(const uchar* op, void* chr, void*) {
  const uchar* const value = op + 5;
  const uchar* const next = value + op[4];
  return sComplexFuncSet[*next](next + 1, chr, const_cast< uchar* >(value));
}

const uchar* vars_set_complex_pass_through(const uchar* op, void* chr, void* value) {
  return sComplexFuncSet[*op](op + 1, chr, value);
}

const uchar* update_render_proxies(const uchar* op, SRenderProxyUpdateContext* ctx, CSkinnedModelSceneNodeProxy* node) {
  node->SetTransform(*ctx->mModelToWorld);
  node->SetCharRenderData(*ctx->mData);
  return op;
}

const uchar* set_custom_var_int32(const uchar* op, SRenderProxyUpdateContext* ctx, CSkinnedModelSceneNodeProxy* node) {
  const NMaterialInstance::CVariableBindingKey& key = *reinterpret_cast< const NMaterialInstance::CVariableBindingKey* >(op + 4);
  int value;
  ctx->mChar->GetInt32Value(*reinterpret_cast< const int* >(op), value);
  node->AddMaterialVariableData(NMaterialInstance::CVariableData(key, value));
  return op + 12;
}

const uchar* set_custom_var_real32(const uchar* op, SRenderProxyUpdateContext* ctx, CSkinnedModelSceneNodeProxy* node) {
  const NMaterialInstance::CVariableBindingKey& key = *reinterpret_cast< const NMaterialInstance::CVariableBindingKey* >(op + 4);
  float value;
  ctx->mChar->GetReal32Value(*reinterpret_cast< const int* >(op), value);
  node->AddMaterialVariableData(NMaterialInstance::CVariableData(key, value));
  return op + 12;
}

const uchar* complex_sub_character_scale(const uchar* op, void* chr, void* value) {
  const float scale = *static_cast< const float* >(value);
  if (scale != 1.f) {
    CCharPose& pose = *static_cast< CChar* >(chr)->Pose();
    pose.CharToLocal() = CCoords(CQuaternion::sNoRotation, CVector3f(scale, scale, scale), CVector3f::skZeroVector);
    pose.SetHasCharToLocal(true);
  } else {
    static_cast< CChar* >(chr)->Pose()->SetHasCharToLocal(false);
  }
  return op + 4;
}

const uchar* complex_select_skin(const uchar* op, void* chr, void* value) {
  static_cast< CChar* >(chr)->SelectSkinByIdx_Internal(*static_cast< const int* >(value), Arg< uint >(op, 0));
  return op + 4;
}

const uchar* complex_select_anim_param(const uchar* op, void* chr, void* value) {
  static_cast< CChar* >(chr)->SelectParamDatabase_Internal(*static_cast< const int* >(value), Arg< uint >(op, 0));
  return op + 4;
}

const uchar* complex_select_sub_char(const uchar* op, void* chr, void* value) {
  static_cast< CChar* >(chr)->SelectSubCharacter_Internal(*static_cast< const int* >(value), Arg< uint >(op, 0));
  return op + 4;
}

void solve_op_stream(const void* functions, const uchar* op, void* a, void* b) {
  do {
    op = static_cast< const FOp* >(functions)[*op](op + 1, a, b);
  } while (op != nullptr);
}

// A number with fewer bits than 32, the highest one its sign.
static inline int ReadNumber(CAnimDecompContext* context, uint bits, uint shift) {
  return int(uint(context->Bits().ReadBits(int(bits))) << shift) >> shift;
}

void dquant_rot_gen(CAnimDecompContext* context, void* values, const ushort* set) {
  NAnimComp::SRotationValue* value = static_cast< NAnimComp::SRotationValue* >(values);
  const uint count = *set;
  for (uint i = 0; i < count; ++i) {
    value += *++set;
    value->mFrom[0] = value->mTo[0];
    value->mFrom[1] = value->mTo[1];
    value->mFrom[2] = value->mTo[2];
    value->mFromNegative = value->mToNegative;
    value->mTo[0] = 0;
    value->mTo[1] = 0;
    value->mTo[2] = 0;
    const uint flags = uint(context->Bits().ReadBits(2));
    uint order = value->mOrder;
    value->mFar = flags & 1;
    value->mToNegative = flags >> 1;
    do {
      const uint axis = order & 3;
      order >>= 2;
      value->mTo[axis] = ReadNumber(context, value->mBits, value->mShift);
    } while (order != 0);
  }
}

static inline void DequantVectors(CAnimDecompContext* context, void* values, const ushort* set) {
  NAnimComp::SVectorValue* value = static_cast< NAnimComp::SVectorValue* >(values);
  const uint count = *set;
  for (uint i = 0; i < count; ++i) {
    value += *++set;
    value->mFrom[0] = value->mTo[0];
    value->mFrom[1] = value->mTo[1];
    value->mFrom[2] = value->mTo[2];
    value->mTo[0] = 0;
    value->mTo[1] = 0;
    value->mTo[2] = 0;
    uint order = value->mOrder;
    do {
      const uint axis = order & 3;
      order >>= 2;
      value->mTo[axis] = ReadNumber(context, value->mBits, value->mShift);
    } while (order != 0);
  }
}

void dquant_trans_gen(CAnimDecompContext* context, void* values, const ushort* set) {
  DequantVectors(context, values, set);
}

void dquant_scale_gen(CAnimDecompContext* context, void* values, const ushort* set) {
  DequantVectors(context, values, set);
}

void dquant_int32_and_real32_gen(CAnimDecompContext* context, void* values, const ushort* set) {
  NAnimComp::SNumberValue* value = static_cast< NAnimComp::SNumberValue* >(values);
  const uint count = *set;
  for (uint i = 0; i < count; ++i) {
    value += *++set;
    const uint bits = uint(context->Bits().ReadBits(value->mBits));
    value->mFrom = value->mTo;
    value->mTo = int(bits << (value->mShift & 0x1f)) >> (value->mShift & 0x1f);
  }
}

void dquant_bits(CAnimDecompContext* context, void* values, const ushort* set) {
  NAnimComp::SBoolValues& words = *static_cast< NAnimComp::SBoolValues* >(values);
  const uint count = *set;
  uint bits = uint(context->Bits().ReadBits(int(count)));
  if (count != 0) {
    const ushort* const places = words.GetPlaces();
    uint at = 0;
    for (uint i = 0; i < count; ++i) {
      at += *++set;
      const uint place = places[at];
      const uint bit = place >> 10;
      uint& word = words.GetValues()[place & 0x3ff];
      word = (word & ~(1u << (bit & 0x1f))) | (bits & 1) << (bit & 0x1f);
      bits >>= 1;
    }
  }
}

float anim_sqrt_32_inl(float x) { return __builtin_sqrtf(x); }

float anim_inv_sqrt_32_inl(float x) { return 1.f / __builtin_sqrtf(x); }

void anim_vec_lerp(float* out, const float* from, float* to, float t) {
  out[0] = from[0] + (to[0] - from[0]) * t;
  out[1] = from[1] + (to[1] - from[1]) * t;
  out[2] = from[2] + (to[2] - from[2]) * t;
}

static inline void Normalize(float* out, float w, float x, float y, float z) {
  const float scale = sInvSqrtFunc(w * w + x * x + y * y + z * z);
  out[0] = w * scale;
  out[1] = x * scale;
  out[2] = y * scale;
  out[3] = z * scale;
}

void anim_rot_lerp(float* out, const float* from, float* to, float t) {
  const float w = from[0] + (to[0] - from[0]) * t;
  const float x = from[1] + (to[1] - from[1]) * t;
  const float y = from[2] + (to[2] - from[2]) * t;
  const float z = from[3] + (to[3] - from[3]) * t;
  Normalize(out, w, x, y, z);
}

void anim_rot_lerp2(float* out, const float* from, float* to, float t) {
  if (from[0] * to[0] + from[1] * to[1] + from[2] * to[2] + from[3] * to[3] < -1.f / 512.f) {
    to[0] = -to[0];
    to[1] = -to[1];
    to[2] = -to[2];
    to[3] = -to[3];
  }
  float middle[4];
  Normalize(middle, from[0] + (to[0] - from[0]) * 0.5f, from[1] + (to[1] - from[1]) * 0.5f,
            from[2] + (to[2] - from[2]) * 0.5f, from[3] + (to[3] - from[3]) * 0.5f);
  if (t < 0.5f) {
    const float part = t + t;
    Normalize(out, from[0] + part * (middle[0] - from[0]), from[1] + part * (middle[1] - from[1]),
              from[2] + part * (middle[2] - from[2]), from[3] + part * (middle[3] - from[3]));
  } else if (t > 0.5f) {
    const float part = (t - 0.5f) + (t - 0.5f);
    Normalize(out, middle[0] + part * (to[0] - middle[0]), middle[1] + part * (to[1] - middle[1]),
              middle[2] + part * (to[2] - middle[2]), middle[3] + part * (to[3] - middle[3]));
  } else {
    out[0] = middle[0];
    out[1] = middle[1];
    out[2] = middle[2];
    out[3] = middle[3];
  }
}

// What a rotation's w is, from the other three.
static inline float GetW(const float* rot, uint negative) {
  const float w = sSqrtFunc(1.f - (rot[1] * rot[1] + rot[2] * rot[2] + rot[3] * rot[3]));
  return __builtin_bit_cast(float, __builtin_bit_cast(uint, w) | negative << 31);
}

void tween_rot(NAnimComp::STweenAddr addr, float time, const NAnimComp::SStreamInst* stream, float* out) {
  const NAnimComp::STrack& track = stream->mInfo->GetTrack(addr.mTrack);
  const NAnimComp::SKey& key = stream->GetKey(track, addr.mValue);
  const NAnimComp::SRotationValue& value = stream->GetValues< NAnimComp::SRotationValue >(track)[addr.mValue];
  const float from = static_cast< float >(key.mFrom);
  const float unit = 1.f / static_cast< float >(1 << (value.mFraction & 0x1f));
  out[1] = unit * static_cast< float >(value.mFrom[0]);
  out[2] = unit * static_cast< float >(value.mFrom[1]);
  out[3] = unit * static_cast< float >(value.mFrom[2]);
  out[0] = GetW(out, value.mFromNegative);
  if (from != time) {
    float to[4];
    to[1] = unit * static_cast< float >(value.mTo[0]);
    to[2] = unit * static_cast< float >(value.mTo[1]);
    to[3] = unit * static_cast< float >(value.mTo[2]);
    to[0] = GetW(to, value.mToNegative);
    const float t = (time - from) * key.mRate;
    if (value.mFar) {
      anim_rot_lerp2(out, out, to, t);
    } else {
      anim_rot_lerp(out, out, to, t);
    }
  }
}

void tween_vec3(NAnimComp::STweenAddr addr, float time, const NAnimComp::SStreamInst* stream, float* out) {
  const NAnimComp::STrack& track = stream->mInfo->GetTrack(addr.mTrack);
  const NAnimComp::SKey& key = stream->GetKey(track, addr.mValue);
  const NAnimComp::SVectorValue& value = stream->GetValues< NAnimComp::SVectorValue >(track)[addr.mValue];
  const float from = static_cast< float >(key.mFrom);
  const float unit = 1.f / static_cast< float >(1 << (value.mFraction & 0x1f));
  out[0] = unit * static_cast< float >(value.mFrom[0]);
  out[1] = unit * static_cast< float >(value.mFrom[1]);
  out[2] = unit * static_cast< float >(value.mFrom[2]);
  if (from != time) {
    float to[3];
    to[0] = unit * static_cast< float >(value.mTo[0]);
    to[1] = unit * static_cast< float >(value.mTo[1]);
    to[2] = unit * static_cast< float >(value.mTo[2]);
    anim_vec_lerp(out, out, to, (time - from) * key.mRate);
  }
}

static inline float TweenReal32(NAnimComp::STweenAddr addr, float time, const NAnimComp::SStreamInst* stream) {
  const NAnimComp::STrack& track = stream->mInfo->GetTrack(addr.mTrack);
  const NAnimComp::SKey& key = stream->GetKey(track, addr.mValue);
  const NAnimComp::SNumberValue& value = stream->GetValues< NAnimComp::SNumberValue >(track)[addr.mValue];
  const float from = static_cast< float >(key.mFrom);
  const float unit = 1.f / static_cast< float >(1 << (value.mFraction & 0x1f));
  float result = unit * static_cast< float >(value.mFrom);
  if (from != time) {
    result += (time - from) * key.mRate * (unit * static_cast< float >(value.mTo) - result);
  }
  return result;
}

static inline int TweenInt32(NAnimComp::STweenAddr addr, float time, const NAnimComp::SStreamInst* stream) {
  const NAnimComp::STrack& track = stream->mInfo->GetTrack(addr.mTrack);
  const NAnimComp::SKey& key = stream->GetKey(track, addr.mValue);
  const NAnimComp::SNumberValue& value = stream->GetValues< NAnimComp::SNumberValue >(track)[addr.mValue];
  return static_cast< float >(key.mTo) == time ? value.mTo : value.mFrom;
}

void tween_real32(NAnimComp::STweenAddr addr, float time, const NAnimComp::SStreamInst* stream, float* out) {
  *out = TweenReal32(addr, time, stream);
}

void tween_int32(NAnimComp::STweenAddr addr, float time, const NAnimComp::SStreamInst* stream, int* out) {
  *out = TweenInt32(addr, time, stream);
}

// How many, the first one's place, then where each value is.
const uchar* tween_real32_op(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags) {
  const uint count = Arg< uchar >(op, 0);
  ushort node = Arg< ushort >(op, 1);
  op += 3;
  for (uint i = 0; i < count; ++i) {
    const NAnimComp::STweenAddr addr = Arg< NAnimComp::STweenAddr >(op, 0);
    op += sizeof(NAnimComp::STweenAddr);
    *Value< float, 4 >(frags, node) =
        addr.mChanges ? TweenReal32(addr, context->mFrameTime, context->mStream)
                      : reinterpret_cast< const float* >(context->mStream->mInfo->mConsts)[addr.mConst];
    node += 0x20;
  }
  return op;
}

const uchar* tween_int32_op(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags) {
  const uint count = Arg< uchar >(op, 0);
  ushort node = Arg< ushort >(op, 1);
  op += 3;
  for (uint i = 0; i < count; ++i) {
    const NAnimComp::STweenAddr addr = Arg< NAnimComp::STweenAddr >(op, 0);
    op += sizeof(NAnimComp::STweenAddr);
    *Value< int, 4 >(frags, node) = addr.mChanges ? TweenInt32(addr, context->mFrameTime, context->mStream)
                                                  : int(context->mStream->mInfo->mConsts[addr.mConst]);
    node += 0x20;
  }
  return op;
}

const uchar* tween_bool_words_op(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags) {
  const NAnimComp::SStreamInst* const stream = context->mStream;
  const NAnimComp::SBoolValues& values =
      *stream->GetValues< NAnimComp::SBoolValues >(stream->mInfo->GetTrack(Arg< uchar >(op, 1)));
  op += 2;
  const uint count = values.mWordCount;
  for (uint i = 0; i < values.mWordCount; ++i) {
    const ushort place = Arg< ushort >(op, int(i * sizeof(ushort)));
    uint& word = static_cast< uint* >(frags[place & 0x3f]->GetData())[place >> 6];
    word = (word & ~values.GetMasks()[i]) | values.GetValues()[i];
  }
  return op + count * sizeof(ushort);
}

const uchar* tween_update_move(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags) {
  NAnimComp::SStreamInst* const stream = context->mStream;
  if (stream != nullptr && stream->mHasMove) {
    NAnimComp::SMoveInst* const move = stream->Move();
    if (context->mOnlyStart) {
      move->SetFrom(frags);
    } else {
      move->Update(context->mLoops - stream->mLoops, frags);
    }
  }
  return op;
}

// First how long the rest of the program is.
const uchar* tween_solve(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags) {
  NAnimComp::SStreamInst* const stream = context->mStream;
  const float time = context->mTime * stream->mInfo->GetRate();
  if (int(time) < int(stream->mFrame)) {
    stream->InitFrames();
  }
  while (time >= static_cast< float >(stream->mFrame + 1)) {
    stream->DequantFrame();
  }
  const uchar* const next = op + 2;
  if (stream->mTime == time && stream->mLoops == context->mLoops) {
    return next + Arg< ushort >(op, 0);
  }
  context->mFrameTime = time;
  solve_op_stream(sTweenFuncSet, next, context, frags);
  context->mObj->Pose()->SetUpdateFlags(CCharPose::kUF_Apply);
  stream->mLoops = context->mLoops;
  stream->mTime = time;
  return nullptr;
}

static inline const float* GetConst(const NAnimComp::SSolveContext* context, uint idx) {
  return reinterpret_cast< const float* >(context->mStream->mInfo->mConsts + idx);
}

const uchar* tween_rot_for_coords(const uchar* op, NAnimComp::SSolveContext* context, float* out) {
  const NAnimComp::STweenAddr addr = Arg< NAnimComp::STweenAddr >(op, 0);
  if (addr.mChanges) {
    tween_rot(addr, context->mFrameTime, context->mStream, out);
  } else {
    const float* const from = GetConst(context, addr.mConst);
    out[0] = from[0];
    out[1] = from[1];
    out[2] = from[2];
    out[3] = from[3];
  }
  return op + sizeof(NAnimComp::STweenAddr);
}

const uchar* tween_scale_for_coords(const uchar* op, NAnimComp::SSolveContext* context, float* out) {
  const NAnimComp::STweenAddr addr = Arg< NAnimComp::STweenAddr >(op, 0);
  if (addr.mChanges) {
    if (addr.mUniform) {
      tween_real32(addr, context->mFrameTime, context->mStream, out);
      out[1] = out[0];
      out[2] = out[0];
    } else {
      tween_vec3(addr, context->mFrameTime, context->mStream, out);
    }
  } else {
    const float* const from = GetConst(context, addr.mConst);
    out[0] = from[0];
    if (addr.mUniform) {
      out[1] = out[0];
      out[2] = out[0];
    } else {
      out[1] = from[1];
      out[2] = from[2];
    }
  }
  out[0] += 1.f;
  out[1] += 1.f;
  out[2] += 1.f;
  return op + sizeof(NAnimComp::STweenAddr);
}

const uchar* tween_trans_for_coords(const uchar* op, NAnimComp::SSolveContext* context, float* out) {
  const NAnimComp::STweenAddr addr = Arg< NAnimComp::STweenAddr >(op, 0);
  if (addr.mChanges) {
    tween_vec3(addr, context->mFrameTime, context->mStream, out);
  } else {
    const float* const from = GetConst(context, addr.mTranslationConst);
    out[0] = from[0];
    out[1] = from[1];
    out[2] = from[2];
  }
  return op + sizeof(NAnimComp::STweenAddr);
}

const uchar* tween_coords_op(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags) {
  const uint count = Arg< uchar >(op, 0);
  ushort node = Arg< ushort >(op, 1);
  op += 3;
  for (uint i = 0; i < count; ++i) {
    float* const out = Value< float, 8 >(frags, node);
    op = tween_rot_for_coords(op, context, out);
    op = tween_scale_for_coords(op, context, out + 4);
    op = tween_trans_for_coords(op, context, out + 7);
    node += 5 << 5;
  }
  return op;
}

const uchar* tween_coords_no_scale_op(const uchar* op, NAnimComp::SSolveContext* context, CAnimFragData** frags) {
  const uint count = Arg< uchar >(op, 0);
  ushort node = Arg< ushort >(op, 1);
  op += 3;
  for (uint i = 0; i < count; ++i) {
    float* const out = Value< float, 4 >(frags, node);
    op = tween_rot_for_coords(op, context, out);
    op = tween_trans_for_coords(op, context, out + 4);
    node += 7 << 5;
  }
  return op;
}

#define OP(f) reinterpret_cast< FOp >(f)
const FDequantOp sDequantOpSet[6] = {dquant_rot_gen, dquant_trans_gen,            dquant_scale_gen,
                                     dquant_bits,    dquant_int32_and_real32_gen, dquant_int32_and_real32_gen};
float (*sSqrtFunc)(float) = anim_sqrt_32_inl;
float (*sInvSqrtFunc)(float) = anim_inv_sqrt_32_inl;
const FOp sTweenFuncSet[7] = {done_func,
                              OP(tween_solve),
                              OP(tween_coords_op),
                              OP(tween_coords_no_scale_op),
                              OP(tween_bool_words_op),
                              OP(tween_update_move),
                              OP(tween_real32_op)};
const FOp sRelFuncSet[5] = {OP(context_base_rel_ptr), OP(frag_ptr_std), OP(rel_bone_std), OP(rel_bone_no_scale),
                            done_func};
const FOp sAbsFuncSet[17] = {OP(frag_ptr_std),
                             OP(frag_ptr_base),
                             OP(context_base_rel_ptr),
                             OP(abs_context_frag_ptrs),
                             OP(abs_bone_rel),
                             OP(abs_bone_rel_base),
                             OP(abs_bone_rel_inv_scale),
                             OP(abs_bone_rel_inv_scale_base),
                             OP(abs_bone_rel_extract_inv_scale),
                             OP(abs_bone_rel_extract_inv_scale_base),
                             OP(abs_bone_root),
                             OP(abs_blend_space),
                             OP(abs_bone_root_base),
                             OP(abs_anchor),
                             OP(frag_copy_std),
                             OP(frag_copy_base),
                             done_func};
const FOp sVarsFuncSet[5] = {vars_set_value_uint32, vars_set_value_bool, vars_set_complex,
                             vars_set_complex_pass_through, done_func};
const FOp sRenderFuncSet[4] = {done_func, OP(update_render_proxies), OP(set_custom_var_real32), OP(set_custom_var_int32)};
const FOp sComplexFuncSet[5] = {complex_select_skin, complex_select_anim_param, complex_select_sub_char,
                                complex_sub_character_scale, done_func};
#undef OP

} // namespace NAnimOp
