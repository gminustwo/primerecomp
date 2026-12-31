#include "Kyoto/Particles/CCustomMaterialDataDescription.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Materials/CMaterialColorData.hpp"
#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"

namespace NGraphicsMaterial {
EMaterialDataId MaterialDataIdFromFourCC(const CFourCC& type);
}

// The names in here are guesses.
namespace {

struct SMaterialDataLess {
  inline bool operator()(const CMaterialData* a, const CMaterialData* b) const { return a->GetId() < b->GetId(); }
  inline bool operator()(const CMaterialData* a, EMaterialDataId id) const { return a->GetId() < id; }
  inline bool operator()(EMaterialDataId id, const CMaterialData* b) const { return id < b->GetId(); }
};

// Its pieces lie behind it, in the same block of memory.
class CMaterialInstanceData_Block : public CMaterialInstanceData_MaterialDataInterface {
public:
  inline CMaterialInstanceData_Block(CMaterialData** data, CMaterialData** sorted, uint count)
  : CMaterialInstanceData_MaterialDataInterface(skUnknownMaterialId, TMaterialFlags())
  , mData(data)
  , mSorted(sorted)
  , mCount(count) {
    mDataMask = TMaterialDataMask();
    for (uint i = 0; i < mCount; ++i) {
      mDataMask.Add(TMaterialDataMask(mData[i]->GetId()));
    }
  }
  ~CMaterialInstanceData_Block() override {
    for (uint i = 0; i < mCount; ++i) {
      mData[i]->~CMaterialData();
    }
  }
  bool IsReady() const override {
    for (uint i = 0; i < mCount; ++i) {
      if (!mSorted[i]->IsReady()) {
        return false;
      }
    }
    return true;
  }
  const CMaterialData* GetMaterialData(EMaterialDataId id, EMaterialDataType type) const override {
    CMaterialData* const* const end = mSorted + mCount;
    CMaterialData* const* const it = rstl::binary_find(mSorted, end, id, SMaterialDataLess());
    if (it == end) {
      return nullptr;
    }
    return (*it)->GetType() == type ? *it : nullptr;
  }

  template < typename T >
  inline T& Data(uint i) const { return *static_cast< T* >(mData[i]); }

private:
  CMaterialData* const* mData; // in the order they were made
  CMaterialData* const* mSorted; // by their ids
  uint mCount;
};
CHECK_SIZEOF(CMaterialInstanceData_Block, 0x38);

template < typename T >
inline T* AlignTo8(void* ptr) {
  return reinterpret_cast< T* >((reinterpret_cast< ulong >(ptr) + 7) & ~7ul);
}

inline void Write(CColor4f& to, const CColor4f16& color) {
  to = CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha());
}

} // namespace

CCustomMaterialDataDescription::CCustomMaterialDataDescription(NEvaluator::EVarContext context, CBuildContext& ctx,
                                                               CInputStream& in)
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_CustomMaterialDataDescription)
, mRealCount(0)
, mVectorCount(0)
, mIntCount(0)
, mColorCount(0) {
  CAddVarBuilder* const builder = ctx.VarBuilder(context, 0xffff);
  mVariables.resize_uninitialized(in.ReadUint16());
  SVariable* variable = mVariables.data();
  mRealCount = in.ReadUint8();
  for (uint i = 0; i < mRealCount; ++i, ++variable) {
    IElement* const element = CParticleDataFactory::GetRealElement(ctx, in).get();
    variable->mAddress = builder->AddDefinedVar(context, NEvaluator::kVT_Real, builder->NewRealId(), element);
    variable->mPacking.InitFromStream(context, ctx, in);
  }
  mVectorCount = in.ReadUint8();
  for (uint i = 0; i < mVectorCount; ++i, ++variable) {
    IElement* const element = CParticleDataFactory::GetVectorElement(ctx, in).get();
    variable->mAddress = builder->AddDefinedVar(context, NEvaluator::kVT_Vector, builder->NewVectorId(), element);
    variable->mPacking.InitFromStream(context, ctx, in);
  }
  mIntCount = in.ReadUint8();
  for (uint i = 0; i < mIntCount; ++i, ++variable) {
    IElement* const element = CParticleDataFactory::GetIntElement(ctx, in).get();
    variable->mAddress = builder->AddDefinedVar(context, NEvaluator::kVT_Int, builder->NewIntId(), element);
    variable->mPacking.InitFromStream(context, ctx, in);
  }
  mColorCount = in.ReadUint8();
  for (uint i = 0; i < mColorCount; ++i, ++variable) {
    IElement* const element = CParticleDataFactory::GetColorElement(ctx, in, NEvaluator::EVarContext(-1)).get();
    variable->mAddress = builder->AddDefinedVar(context, NEvaluator::kVT_Color, builder->NewColorId(), element);
    variable->mPacking.InitFromStream(context, ctx, in);
  }
  if (context == NEvaluator::kVC_System && (mRealCount != 0 || mVectorCount != 0)) {
    SetUpMaterialColorDataForFloats(ctx);
  }
}

void CCustomMaterialDataDescription::SPackingData::InitFromStream(NEvaluator::EVarContext context, CBuildContext& ctx,
                                                                  CInputStream& in) {
  if (context == NEvaluator::kVC_System) {
    mId = NGraphicsMaterial::MaterialDataIdFromFourCC(CFourCC(__builtin_bswap32(in.ReadUint32())));
    mColor = in.ReadUint8();
    mColorComponent = in.ReadUint8();
  } else {
    mSlot = in.ReadUint8();
    mSlotComponent = in.ReadUint8();
    x2_ = in.ReadUint8();
  }
}

void CCustomMaterialDataDescription::SetUpMaterialColorDataForFloats(const CBuildContext& ctx) {
  uchar last = 0;
  const SVariable* variable = mVariables.data();
  for (uint i = 0; i < mRealCount; ++i, ++variable) {
    last = variable->mPacking.mColor < last ? last : variable->mPacking.mColor;
  }
  for (uint i = 0; i < mVectorCount; ++i, ++variable) {
    last = variable->mPacking.mColor < last ? last : variable->mPacking.mColor;
  }
  mSharedColors.resize_uninitialized(last + 1);
  variable = mVariables.data();
  for (uint i = 0; i < mRealCount; ++i, ++variable) {
    mSharedColors[variable->mPacking.mColor] = variable->mPacking.mId;
  }
  for (uint i = 0; i < mVectorCount; ++i, ++variable) {
    mSharedColors[variable->mPacking.mColor] = variable->mPacking.mId;
  }
}

CCustomMaterialDataDescription::~CCustomMaterialDataDescription() {}

void CCustomMaterialDataDescription::FinalizeRef(CBuildContext& ctx) {
  for (auto it = mVariables.begin(); it != mVariables.end(); ++it) {
    it->mAddress = ctx.FinalizeRef(it->mAddress, 0xffff);
  }
}

int CCustomMaterialDataDescription::CountNumInstancingSlots(const CBuildContext& ctx) const {
  uint count = 0;
  for (auto it = mVariables.begin(); it != mVariables.end(); ++it) {
    switch (it->mPacking.mSlot) {
    case 0:
      count = count > 1 ? count : 1;
      break;
    case 1:
      count = count > 2 ? count : 2;
      break;
    case 2:
      count = count > 3 ? count : 3;
      break;
    case 3:
      count = count > 4 ? count : 4;
      break;
    default:
      break;
    }
  }
  return int(count);
}

rstl::single_ptr< CMaterialInstanceData >
CCustomMaterialDataDescription::BuildUniformMaterialData(const NEvaluator::CVarContext& ctx,
                                                         const CMaterialInstanceData* material) const {
  static constexpr CColor4f skBlack(0.f, 0.f, 0.f, 1.f);
  rstl::single_ptr< CMaterialInstanceData > result;
  const uint count = mSharedColors.size() + mIntCount + mColorCount;
  if (count == 0) {
    return result;
  }
  const long size = long(mSharedColors.size()) * long(sizeof(CMaterialColorData)) +
                    long(count) * long(2 * sizeof(CMaterialData*)) + long(mIntCount) * long(sizeof(CMaterialIntData)) +
                    long(mColorCount) * long(sizeof(CMaterialColorData)) + long(sizeof(CMaterialInstanceData_Block)) +
                    5 * 7;
  void* const memory =
      CMemory::Alloc(size_t(size), IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8");
  CMaterialInstanceData_Block* const block = AlignTo8< CMaterialInstanceData_Block >(memory);
  CMaterialData** const data = AlignTo8< CMaterialData* >(block + 1);
  CMaterialData** const sorted = AlignTo8< CMaterialData* >(data + count);
  CMaterialColorData* const shared = AlignTo8< CMaterialColorData >(sorted + count);
  CMaterialIntData* const ints = AlignTo8< CMaterialIntData >(shared + mSharedColors.size());
  CMaterialColorData* const colors = AlignTo8< CMaterialColorData >(ints + mIntCount);

  uint next = 0;
  for (int i = 0; i < mSharedColors.size(); ++i, ++next) {
    const CColor4f* color = nullptr;
    if (material != nullptr) {
      color = material->GetColor(mSharedColors[i]);
    }
    data[next] = sorted[next] =
        ::new (static_cast< void* >(shared + i)) CMaterialColorData(mSharedColors[i], color == nullptr ? skBlack : *color);
  }
  const SVariable* variable = mVariables.data() + mRealCount + mVectorCount;
  for (uint i = 0; i < mIntCount; ++i, ++next, ++variable) {
    data[next] = sorted[next] = ::new (static_cast< void* >(ints + i)) CMaterialIntData(variable->mPacking.mId, 0);
  }
  for (uint i = 0; i < mColorCount; ++i, ++next, ++variable) {
    data[next] = sorted[next] =
        ::new (static_cast< void* >(colors + i)) CMaterialColorData(variable->mPacking.mId, skBlack);
  }
  rstl::sort(sorted, sorted + count, SMaterialDataLess());
  ::new (static_cast< void* >(block)) CMaterialInstanceData_Block(data, sorted, count);
  result.reset(static_cast< CMaterialInstanceData* >(memory)); // the block is aligned already
  return result;
}

void CCustomMaterialDataDescription::FillInUniformMaterialData(const NEvaluator::CVarContext& ctx,
                                                               CMaterialInstanceData& data) const {
  const CMaterialInstanceData_Block& block = static_cast< const CMaterialInstanceData_Block& >(data);
  const SVariable* variable = mVariables.data();
  for (uint i = 0; i < mRealCount; ++i, ++variable) {
    float* const color = reinterpret_cast< float* >(&block.Data< CMaterialColorData >(variable->mPacking.mColor).Color());
    color[variable->mPacking.mColorComponent] = ctx.Var< float >(variable->mAddress);
  }
  for (uint i = 0; i < mVectorCount; ++i, ++variable) {
    float* const color = reinterpret_cast< float* >(&block.Data< CMaterialColorData >(variable->mPacking.mColor).Color());
    const CVector3f& value = ctx.Var< CVector3f >(variable->mAddress);
    color[variable->mPacking.mColorComponent] = value.GetX();
    color[variable->mPacking.mColorComponent + 1] = value.GetY();
    color[variable->mPacking.mColorComponent + 2] = value.GetZ();
  }
  uint next = mSharedColors.size();
  for (uint i = 0; i < mIntCount; ++i, ++next, ++variable) {
    block.Data< CMaterialIntData >(next).SetValue(ctx.Var< int >(variable->mAddress));
  }
  for (uint i = 0; i < mColorCount; ++i, ++next, ++variable) {
    Write(block.Data< CMaterialColorData >(next).Color(), ctx.Var< CColor4f16 >(variable->mAddress));
  }
}

void CCustomMaterialDataDescription::FillInInstanceMaterialData(
    NEvaluator::CVarContext& ctx, int count, uint slotCount, int varCount, float* vars,
    vector_pooled_pod< float, IAllocator::ECategory(15) >& out) const {
  const uint stride = slotCount * 4;
  out.resize(int(stride * count));
  ctx.mVars[NEvaluator::kVC_Particle] = vars;
  for (int i = 0; i < count; ++i) {
    CopyAdditionalVariablesToInstanceData(ctx, out.data() + uint(i) * stride);
    ctx.mVars[NEvaluator::kVC_Particle] += varCount;
  }
}

void CCustomMaterialDataDescription::CopyAdditionalVariablesToInstanceData(const NEvaluator::CVarContext& ctx,
                                                                           float* out) const {
  const SVariable* variable = mVariables.data();
  for (uint i = 0; i < mRealCount; ++i, ++variable) {
    out[variable->mPacking.mSlot * 4 + variable->mPacking.mSlotComponent] = ctx.Var< float >(variable->mAddress);
  }
  for (uint i = 0; i < mVectorCount; ++i, ++variable) {
    *reinterpret_cast< CVector3f* >(&out[variable->mPacking.mSlot * 4 + variable->mPacking.mSlotComponent]) =
        ctx.Var< CVector3f >(variable->mAddress);
  }
  for (uint i = 0; i < mIntCount; ++i, ++variable) {
    reinterpret_cast< int& >(out[variable->mPacking.mSlot * 4 + variable->mPacking.mSlotComponent]) =
        ctx.Var< int >(variable->mAddress);
  }
  for (uint i = 0; i < mColorCount; ++i, ++variable) {
    Write(*reinterpret_cast< CColor4f* >(&out[variable->mPacking.mSlot * 4 + variable->mPacking.mSlotComponent]),
          ctx.Var< CColor4f16 >(variable->mAddress));
  }
}

void CCustomMaterialDataDescription::FillInInstanceMaterialData_Electric2(
    NEvaluator::CVarContext& ctx, const uint* bolts, int boltCount, int nodeCount, uint slotCount, int varCount,
    float* vars, vector_pooled_pod< float, IAllocator::ECategory(15) >& out) const {
  const int stride = int(slotCount * 4);
  out.resize(stride * nodeCount * boltCount);
  long next = 0;
  for (int i = 0; i < boltCount; ++i) {
    ctx.mVars[NEvaluator::kVC_SubParticle] = vars + varCount * nodeCount * bolts[i];
    for (int j = 0; j < nodeCount; ++j) {
      CopyAdditionalVariablesToInstanceData(ctx, out.data() + next);
      ctx.mVars[NEvaluator::kVC_SubParticle] += varCount;
      next += stride;
    }
  }
}

CTextureTransformCustomMaterialDataDescription::CTextureTransformCustomMaterialDataDescription(
    NEvaluator::EVarContext context, CBuildContext& ctx, CInputStream& in)
: IElement(NEvaluator::kVT_Description, NEvaluator::EType(0x143)) {
  CAddVarBuilder* const builder = ctx.VarBuilder(context, 0xffff);
  mTransforms.resize_uninitialized(in.ReadUint8());
  for (auto it = mTransforms.begin(); it != mTransforms.end(); ++it) {
    IElement* const element = CParticleDataFactory::GetCustomMaterialTextureTransformElement(ctx, in).get();
    *it = builder->AddDefinedVar(context, NEvaluator::kVT_CustomMaterialTextureTransform,
                                 builder->NewTextureTransformId(), element);
  }
}

CTextureTransformCustomMaterialDataDescription::~CTextureTransformCustomMaterialDataDescription() {}

void CTextureTransformCustomMaterialDataDescription::FinalizeRef(CBuildContext& ctx) {
  for (auto it = mTransforms.begin(); it != mTransforms.end(); ++it) {
    *it = ctx.FinalizeRef(*it, 0xffff);
  }
}

uint CTextureTransformCustomMaterialDataDescription::GetPerElementStorageSizeInVector4fs() const {
  return uint(mTransforms.size()) * 4 / 4;
}

void CTextureTransformCustomMaterialDataDescription::FillInSystemTextureTransformMaterialData(
    NEvaluator::CVarContext& ctx, rstl::memory_array< CVector4f >& out) const {
  for (int i = 0; i < mTransforms.size(); ++i) {
    out[i] = ctx.Var< CVector4f >(mTransforms[i]);
  }
}

void CTextureTransformCustomMaterialDataDescription::FillInParticleTextureTransformMaterialData(
    NEvaluator::CVarContext& ctx, float* vars, int count, int varCount, rstl::memory_array< CVector4f >& out) const {
  ctx.mVars[NEvaluator::kVC_Particle] = vars;
  int next = 0;
  for (int i = 0; i < count; ++i) {
    for (int j = 0; j < mTransforms.size(); ++j) {
      out[next + j] = ctx.Var< CVector4f >(mTransforms[j]);
    }
    next += mTransforms.size();
    ctx.mVars[NEvaluator::kVC_Particle] += varCount;
  }
}

void CTextureTransformCustomMaterialDataDescription::FillInParticleTextureTransformMaterialData_WithParticleIndices(
    NEvaluator::CVarContext& ctx, float* vars, const uint* indices, int count, int varCount,
    rstl::memory_array< CVector4f >& out) const {
  int next = 0;
  for (int i = 0; i < count; ++i) {
    ctx.mVars[NEvaluator::kVC_Particle] = vars + indices[i] * varCount;
    for (int j = 0; j < mTransforms.size(); ++j) {
      out[next + j] = ctx.Var< CVector4f >(mTransforms[j]);
    }
    next += mTransforms.size();
  }
}
