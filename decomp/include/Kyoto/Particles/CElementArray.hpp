#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Picks one of several elements by a number, which starts over after the last one.
class CElementArrayBase : public IElement {
public:
  inline CElementArrayBase(NEvaluator::EValueType valueType, NEvaluator::EType type,
                           const CElementTypeInt& index, int count)
  : IElement(valueType, type), mIndex(index.get()) {
    mElements.reserve(count);
  }
  ~CElementArrayBase() override;

  void GatherInputs() override;
  bool GetConstOverride(bool& constant) const override;
  bool SwapInput(IElement* from, IElement* to) override;

  inline void Add(const CElementTypeBase& element) {
    mElements.push_back(rstl::single_ptr< IElement >(element.get()));
  }

protected:
  inline const IElement* GetElement(int index) const {
    return mElements[index % mElements.size()].get();
  }

  rstl::single_ptr< IElement > mIndex;
  rstl::vector< rstl::single_ptr< IElement > > mElements;
};
CHECK_SIZEOF(CElementArrayBase, 0x30);

template < typename T >
class CElementArray : public CElementArrayBase {
public:
  inline CElementArray(NEvaluator::EValueType valueType, NEvaluator::EType type,
                       const CElementTypeInt& index, int count)
  : CElementArrayBase(valueType, type, index, count) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, T& out) const override {
    int index;
    if (!mIndex->GetValue(ctx, frame, index)) {
      return false;
    }
    return GetElement(index)->GetValue(ctx, frame, out);
  }
  bool GetConstValue(T& out) const override {
    int index;
    if (!mIndex->GetConstValue(index)) {
      return false;
    }
    return GetElement(index)->GetConstValue(out);
  }
};

// The same for elements that give two values.
template < typename A, typename B >
class CElementArray2T : public CElementArrayBase {
public:
  inline CElementArray2T(NEvaluator::EValueType valueType, NEvaluator::EType type,
                         const CElementTypeInt& index, int count)
  : CElementArrayBase(valueType, type, index, count) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, A& a, B& b) const override {
    int index;
    if (!mIndex->GetValue(ctx, frame, index)) {
      return false;
    }
    return GetElement(index)->GetValue(ctx, frame, a, b);
  }
};
