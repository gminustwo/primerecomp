#include "Kyoto/Particles/CAddVarBuilder.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CColorElement.hpp"
#include "Kyoto/Particles/CIntElement.hpp"
#include "Kyoto/Particles/CMoverElement.hpp"
#include "Kyoto/Particles/CParticleTransform.hpp"
#include "Kyoto/Particles/CRealElement.hpp"
#include "Kyoto/Particles/CRotationElement.hpp"
#include "Kyoto/Particles/CVectorElement.hpp"

namespace {

// In floats.
inline int GetValueSize(uint type) {
  switch (type) {
  case NEvaluator::kVT_Int:
  case NEvaluator::kVT_Real:
    return 1;
  case NEvaluator::kVT_Vector:
    return 3;
  case NEvaluator::kVT_Rotation:
    return 4;
  case NEvaluator::kVT_Color:
    return 2;
  case NEvaluator::kVT_Texture:
    return 5;
  case NEvaluator::kVT_CustomMaterialTextureTransform:
    return 4;
  default:
    return 0;
  }
}

inline bool IsSameVar(const NEvaluator::SAddVarAddress& a, const NEvaluator::SAddVarAddress& b) {
  return a.mType == b.mType && a.mContext == b.mContext && a.mHasId && b.mHasId && a.mId == b.mId;
}

// Copies what a transform system shares.
class CCopySharedPtrDataEval : public CAdditionalEval {
public:
  inline CCopySharedPtrDataEval() : CAdditionalEval(nullptr, 0, kAO_CopySharedPtrData) {}
  bool Evaluate(const NEvaluator::CVarContext& ctx, int frame, float* vars) override {
    static_cast< CParticleTransform* >(ctx.mSystem)->Internal_CopySharedPtrData();
    return true;
  }
};

template < typename T, typename Value >
class TAdditionalEval : public CAdditionalEval {
public:
  inline TAdditionalEval(const T& element, int place)
  : CAdditionalEval(element.get(), place, kAO_DefinedVar) {}
  bool Evaluate(const NEvaluator::CVarContext& ctx, int frame, float* vars) override {
    return mElement->GetValue(ctx, frame, reinterpret_cast< Value& >(vars[mPlace]));
  }
};

// These two put what they find where it belongs themselves.
class CComplexEval : public CAdditionalEval {
public:
  inline CComplexEval(const CElementTypeComplex& element, int place)
  : CAdditionalEval(element.get(), place, kAO_DefinedVar) {}
  bool Evaluate(const NEvaluator::CVarContext& ctx, int frame, float* vars) override {
    return mElement->GetValue(ctx, frame, static_cast< void* >(vars));
  }
};

class CMoverEval : public CAdditionalEval {
public:
  inline CMoverEval(const CElementTypeMover& element, int place)
  : CAdditionalEval(element.get(), place, kAO_DefinedVar) {}
  bool Evaluate(const NEvaluator::CVarContext& ctx, int frame, float* vars) override {
    return mElement->UpdateWithContext(ctx);
  }
};

} // namespace

// The element that reads a variable.
static IElement* NewAdditionalValue(const NEvaluator::SAddVarAddress& address) {
  switch (address.mType) {
  case NEvaluator::kVT_Int:
    return new ("NA", nullptr) CIEAdditionalValue(address, 0xffff);
  case NEvaluator::kVT_Real:
    return new ("NA", nullptr) CREAdditionalValue(address, 0xffff);
  case NEvaluator::kVT_Vector:
    return new ("NA", nullptr) CVEAdditionalValue(address, 0xffff);
  case NEvaluator::kVT_Rotation:
    return new ("NA", nullptr) CERotationAdditionalValue(address, 0xffff);
  case NEvaluator::kVT_Color:
    return new ("NA", nullptr) CCEAdditionalValue(address, 0xffff);
  default:
    return nullptr;
  }
}

CAddVarBuilder::CAddVarBuilder(NEvaluator::EVarContext context, ushort component)
: mContext(context)
, mComponent(component)
, mSize(0)
, mNextVectorId(0x34)
, mNextRotationId(0x10)
, mNextRealId(0x19)
, mNextIntId(0x1b)
, mNextColorId(0xd)
, mNextTextureTransformId(0)
, mOwnsValues(true) {
  for (int i = 0; i < 5; ++i) {
    mFirstIds[i] = -1;
  }
}

CAddVarBuilder::~CAddVarBuilder() {
  if (mOwnsValues) {
    for (int i = 0; i < mVars.size(); ++i) {
      delete mVars[i].mValue;
      mVars[i].mValue = nullptr;
    }
  }
}

NEvaluator::SAddVarAddress CAddVarBuilder::AddDefinedVar(NEvaluator::EVarContext context,
                                                         NEvaluator::EValueType type, int id,
                                                         IElement* value) {
  CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  const NEvaluator::SAddVarAddress address(context, type, id);
  if (uint(mVars.size() + 1) > uint(mVars.capacity())) {
    mVars.reserve(ulong(long(mVars.capacity()) + 8));
  }
  mVars.push_back(SVar{CAdditionalEval::kAO_DefinedVar, address, value,
                       NEvaluator::SAddVarAddress(), 0, 0, 0, 1});
  return address;
}

NEvaluator::SAddVarAddress CAddVarBuilder::AddDefinedVar(NEvaluator::EVarContext context,
                                                         NEvaluator::EValueType type, int id,
                                                         IElement* value, int count) {
  CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  const NEvaluator::SAddVarAddress address(context, type, id);
  if (uint(mVars.size() + 1) > uint(mVars.capacity())) {
    mVars.reserve(ulong(long(mVars.capacity()) + 8));
  }
  // The value isn't kept.
  mVars.push_back(SVar{CAdditionalEval::kAO_DefinedVar, address, nullptr,
                       NEvaluator::SAddVarAddress(), 0, 0, 0, 1});
  mVars.back().mCount = count;
  return address;
}

NEvaluator::SAddVarAddress CAddVarBuilder::AddReservedVar(NEvaluator::EVarContext context,
                                                          NEvaluator::EValueType type, int id,
                                                          int place) {
  CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  NEvaluator::SAddVarAddress address(context, type, id);
  address.mPlace = uint(place);
  address.mHasPlace = 1;
  if (uint(mVars.size() + 1) > uint(mVars.capacity())) {
    mVars.reserve(ulong(long(mVars.capacity()) + 8));
  }
  mVars.push_back(SVar{CAdditionalEval::kAO_DefinedVar, address, nullptr,
                       NEvaluator::SAddVarAddress(), 0, 0, 0, 1});
  return address;
}

NEvaluator::SAddVarAddress CAddVarBuilder::ReplaceDefinedVar(NEvaluator::EVarContext context,
                                                             NEvaluator::EValueType type, int id,
                                                             IElement* value) {
  const NEvaluator::SAddVarAddress address(context, type, id);
  for (int i = 0; i < mVars.size(); ++i) {
    if (IsSameVar(mVars[i].mAddress, address)) {
      mVars[i].mValue = value;
      return address;
    }
  }
  return NEvaluator::SAddVarAddress();
}

NEvaluator::SAddVarAddress
CAddVarBuilder::AddDefinedVar(NEvaluator::EVarContext context, NEvaluator::EValueType type, int id,
                              const NEvaluator::SAddVarAddress& source) {
  CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  const NEvaluator::SAddVarAddress address(context, type, id);
  if (uint(mVars.size() + 1) > uint(mVars.capacity())) {
    mVars.reserve(ulong(long(mVars.capacity()) + 8));
  }
  mVars.push_back(
      SVar{CAdditionalEval::kAO_DefinedVar, address, nullptr, source, 0, 0, 0, 1});
  return address;
}

NEvaluator::SAddVarAddress CAddVarBuilder::FinalizeRef(CBuildContext& ctx,
                                                       const NEvaluator::SAddVarAddress& address) {
  for (int i = 0; i < mVars.size(); ++i) {
    if (IsSameVar(mVars[i].mAddress, address)) {
      return mVars[i].mAddress;
    }
  }
  return NEvaluator::SAddVarAddress();
}

rstl::optional_object< int >
CAddVarBuilder::GetVarIdx(const NEvaluator::SAddVarAddress& address) const {
  for (int i = 0; i < mVars.size(); ++i) {
    if (IsSameVar(address, mVars[i].mAddress)) {
      return i;
    }
  }
  return {};
}

int CAddVarBuilder::GetRequiredVarIdx(const NEvaluator::SAddVarAddress& address) const {
  int index = 0;
  for (; index < mVars.size(); ++index) {
    if (IsSameVar(mVars[index].mAddress, address)) {
      break;
    }
  }
  return index;
}

bool CAddVarBuilder::CompileElements(CBuildContext& ctx) {
  for (int i = 0; i < mVars.size(); ++i) {
    if (IElement* const value = mVars[i].mValue) {
      value->Compile(ctx, nullptr);
      if (!value->GetIsConstant() && !value->GetIsInitialOnly()) {
        value->ModifyInputsForStorage(ctx, mContext, mComponent);
      }
    }
  }
  return true;
}

bool CAddVarBuilder::SetupReferences(CBuildContext& ctx) {
  if (mVars.size() == 0) {
    return true;
  }
  rstl::vector< NEvaluator::SAddVarAddress > refs;
  const NEvaluator::EVarContext context = NEvaluator::EVarContext(mVars[0].mAddress.mContext);
  for (int i = 0; i < mVars.size(); ++i) {
    refs.clear();
    if (mVars[i].mValue != nullptr) {
      mVars[i].mValue->GatherRef(refs, context, ctx);
    } else if (mVars[i].mSource.mHasId) {
      refs.reserve(1);
      refs.push_back(mVars[i].mSource);
    }
    if (refs.size() == 0) {
      continue;
    }
    mVars[i].mFirstRef = mRefs.size();
    for (int j = 0; j < refs.size(); ++j) {
      const NEvaluator::SAddVarAddress& ref = refs[j];
      if (IsSameVar(ref, mVars[i].mAddress)) {
        continue;
      }
      if (ref.mContext != uint(mContext) && ref.mContext == NEvaluator::kVC_System &&
          mContext == NEvaluator::kVC_Particle) {
        // Its system has it.
        const CAddVarBuilder* const system = ctx.VarBuilder(NEvaluator::kVC_System, 0xffff);
        if (system == nullptr || !system->GetVarIdx(ref).valid()) {
          return false;
        }
      } else {
        const int index = GetRequiredVarIdx(ref);
        const IElement* const value = mVars[index].mValue;
        if (value == nullptr || value->GetType() != NEvaluator::EType(0xaa)) {
          if (uint(mRefs.size() + 1) > uint(mRefs.capacity())) {
            mRefs.reserve(ulong(long(mRefs.capacity()) + 8));
          }
          mRefs.push_back(index);
        }
      }
    }
    mVars[i].mRefCount = mRefs.size() - mVars[i].mFirstRef;
  }
  return true;
}

// Those that others need come first.
bool CAddVarBuilder::SortVars(TIndices& order) {
  if (mVars.size() == 0) {
    return true;
  }
  TIndices ops;
  TIndices unused;
  TIndices dependents;
  rstl::vector< SVar*, TAllocator > sorted;
  sorted.reserve(ulong(mVars.size()));
  for (int i = 0; i < mVars.size(); ++i) {
    SVar& var = mVars[i];
    if (var.mOp == CAdditionalEval::kAO_CopySharedPtrData) {
      ops.reserve(ulong(ops.size()) + 1);
      ops.push_back(i);
    } else if (var.mRefCount == 0) {
      var.mOrder = sorted.size();
      sorted.push_back(&var);
    } else {
      if (uint(dependents.size() + 1) > uint(dependents.capacity())) {
        dependents.reserve(ulong(long(dependents.capacity()) + 8));
      }
      dependents.push_back(i);
    }
  }
  const int independentCount = sorted.size();
  for (int i = 0; i < dependents.size(); ++i) {
    SVar& var = mVars[dependents[i]];
    var.mOrder = sorted.size();
    sorted.push_back(&var);
  }

  int swaps = 0;
  for (int i = independentCount; i < sorted.size(); ++i) {
    SVar* const var = sorted[i];
    for (int j = 0; j < var->mRefCount; ++j) {
      const int needed = mVars[mRefs[var->mFirstRef + j]].mOrder;
      if (needed > i) {
        // The limit should be of all of them, so more than a few that need each other fail.
        if (swaps >= independentCount * independentCount) {
          return false;
        }
        ++swaps;
        SVar* const other = sorted[needed];
        sorted[i] = other;
        sorted[needed] = var;
        var->mOrder = needed;
        other->mOrder = i;
        --i;
        break;
      }
    }
  }

  if (ops.size() != 0) {
    for (int i = independentCount; i < sorted.size(); ++i) {
      sorted[i]->mOrder += ops.size();
    }
    for (int i = 0; i < ops.size(); ++i) {
      SVar* const var = &mVars[ops[i]];
      var->mOrder = independentCount + i;
      sorted.insert(sorted.begin() + (independentCount + i), var);
    }
  }

  order.reserve(ulong(sorted.size()));
  for (int i = 0; i < sorted.size(); ++i) {
    order.push_back(int(sorted[i] - mVars.data()));
  }
  return true;
}

void CAddVarBuilder::SetupAddresses(CBuildContext& ctx) {
  int size = 0;
  for (int i = 0; i < mVars.size(); ++i) {
    const SVar& var = mVars[i];
    if (var.mOp == CAdditionalEval::kAO_DefinedVar && var.mAddress.mHasPlace) {
      const int end = int(var.mAddress.mPlace) + var.mCount * GetValueSize(var.mAddress.mType);
      if (size <= end) {
        size = end;
      }
    }
  }
  for (int i = 0; i < mOrder.size(); ++i) {
    SVar& var = mVars[mOrder[i]];
    if (var.mOp == CAdditionalEval::kAO_DefinedVar && !var.mAddress.mHasPlace) {
      const int varSize = var.mCount * GetValueSize(var.mAddress.mType);
      var.mAddress.mPlace = uint(size);
      var.mAddress.mHasPlace = 1;
      size += varSize;
    }
  }
  mSize = size;
  for (int i = 0; i < mVars.size(); ++i) {
    if (IElement* const value = mVars[i].mValue) {
      value->FinalizeRef(ctx);
    }
  }
}

CAddVarSystem* CAddVarBuilder::Compile(CBuildContext& ctx) {
  if (mVars.size() == 0) {
    return nullptr;
  }
  CompileElements(ctx);
  if (!SetupReferences(ctx) || !SortVars(mOrder)) {
    return nullptr;
  }
  SetupAddresses(ctx);
  TIndices init;
  TIndices update;
  if (!CompileVars(init, update)) {
    return nullptr;
  }
  CAdditionalEval* evals = nullptr;
  const int count = init.size() + update.size();
  if (count > 0) {
    evals = static_cast< CAdditionalEval* >(
        CMemory::Alloc(uint(count) * sizeof(CAdditionalEval), IAllocator::EHint(0),
                       IAllocator::EScope(1), 8, "NA", "CAdditionalEval"));
    for (int i = 0; i < init.size(); ++i) {
      ConstructEval(evals + i, init[i]);
    }
    for (int i = 0; i < update.size(); ++i) {
      ConstructEval(evals + init.size() + i, update[i]);
    }
  }
  CAddVarSystem* const system =
      new ("NA", nullptr) CAddVarSystem(init.size(), update.size(), evals, mSize);
  mOwnsValues = false;
  return system;
}

void CAddVarBuilder::ConstructEval(CAdditionalEval* eval, int index) const {
  switch (mVars[index].mOp) {
  case CAdditionalEval::kAO_CopySharedPtrData:
    ::new (static_cast< void* >(eval)) CCopySharedPtrDataEval;
    break;
  case CAdditionalEval::kAO_DefinedVar: {
    IElement* const value = mVars[index].mValue;
    switch (mVars[index].mAddress.mType) {
    case NEvaluator::kVT_Int:
      ::new (static_cast< void* >(eval))
          TAdditionalEval< CElementTypeInt, int >(CElementTypeInt(value),
                                                  int(mVars[index].mAddress.mPlace));
      break;
    case NEvaluator::kVT_Real:
      ::new (static_cast< void* >(eval))
          TAdditionalEval< CElementTypeReal, float >(CElementTypeReal(value),
                                                     int(mVars[index].mAddress.mPlace));
      break;
    case NEvaluator::kVT_Vector:
      ::new (static_cast< void* >(eval))
          TAdditionalEval< CElementTypeVector, CVector3f >(CElementTypeVector(value),
                                                           int(mVars[index].mAddress.mPlace));
      break;
    case NEvaluator::kVT_Rotation:
      ::new (static_cast< void* >(eval))
          TAdditionalEval< CElementTypeRotation, CQuaternion >(CElementTypeRotation(value),
                                                               int(mVars[index].mAddress.mPlace));
      break;
    case NEvaluator::kVT_Color:
      ::new (static_cast< void* >(eval))
          TAdditionalEval< CElementTypeColor, CColor4f16 >(CElementTypeColor(value),
                                                           int(mVars[index].mAddress.mPlace));
      break;
    case NEvaluator::kVT_Texture:
      ::new (static_cast< void* >(eval))
          TAdditionalEval< CElementTypeTexture, SUVElementSet >(CElementTypeTexture(value),
                                                                int(mVars[index].mAddress.mPlace));
      break;
    case NEvaluator::kVT_Complex:
      ::new (static_cast< void* >(eval))
          CComplexEval(CElementTypeComplex(value), int(mVars[index].mAddress.mPlace));
      break;
    case NEvaluator::kVT_CustomMaterialTextureTransform:
      ::new (static_cast< void* >(eval))
          TAdditionalEval< CElementTypeCustomMaterialTextureTransform, CVector4f >(
              CElementTypeCustomMaterialTextureTransform(value),
              int(mVars[index].mAddress.mPlace));
      break;
    case NEvaluator::kVT_Mover:
      ::new (static_cast< void* >(eval))
          CMoverEval(CElementTypeMover(static_cast< CMoverElement* >(value)),
                     int(mVars[index].mAddress.mPlace));
      break;
    default:
      break;
    }
    break;
  }
  default:
    break;
  }
}

IElement* CAddVarBuilder::AddRefVar(NEvaluator::EVarContext context, NEvaluator::EValueType type,
                                    int id) {
  return AddRefVar(NEvaluator::SAddVarAddress(context, type, id));
}

void CAddVarBuilder::AddOp(CAdditionalEval::EAddOp op) {
  CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  if (uint(mVars.size() + 1) > uint(mVars.capacity())) {
    mVars.reserve(ulong(long(mVars.capacity()) + 8));
  }
  mVars.push_back(SVar{op, NEvaluator::SAddVarAddress(), nullptr, NEvaluator::SAddVarAddress(), 0,
                       0, 0, 1});
}

bool CAddVarBuilder::RemoveVar(const IElement* value) {
  for (int i = mVars.size() - 1; i >= 0; --i) {
    if (mVars[i].mValue == value) {
      mVars.erase(mVars.begin() + i);
      return true;
    }
  }
  return false;
}

bool CAddVarBuilder::CompileVars(TIndices& init, TIndices& update) {
  init.reserve(ulong(init.size()) + ulong(mOrder.size()));
  update.reserve(ulong(update.size()) + ulong(mOrder.size()));
  for (int i = 0; i < mOrder.size(); ++i) {
    const int index = mOrder[i];
    const SVar& var = mVars[index];
    if (var.mOp == CAdditionalEval::kAO_CopySharedPtrData) {
      init.push_back(index);
      update.push_back(index);
    } else if (var.mOp == CAdditionalEval::kAO_DefinedVar && var.mValue != nullptr) {
      IElement* const value = var.mValue;
      init.push_back(index);
      if (!value->IsConstantAfterStart(nullptr)) {
        update.push_back(index);
      }
    }
  }
  return true;
}

IElement* CAddVarBuilderNode::AddRefVar(const NEvaluator::SAddVarAddress& address) {
  return NewAdditionalValue(address);
}

IElement* CAddVarBuilderSys::AddRefVar(const NEvaluator::SAddVarAddress& address) {
  return NewAdditionalValue(address);
}

IElement* CAddlVarBuilderComponent::AddRefVar(const NEvaluator::SAddVarAddress& address) {
  return NewAdditionalValue(address);
}

IElement* CAddlVarBuilderSubParticle::AddRefVar(const NEvaluator::SAddVarAddress& address) {
  return NewAdditionalValue(address);
}

// What a variable that isn't of the engine's own kinds comes from. The names of the fields are guesses.
class CAddVarNodeSource {
public:
  uint x0_;
  uint mAddress; // bits 21 to 25 are its type
  uchar x8_[0x18];
  int mCount;
};

// Of four bytes each.
int num_blocks_for_type(int type);
int data_size(const CAddVarNodeSource& source);

int num_blocks_for_type(int type) {
  static const int skBlocks[] = {1, 1, 3, 4, 2, 5, 0, 0, 0, 0, 0, 0, 0, 4, 0};
  return uint(type - 1) < 15 ? skBlocks[type - 1] : 0;
}

int data_size(const CAddVarNodeSource& source) {
  return source.mCount * num_blocks_for_type((source.mAddress >> 21) & 0x1f);
}
