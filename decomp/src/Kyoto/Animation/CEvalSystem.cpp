#include "Kyoto/Animation/CEvalSystem.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Animation/CAnimTime.hpp"
#include "Kyoto/Animation/CEvalMemBuilder.hpp"
#include "Kyoto/Materials/CAnimatedUVMaterialData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

using NEval::CEvalTimeContext;

// The number tells where in the data something is, in words. What is above that depends on the function.
static inline uint DataIndex(uint idx) { return idx & 0xfff; }

template < typename T >
static inline T* DataAt(CEvalDataContext* context, uint idx) {
  return reinterpret_cast< T* >(context->mWords + DataIndex(idx));
}

static inline void Eval(const CEvalId& id, CEvalDataContext* context, void* out) {
  CEvalId::sEvalSet[id.mType](id.mIdx, context, out);
}

// In whole parts of a frame.
static inline double RoundTime(double time) {
  return CAnimTime::skInternalAnimPrecisionInv *
         __builtin_floor(CAnimTime::skInternalAnimPrecision * time + 0.5);
}

static inline double FastMax(double a, double b) { return a - b >= 0.0 ? a : b; }
static inline double FastMin(double a, double b) { return a - b >= 0.0 ? b : a; }

void CEvalId::GetValueIdxBit(uint idx, CEvalDataContext* context, uchar* out) {
  *out = (context->mWords[DataIndex(idx)] >> (idx >> 12 & 0x1f)) & 1;
}

void CEvalId::GetValueIdxU32(uint idx, CEvalDataContext* context, uint* out) {
  const uint* const in = DataAt< uint >(context, idx);
  const uint count = idx >> 12;
  for (uint i = 0; i < count; ++i) {
    out[i] = in[i];
  }
}

void CEvalId::CalcAnimUV(uint idx, CEvalDataContext* context, SAnimUvTransform* out) {
  const NEval::CEvalAnimUv& data = *DataAt< NEval::CEvalAnimUv >(context, idx);
  float offsetU;
  float offsetV;
  float scaleU;
  float scaleV;
  float rotation;
  Eval(data.mOffsetU, context, &offsetU);
  Eval(data.mOffsetV, context, &offsetV);
  Eval(data.mScaleU, context, &scaleU);
  Eval(data.mScaleV, context, &scaleV);
  Eval(data.mRotation, context, &rotation);
  CTransform4f::TextureTransform2x4(&out->m[0][0], offsetU, offsetV, scaleU, scaleV, rotation);
}

void CEvalId::GetIdentityTransform(uint, CEvalDataContext*, SAnimUvTransform* out) {
  out->MakeIdentity();
}

void CEvalId::CalcAnimUV_UTransOnly(uint idx, CEvalDataContext* context, SAnimUvTransform* out) {
  out->MakeIdentity();
  Eval(*DataAt< CEvalId >(context, idx), context, &out->m[0][3]);
}

void CEvalId::UpdateSecondsToNative(uint idx, CEvalDataContext* context, double seconds) {
  const CEvalId& id = *DataAt< CEvalId >(context, idx);
  sTimeSet[id.mType](id.mIdx, context,
                     CAnimTime::skNativePrecisionInv *
                         __builtin_floor(CAnimTime::skNativePrecisionScale_60 * seconds + 0.5));
}

void CEvalId::UpdateMultiple(uint idx, CEvalDataContext* context, double time) {
  const int* const data = DataAt< int >(context, idx);
  const CEvalId* const ids = reinterpret_cast< const CEvalId* >(data + 1);
  for (int i = 0; i < *data; ++i) {
    sTimeSet[ids[i].mType](ids[i].mIdx, context, time);
  }
}

void CEvalId::UpdateTimeContext(uint idx, CEvalDataContext* context, double time) {
  CEvalTimeContext& data = *DataAt< CEvalTimeContext >(context, idx);
  const double now = data.mTime + RoundTime(data.mRate * time);
  data.mTime = now;
  data.mLoops = int(data.mDurationInv * now);
  data.mPhaseTime = now - data.mDuration * data.mLoops;
}

void CEvalId::SolveAnimReal(uint idx, CEvalDataContext* context) {
  const uint* const data = DataAt< uint >(context, idx); // a CEvalSampleReal
  const CEvalTimeContext& time =
      *reinterpret_cast< const CEvalTimeContext* >(context->mWords + int(data[1]));
  const float* const values = context->mHandles[uchar(data[3])]->GetData();
  const float now = time.mPhaseTime;
  const float whole = __builtin_floorf(now);
  const float part = now - whole;
  const float duration = time.mDuration;
  const float next = whole + 1.f - duration >= 0.f ? duration : whole + 1.f;
  reinterpret_cast< float* >(context->mWords)[int(data[0])] =
      (1.f - part) * values[int(__builtin_floorf(now))] + part * values[int(next)];
}

void CEvalId::SetTimeContext(uint idx, CEvalDataContext* context, double time) {
  CEvalTimeContext& data = *DataAt< CEvalTimeContext >(context, idx);
  const double now = RoundTime(data.mRate * time);
  data.mTime = now;
  data.mLoops = int(data.mDurationInv * now);
  data.mPhaseTime = now - data.mDuration * data.mLoops;
}

void CEvalId::SetTimePhase(uint idx, CEvalDataContext* context, double phase) {
  CEvalTimeContext& data = *DataAt< CEvalTimeContext >(context, idx);
  const double now = RoundTime(FastMin(FastMax(0.0, phase), 1.0) * data.mDuration);
  data.mTime = now;
  data.mPhaseTime = now;
}

void CEvalId::SolveAnimNearest(uint idx, CEvalDataContext* context) {
  const uint* const data = DataAt< uint >(context, idx); // a CEvalSampleReal
  const CEvalTimeContext& time =
      *reinterpret_cast< const CEvalTimeContext* >(context->mWords + int(data[1]));
  const float* const values = context->mHandles[uchar(data[3])]->GetData();
  reinterpret_cast< float* >(context->mWords)[int(data[0])] =
      values[int(__builtin_floorf(time.mPhaseTime + 0.5f))];
}

CEvalId::CEvalId(CInputStream& in) {
  const uint value = in.ReadUint32();
  *this = __builtin_bit_cast(CEvalId, value);
}

void CEvalId::PutTo(COutputStream& out) const { out.WriteUint32(__builtin_bit_cast(uint, *this)); }

void CEvalId::CalcAnimUV_UTransOnly_1Float(uint idx, CEvalDataContext* context, float* out) {
  Eval(*DataAt< CEvalId >(context, idx), context, out);
}

// Weak: the game reads the tables, our compiler would call their functions directly.
[[gnu::weak]] const CEvalId::TEvalFunc CEvalId::sEvalSet[5] = {
    reinterpret_cast< TEvalFunc >(GetValueIdxBit),
    reinterpret_cast< TEvalFunc >(GetValueIdxU32),
    reinterpret_cast< TEvalFunc >(CalcAnimUV),
    reinterpret_cast< TEvalFunc >(GetIdentityTransform),
    reinterpret_cast< TEvalFunc >(CalcAnimUV_UTransOnly),
};

[[gnu::weak]] const CEvalId::TTimeFunc CEvalId::sTimeSet[7] = {
    UpdateSecondsToNative,
    UpdateMultiple,
    UpdateTimeContext,
    reinterpret_cast< TTimeFunc >(SolveAnimReal),
    SetTimeContext,
    SetTimePhase,
    reinterpret_cast< TTimeFunc >(SolveAnimNearest),
};

CEvalSystem::CEvalSystem(CInputStream& in)
: mContext(NEW CEvalDataContext(in)), mUpdate(in), mSetTime(in), mSetPhase(in) {}

CEvalSystem::~CEvalSystem() {}

CEvalSystemInst::CEvalSystemInst() {}

CEvalSystemInst::~CEvalSystemInst() {}

void CEvalSystemInst::Init(const rstl::rc_ptr< CEvalSystem >& system) {
  mSystem = system;
  if (mSystem->mContext.get() != nullptr) {
    mSystem->mContext->CreateInstance(mContext);
  }
  mUpdate = mSystem->mUpdate;
  mSetTime = mSystem->mSetTime;
  mSetPhase = mSystem->mSetPhase;
}

bool CEvalSystemInst::Update(double dt) {
  CEvalId::sTimeSet[mUpdate.mType](mUpdate.mIdx, &mContext, dt);
  return true;
}

bool CEvalSystemInst::SetTime(double time) {
  CEvalId::sTimeSet[mSetTime.mType](mSetTime.mIdx, &mContext, time);
  return true;
}

bool CEvalSystemInst::SetPhase(double phase) {
  CEvalId::sTimeSet[mSetPhase.mType](mSetPhase.mIdx, &mContext, phase);
  return true;
}
