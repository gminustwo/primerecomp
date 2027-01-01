#include "Kyoto/Particles/IElement.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"

IElement_Sub1::~IElement_Sub1() {
  delete mInput1;
  mInput1 = nullptr;
}

IElement_Sub2::~IElement_Sub2() {
  delete mInput2;
  mInput2 = nullptr;
}

IElement_Sub3::~IElement_Sub3() {
  delete mInput3;
  mInput3 = nullptr;
}

IElement_Sub4::~IElement_Sub4() {
  delete mInput4;
  mInput4 = nullptr;
}

IElement_Sub5::~IElement_Sub5() {
  delete mInput5;
  mInput5 = nullptr;
}

IElement_Sub6::~IElement_Sub6() {
  delete mInput6;
  mInput6 = nullptr;
}

IElement_Sub7::~IElement_Sub7() {
  delete mInput7;
  mInput7 = nullptr;
}

IElement_Sub8::~IElement_Sub8() {
  delete mInput8;
  mInput8 = nullptr;
}

IElement_Sub9::~IElement_Sub9() {
  delete mInput9;
  mInput9 = nullptr;
}

IElement_Sub10::~IElement_Sub10() {
  delete mInput10;
  mInput10 = nullptr;
}

IElement_Sub11::~IElement_Sub11() {
  delete mInput11;
  mInput11 = nullptr;
}

void IElement_Sub1::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 1));
}

void IElement_Sub2::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1, mInput2};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 2));
}

void IElement_Sub3::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1, mInput2, mInput3};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 3));
}

void IElement_Sub4::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1, mInput2, mInput3, mInput4};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 4));
}

void IElement_Sub5::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1, mInput2, mInput3, mInput4, mInput5};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 5));
}

void IElement_Sub6::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1, mInput2, mInput3, mInput4, mInput5, mInput6};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 6));
}

void IElement_Sub7::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1, mInput2, mInput3, mInput4, mInput5, mInput6, mInput7};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 7));
}

void IElement_Sub8::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1, mInput2, mInput3, mInput4, mInput5, mInput6, mInput7, mInput8};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 8));
}

void IElement_Sub9::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1, mInput2, mInput3, mInput4, mInput5, mInput6, mInput7, mInput8, mInput9};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 9));
}

void IElement_Sub10::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1, mInput2, mInput3, mInput4, mInput5, mInput6, mInput7, mInput8, mInput9, mInput10};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 10));
}

void IElement_Sub11::GatherInputs() {
  IElement::GatherInputs();
  IElement* const inputs[] = {mInput1, mInput2, mInput3, mInput4, mInput5, mInput6, mInput7, mInput8, mInput9, mInput10, mInput11};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 11));
}

bool IElement_Sub1::SwapInput(IElement* from, IElement* to) {
  mInput1 = to;
  return true;
}

bool IElement_Sub2::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, &mInput1, 2);
}

bool IElement_Sub3::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, &mInput1, 3);
}

bool IElement_Sub4::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, &mInput1, 4);
}

bool IElement_Sub5::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, &mInput1, 5);
}

bool IElement_Sub6::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, &mInput1, 6);
}

bool IElement_Sub7::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, &mInput1, 7);
}

bool IElement_Sub8::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, &mInput1, 8);
}

bool IElement_Sub9::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, &mInput1, 9);
}

bool IElement_Sub10::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, &mInput1, 10);
}

bool IElement_Sub11::SwapInput(IElement* from, IElement* to) {
  return SwapInputHelper(from, to, &mInput1, 11);
}

void IElement_Sub1::SetInput1(IElement* input) {
  delete mInput1;
  mInput1 = input;
}

CElementAddVar::CElementAddVar(NEvaluator::EValueType valueType, NEvaluator::EType type,
                               const NEvaluator::SAddVarAddress& address, ushort component)
: IElement(valueType, type, NEvaluator::kVF_AddVar), mAddress(address), mComponent(component) {}

void CElementAddVar::FinalizeRef(CBuildContext& ctx) {
  mAddress = ctx.FinalizeRef(mAddress, mComponent);
}

int CElementAddVar::GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs,
                              NEvaluator::EVarContext context, CBuildContext& ctx) const {
  if (mAddress.mContext != context) {
    return -1;
  }
  if (ulong(refs.size()) + 1 > ulong(refs.capacity())) {
    refs.reserve(ulong(refs.capacity()) + 4);
  }
  refs.push_back(mAddress);
  return mAddress.mId;
}

bool CElementAddVar::FixUpRefForRemappedVar(uint id, const NEvaluator::SAddVarAddress& address) {
  if (mAddress.mId != id) {
    return false;
  }
  NEvaluator::SAddVarAddress remapped = mAddress;
  remapped.mId = address.mId;
  if (!remapped.MatchRef(address)) {
    return false;
  }
  mAddress = address;
  return true;
}

CElementParentAddlVar::CElementParentAddlVar(NEvaluator::EValueType valueType,
                                             NEvaluator::EType type,
                                             const NEvaluator::SAddVarAddress& address)
: CElementAddVar(valueType, type, address, ushort(-1)) {}

void CElementParentAddlVar::FinalizeRef(CBuildContext& ctx) {}

int CElementParentAddlVar::GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs,
                                     NEvaluator::EVarContext context, CBuildContext& ctx) const {
  return -1;
}

void CElementParentAddlVar::FinalizeRefUsingParent(CBuildContext& parent) {
  mAddress = parent.FinalizeRef(mAddress, mComponent);
}

void CElementParentAddlVar::UpdateAddVarAddress(const NEvaluator::SAddVarAddress& address) {
  mAddress = address;
}
