#include "Kyoto/Particles/CElementArray.hpp"

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CNullElement.hpp"

using NEvaluator::CVarContext;

CElementArrayBase::~CElementArrayBase() {}

// Constant if the index and what it picks are.
bool CElementArrayBase::GetConstOverride(bool& constant) const {
  if (mIndex->GetIsConstant()) {
    int index;
    if (!mIndex->GetConstValue(index)) {
      return false;
    }
    constant = GetElement(index)->GetIsConstant();
  } else {
    constant = false;
  }
  return true;
}

void CElementArrayBase::GatherInputs() {
  ReserveInputs(mElements.size() + 1);
  AddInput(mIndex.get());
  for (auto it = mElements.begin(); it != mElements.end(); ++it) {
    AddInput(it->get());
  }
}

bool CElementArrayBase::SwapInput(IElement* from, IElement* to) {
  if (mIndex.get() == from) {
    mIndex.release();
    mIndex.reset(to);
    return true;
  }
  for (auto it = mElements.begin(); it != mElements.end(); ++it) {
    if (it->get() == from) {
      it->release();
      it->reset(to);
      return true;
    }
  }
  return false;
}

template class CElementArray< int >;
template class CElementArray< float >;
template class CElementArray< CQuaternion >;
template class CElementArray< CVector3f >;
template class CElementArray< CColor4f16 >;
template class CElementArray2T< CVector3f, CVector3f >;

bool CNullElement::GetValue(const CVarContext& ctx, int frame, bool& out) const { return false; }
bool CNullElement::GetValue(const CVarContext& ctx, int frame, int& out) const { return false; }
bool CNullElement::GetValue(const CVarContext& ctx, int frame, float& out) const { return false; }
bool CNullElement::GetValue(const CVarContext& ctx, int frame, CVector3f& out) const {
  return false;
}
bool CNullElement::GetValue(const CVarContext& ctx, int frame, CColor4f16& out) const {
  return false;
}
bool CNullElement::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  return false;
}
bool CNullElement::GetValue(const CVarContext& ctx, int frame, SUVElementSet& out) const {
  return false;
}
