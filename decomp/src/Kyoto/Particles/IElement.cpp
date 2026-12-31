#include "Kyoto/Particles/IElement.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"

struct STypeCount { // the name is a guess
  int mType;
  int mCount;
};

static int sNextDepId;
static int sDepCount;
static int sElementCount;
static STypeCount sTypeCounts[NEvaluator::kET_Max];

CElementDep::CElementDep(IElement* parent, IElement* owner)
: mId(__atomic_add_fetch(&sNextDepId, 1, __ATOMIC_ACQ_REL))
, mOwner(owner)
, mParent(parent)
, mIsConstant(false)
, mIsInitialOnly(false)
, mIsInitialOnlyResolved(false)
, mIsUsingTime(true)
, mIsUsingPosition(true)
, mIsCapableOfKillingParticle(false)
, mHasAddlVarRef(false)
, mHasParticlePropertyRef(false)
, x2c_(0) {
  __atomic_fetch_add(&sDepCount, 1, __ATOMIC_ACQ_REL);
}

CElementDep::~CElementDep() { __atomic_fetch_sub(&sDepCount, 1, __ATOMIC_ACQ_REL); }

void CElementDep::Reserve(ulong count) { mInputs.reserve(mInputs.size() + count); }

void CElementDep::Add(IElement* input) {
  Reserve(1);
  mInputs.push_back(input);
}

void CElementDep::Add(const rstl::memory_array< IElement* const >& inputs) {
  int count = 0;
  for (IElement* const* it = inputs.begin(); it != inputs.end(); ++it) {
    if (*it != nullptr) {
      ++count;
    }
  }
  Reserve(count);
  for (IElement* const* it = inputs.begin(); it != inputs.end(); ++it) {
    if (*it != nullptr) {
      mInputs.push_back(*it);
    }
  }
}

void CElementDep::SetParent(IElement* parent) { mParent = parent; }

void CElementDep::InitSubInputs() {
  for (int i = 0; i < mInputs.size(); ++i) {
    mInputs[i]->InitInputs(mOwner);
  }
  Finish();
}

void IElement::InitInputs(IElement* parent) {
  if (mDep != nullptr) {
    mDep->mParent = parent;
  } else {
    mDep = new CElementDep(parent, this);
    GatherInputs();
  }
  mDep->InitSubInputs();
}

void CElementDep::Finish() {
  mIsConstant = mOwner->IsNodeConst();
  mIsInitialOnly = mOwner->IsNodeInitialOnly();
  mIsUsingTime = mOwner->IsNodeUsingTime();
  mIsUsingPosition = mOwner->IsNodeVelMod_UsingPosition();
  mIsCapableOfKillingParticle = mOwner->IsNodeCapableOfKillingParticle();
  mHasAddlVarRef = mOwner->IsNodeAddVarRef();
  mHasParticlePropertyRef = mOwner->IsNodeParticlePropertyRef();
  if (mInputs.size() == 0) {
    return;
  }

  bool constant = true;
  for (int i = 0; i < mInputs.size(); ++i) {
    constant &= mInputs[i]->IsConstant(mOwner);
  }
  mIsConstant = constant;

  if (!mIsUsingTime) {
    for (int i = 0; i < mInputs.size(); ++i) {
      if (mInputs[i]->IsUsingTime(mOwner)) {
        mIsUsingTime = true;
        break;
      }
    }
  }
  if (!mIsUsingPosition) {
    for (int i = 0; i < mInputs.size(); ++i) {
      if (mInputs[i]->IsUsingPosition(mOwner)) {
        mIsUsingPosition = true;
        break;
      }
    }
  }
  if (!mIsCapableOfKillingParticle) {
    for (int i = 0; i < mInputs.size(); ++i) {
      if (mInputs[i]->IsCapableOfKillingParticle(mOwner)) {
        mIsCapableOfKillingParticle = true;
        break;
      }
    }
  }

  if (!mIsInitialOnly) {
    bool initialOnly = false;
    for (int i = 0; i < mInputs.size(); ++i) {
      initialOnly |= !mIsInitialOnly && mInputs[i]->IsInitialOnly(mOwner);
    }
    if (initialOnly) {
      const bool resolved = mOwner->ResolveInitialOnlyConflict();
      mIsInitialOnlyResolved = resolved;
      mIsInitialOnly = resolved ? true : mIsInitialOnly;
    }
  }

  if (!mHasAddlVarRef) {
    for (TInputs::iterator it = mInputs.begin();
         it != mInputs.end(); ++it) {
      if ((*it)->HasAddlVarRef(mOwner)) {
        mHasAddlVarRef = true;
        break;
      }
    }
  }
  if (!mHasParticlePropertyRef) {
    for (TInputs::iterator it = mInputs.begin();
         it != mInputs.end(); ++it) {
      if ((*it)->GetHasParticlePropertyRef()) {
        mHasParticlePropertyRef = true;
        break;
      }
    }
  }
  if (mHasAddlVarRef) {
    mIsConstant = false;
  }
  bool constantOverride;
  if (mOwner->GetConstOverride(constantOverride)) {
    mIsConstant = constantOverride;
  }
}

int CElementDep::GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs,
                           NEvaluator::EVarContext context, CBuildContext& ctx) const {
  int highest = -1;
  for (int i = 0; i < mInputs.size(); ++i) {
    const int id = mInputs[i]->GatherRef(refs, context, ctx);
    highest = highest < id ? id : highest;
  }
  return highest;
}

void CElementDep::FinalizeRef(CBuildContext& ctx) {
  for (int i = 0; i < mInputs.size(); ++i) {
    mInputs[i]->FinalizeRef(ctx);
  }
}

bool CElementDep::SwappedInput_Icky(IElement* from, IElement* to) {
  bool found = false;
  for (int i = 0; i < mInputs.size(); ++i) {
    if (mInputs[i] == from) {
      mInputs[i] = to;
      found = true;
    }
  }
  return found;
}

bool CElementDep::ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                         ushort system) {
  bool changed = false;
  for (TInputs::iterator it = mInputs.begin(); it != mInputs.end(); ++it) {
    IElement* const input = *it;
    if (input->GetIsInitialOnly() && input->IsSwappableValueType()) {
      IElement* const modified =
          CParticleDataFactory::GetModifiedElementForStorage(input, ctx, context, system);
      if (mOwner->SwapInput(input, modified)) {
        modified->Compile(ctx, mOwner);
        *it = modified;
        changed = true;
      } else {
        ctx.RemoveVar(context, system, input);
        delete modified;
      }
    } else if (!input->GetIsConstant()) {
      changed |= input->ModifyInputsForStorage(ctx, context, system);
    }
  }
  if (changed) {
    Finish();
    return true;
  }
  return false;
}

bool IElement::GetIsInitialOnly() const { return mDep->mIsInitialOnly; }

bool IElement::IsSwappableValueType() const {
  if (mValueFlags != 0) {
    return false;
  }
  switch (mValueType) {
  case NEvaluator::kVT_Int:
  case NEvaluator::kVT_Real:
  case NEvaluator::kVT_Vector:
  case NEvaluator::kVT_Rotation:
  case NEvaluator::kVT_Color:
    return true;
  default:
    return false;
  }
}

bool IElement::GetIsConstant() const { return mDep->mIsConstant; }

inline void IElement::Prepare(IElement* parent) {
  if (mDep == nullptr) {
    InitInputs(parent);
  }
  if (parent != nullptr && mDep->mParent == nullptr) {
    mDep->mParent = parent;
  }
}

bool IElement::IsConstant(IElement* parent) {
  Prepare(parent);
  return mDep->mIsConstant;
}
bool IElement::IsUsingTime(IElement* parent) {
  Prepare(parent);
  return mDep->mIsUsingTime;
}
bool IElement::IsUsingPosition(IElement* parent) {
  Prepare(parent);
  return mDep->mIsUsingPosition;
}
bool IElement::IsCapableOfKillingParticle(IElement* parent) {
  Prepare(parent);
  return mDep->mIsCapableOfKillingParticle;
}
bool IElement::IsInitialOnly(IElement* parent) {
  Prepare(parent);
  return mDep->mIsInitialOnly;
}
bool IElement::HasAddlVarRef(IElement* parent) {
  Prepare(parent);
  return mDep->mHasAddlVarRef;
}

bool IElement::GetHasParticlePropertyRef() const { return mDep->mHasParticlePropertyRef; }

void CElementDep::Clear() {
  for (int i = 0; i < mInputs.size(); ++i) {
    mInputs[i]->Clear();
  }
}

void CElementDep::ClearCompile() {
  for (int i = 0; i < mInputs.size(); ++i) {
    mInputs[i]->ClearCompile();
  }
}

void IElement::Initialize() {
  for (int i = 0; i < NEvaluator::kET_Max; ++i) {
    sTypeCounts[i].mType = i;
    sTypeCounts[i].mCount = 0;
  }
}

void IElement::StatView() {}

bool IElement::IsArrayTextureEvaluator(const IElement* element) {
  return element != nullptr && (element->mType == NEvaluator::kET_UVETextureFlipBook ||
                                element->mType == NEvaluator::kET_UVEAnimFlipBookTexture);
}

IElement::IElement(NEvaluator::EValueType valueType, NEvaluator::EType type,
                   NEvaluator::EValueFlags flags)
: mValueType(valueType), mValueFlags(flags), mType(type), mDep(nullptr) {
  ++sTypeCounts[mType].mCount;
  __atomic_fetch_add(&sElementCount, 1, __ATOMIC_ACQ_REL);
}

IElement::~IElement() {
  delete mDep;
  mDep = nullptr;
  __atomic_fetch_sub(&sElementCount, 1, __ATOMIC_ACQ_REL);
}

bool IElement::ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                      ushort system) {
  return mDep->ModifyInputsForStorage(ctx, context, system);
}

bool IElement::SwapInput(IElement* from, IElement* to) { return false; }

void IElement::ReserveInputs(ulong count) { mDep->Reserve(count); }

void IElement::AddInput(IElement* input) {
  if (input != nullptr) {
    mDep->Add(input);
  }
}

void IElement::AddInputs(const rstl::memory_array< IElement* const >& inputs) {
  mDep->Add(inputs);
}

bool IElement::SwapInputHelper(IElement* from, IElement* to, IElement** inputs, int count) {
  for (int i = 0; i < count; ++i) {
    if (inputs[i] == from) {
      inputs[i] = to;
      return true;
    }
  }
  return false;
}

void IElement::GatherInputs() {}

bool IElement::Compile(CBuildContext& ctx, IElement* parent) {
  InitInputs(parent);
  return true;
}

void IElement::Clear() {
  if (mDep != nullptr) {
    mDep->Clear();
    delete mDep;
    mDep = nullptr;
  }
}

bool IElement::ClearCompile() {
  if (mDep != nullptr) {
    mDep->ClearCompile();
    delete mDep;
    mDep = nullptr;
    return true;
  }
  return false;
}

bool IElement::GetConstOverride(bool& constant) const { return false; }

bool IElement::ResolveInitialOnlyConflict() {
  bool result = true;
  for (CElementDep::TInputs::iterator it = mDep->mInputs.begin(); it != mDep->mInputs.end();
       ++it) {
    result &= (*it)->GetIsConstantAfterStart();
  }
  return result;
}

bool IElement::GetIsConstantAfterStart() const {
  return mDep->mIsConstant || mDep->mIsInitialOnly;
}

const CToken* IElement::GetValueTexture() const { return nullptr; }
bool IElement::GetAllAssets(rstl::vector< CToken >& assets) const { return false; }
int IElement::GetAssetCount() const { return 0; }

bool IElement::GetValue(const NEvaluator::CVarContext&, int, bool&) const { return false; }
bool IElement::GetValue(const NEvaluator::CVarContext&, int, void*) const { return false; }
bool IElement::GetValue(const NEvaluator::CVarContext&, int, int&) const { return false; }
bool IElement::GetValue(const NEvaluator::CVarContext&, int, float&) const { return false; }
bool IElement::GetValue(const NEvaluator::CVarContext&, int, CVector3f&) const { return false; }
bool IElement::GetValue(const NEvaluator::CVarContext&, int, CVector4f&) const { return false; }
bool IElement::GetValue(const NEvaluator::CVarContext&, int, CColor4f16&) const { return false; }
bool IElement::GetValue(const NEvaluator::CVarContext&, int, CQuaternion&) const { return false; }
bool IElement::GetValue(const NEvaluator::CVarContext&, int, SUVElementSet&) const {
  return false;
}
bool IElement::GetValue(const NEvaluator::CVarContext&, int, SUVTransform&) const { return false; }
bool IElement::GetValue(const NEvaluator::CVarContext&, int, SModelSelectionInfo&) const {
  return false;
}
bool IElement::GetValue(const NEvaluator::CVarContext&, int, CVector3f&, CVector3f&) const {
  return false;
}
bool IElement::GetConstValue(bool&) const { return false; }
bool IElement::GetConstValue(int&) const { return false; }
bool IElement::GetConstValue(float&) const { return false; }
bool IElement::GetConstValue(CVector3f&) const { return false; }
bool IElement::GetConstValue(CColor4f16&) const { return false; }
bool IElement::GetConstValue(CQuaternion&) const { return false; }
bool IElement::GetConstValue(SUVElementSet&) const { return false; }
bool IElement::GetConstValue(SUVTransform&) const { return false; }
bool IElement::GetConstValue(SModelSelectionInfo&) const { return false; }
bool IElement::GetConstValue(CVector3f&, CVector3f&) const { return false; }
bool IElement::UpdateWithContext(const NEvaluator::CVarContext& ctx) const { return false; }

bool IElement::IsConstantAfterStart(IElement* parent) {
  Prepare(parent);
  return mDep->mIsConstant || mDep->mIsInitialOnly;
}
bool IElement::NeedsStorage(IElement* parent) {
  Prepare(parent);
  return mDep->mIsInitialOnly;
}

int IElement::GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs,
                        NEvaluator::EVarContext context, CBuildContext& ctx) const {
  return mDep->GatherRef(refs, context, ctx);
}

void IElement::FinalizeRef(CBuildContext& ctx) {
  if (mDep != nullptr) {
    mDep->FinalizeRef(ctx);
  }
}

bool IElement::RebaseComplexOp(CBuildContext& ctx, IElement* parent) { return false; }

bool IElement::GetIsUsingTime() const { return mDep->mIsUsingTime; }
bool IElement::GetHasAddlVarRef() const { return mDep->mHasAddlVarRef; }
bool IElement::GetIsParentAddlVarRef() const {
  return mType >= NEvaluator::kET_REParentAdditionalValue - 1 &&
         mType <= NEvaluator::kET_CETopmostAdditionalValue + 1;
}
bool IElement::GetIsUsingPosition() const { return mDep->mIsUsingPosition; }
bool IElement::GetIsCapableOfKillingParticle() const { return mDep->mIsCapableOfKillingParticle; }

SUVElementSet SUVElementSet::Default() {
  const SUVElementSet set = {0.f, 0.f, 0.f, 0.f, 0.f};
  return set;
}

int IElement::GetNativeType() const { return 0; }
bool IElement::IsNodeConst() const { return false; }
bool IElement::IsNodeInitialOnly() const { return false; }
bool IElement::IsNodeUsingTime() const { return true; }
bool IElement::IsNodeAddVarRef() const { return false; }
bool IElement::IsNodeParticlePropertyRef() const { return false; }
bool IElement::IsNodeVelMod_UsingPosition() const { return false; }
bool IElement::IsNodeCapableOfKillingParticle() const { return false; }
bool IElement::DoesNodeFinalizePosition() const { return false; }
