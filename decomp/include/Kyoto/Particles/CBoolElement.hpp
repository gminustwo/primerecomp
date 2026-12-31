#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

class CBEConstant : public IElement {
public:
  inline explicit CBEConstant(bool value)
  : IElement(NEvaluator::kVT_Bool, NEvaluator::kET_BEConstant), mValue(value) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const override;
  bool GetConstValue(bool& out) const override;
  bool IsNodeConst() const override { return true; }
  bool IsNodeUsingTime() const override { return false; }

private:
  bool mValue;
};
CHECK_SIZEOF(CBEConstant, 0x20);

class CBERealLessThan : public IElement_Sub2 {
public:
  inline CBERealLessThan(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Bool, NEvaluator::kET_BERealLessThan, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const override;
  bool GetConstValue(bool& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CBERealLessThan, 0x28);

class CBERealEqual : public IElement_Sub2 {
public:
  inline CBERealEqual(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Bool, NEvaluator::kET_BERealEqual, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const override;
  bool GetConstValue(bool& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CBERealEqual, 0x28);

class CBENormalizeable : public IElement_Sub1 {
public:
  inline explicit CBENormalizeable(const CElementTypeVector& a)
  : IElement_Sub1(NEvaluator::kVT_Bool, NEvaluator::kET_BENormalizeable, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const override;
  bool GetConstValue(bool& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CBENormalizeable, 0x20);

class CBEMirrored : public IElement {
public:
  inline CBEMirrored()
  : IElement(NEvaluator::kVT_Bool, NEvaluator::kET_BEMirrored) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CBEMirrored, 0x18);

class CBEExternalValue : public IElement_Sub1 {
public:
  inline CBEExternalValue(const CElementTypeBool& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Bool, NEvaluator::kET_BEExternalValue, a), mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CBEExternalValue, 0x28);

class CBEProxyValue : public IElement_Sub1 {
public:
  inline CBEProxyValue(const CElementTypeBool& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Bool, NEvaluator::kET_BEProxyValue, a), mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CBEProxyValue, 0x28);

class CBECharacterBool : public IElement_Sub1 {
public:
  inline explicit CBECharacterBool(const CElementTypeInt& a)
  : IElement_Sub1(NEvaluator::kVT_Bool, NEvaluator::kET_BECharacterBool, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CBECharacterBool, 0x20);

class CBENot : public IElement_Sub1 {
public:
  inline explicit CBENot(const CElementTypeBool& a)
  : IElement_Sub1(NEvaluator::kVT_Bool, NEvaluator::kET_BENot, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const override;
  bool GetConstValue(bool& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CBENot, 0x20);
