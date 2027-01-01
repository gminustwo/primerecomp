#include "Kyoto/Materials/CBoolExpressionEvaluator.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/reserved_vector.hpp"

namespace NBoolExpressionEvaluator {

rstl::optional_object< bool > tristate_equal(const rstl::optional_object< bool >& a,
                                             const rstl::optional_object< bool >& b) {
  if (!a.valid() || !b.valid()) {
    return rstl::optional_object< bool >();
  }
  return *a == *b;
}

rstl::optional_object< bool > tristate_not_equal(const rstl::optional_object< bool >& a,
                                                 const rstl::optional_object< bool >& b) {
  if (!a.valid() || !b.valid()) {
    return rstl::optional_object< bool >();
  }
  return *a != *b;
}

rstl::optional_object< bool > tristate_logical_not(const rstl::optional_object< bool >& a) {
  rstl::optional_object< bool > result(a);
  *result = !*result;
  return result;
}

rstl::optional_object< bool > tristate_logical_imply(const rstl::optional_object< bool >& a,
                                                     const rstl::optional_object< bool >& b) {
  if (a.valid() && b.valid()) {
    return !*a || *b;
  }
  if (b.valid()) {
    return *b ? rstl::optional_object< bool >(true) : rstl::optional_object< bool >();
  }
  if (a.valid()) {
    return *a ? b : rstl::optional_object< bool >(true);
  }
  return rstl::optional_object< bool >();
}

rstl::optional_object< bool > tristate_logical_and(const rstl::optional_object< bool >& a,
                                                   const rstl::optional_object< bool >& b) {
  if (a.valid() && b.valid()) {
    return *a && *b;
  }
  if (b.valid()) {
    return *b ? a : rstl::optional_object< bool >(false);
  }
  if (a.valid()) {
    return *a ? b : rstl::optional_object< bool >(false);
  }
  return rstl::optional_object< bool >();
}

rstl::optional_object< bool > tristate_logical_or(const rstl::optional_object< bool >& a,
                                                  const rstl::optional_object< bool >& b) {
  if (a.valid() && b.valid()) {
    return *a || *b;
  }
  if (b.valid()) {
    return *b ? rstl::optional_object< bool >(true) : a;
  }
  if (a.valid()) {
    return *a ? rstl::optional_object< bool >(true) : b;
  }
  return rstl::optional_object< bool >();
}

SExpression::SExpression() : mOperator(kOT_True), mIdentifier(0) {}

SExpression::SExpression(CInputStream& in)
: mOperator(EOperatorType(in.ReadInt32())), mIdentifier(in.ReadUint32()) {}

void SExpression::PutTo(COutputStream& out) const {
  out.WriteInt32(mOperator);
  out.WriteUint32(mIdentifier);
}

SExpression build_operator(EOperatorType type) { return SExpression(type, 0); }

SExpression build_identifier(uint identifier) { return SExpression(kOT_Identifier, identifier); }

} // namespace NBoolExpressionEvaluator

using namespace NBoolExpressionEvaluator;

CBoolExpressionEvaluator::CBoolExpressionEvaluator() {}

CBoolExpressionEvaluator::CBoolExpressionEvaluator(rstl::vector< SExpression >&& steps)
: mSteps(rstl::move(steps)) {}

CBoolExpressionEvaluator::CBoolExpressionEvaluator(CInputStream& in) : mSteps(in) {}

CBoolExpressionEvaluator::CBoolExpressionEvaluator(CBoolExpressionEvaluator&& other)
: mSteps(rstl::move(other.mSteps)) {}

CBoolExpressionEvaluator::CBoolExpressionEvaluator(const CBoolExpressionEvaluator& other)
: mSteps(other.mSteps) {}

CBoolExpressionEvaluator& CBoolExpressionEvaluator::operator=(CBoolExpressionEvaluator&& other) {
  mSteps = rstl::move(other.mSteps);
  return *this;
}

CBoolExpressionEvaluator&
CBoolExpressionEvaluator::operator=(const CBoolExpressionEvaluator& other) {
  mSteps = other.mSteps;
  return *this;
}

CBoolExpressionEvaluator::~CBoolExpressionEvaluator() {}

void CBoolExpressionEvaluator::PutTo(COutputStream& out) const { mSteps.PutTo(out); }

bool CBoolExpressionEvaluator::IsValid() const { return !mSteps.empty(); }

inline bool CBoolExpressionEvaluator::HasIdentifiersBelow(uint count) const {
  for (const SExpression& step : mSteps) {
    if (step.mOperator == kOT_Identifier && step.mIdentifier >= count) {
      return false;
    }
  }
  return true;
}

bool CBoolExpressionEvaluator::IsEvaluable(uint) const { return HasIdentifiersBelow(32); }

bool CBoolExpressionEvaluator::IsEvaluable(const IIdentifierValues& values) const {
  return HasIdentifiersBelow(values.GetCount());
}

bool CBoolExpressionEvaluator::IsEvaluable(ulong) const { return HasIdentifiersBelow(64); }

bool CBoolExpressionEvaluator::Evaluate(const IIdentifierValues& values) const {
  uint stack = 0; // the newest result in the lowest bit
  for (const SExpression& step : mSteps) {
    const bool a = (stack & 2) != 0;
    const bool b = (stack & 1) != 0;
    switch (step.mOperator) {
    case kOT_Identifier:
      stack = stack << 1 | uint(values.GetValue(step.mIdentifier));
      break;
    case kOT_True:
      stack = stack << 1 | 1;
      break;
    case kOT_False:
      stack <<= 1;
      break;
    case kOT_Equal:
      stack = (stack >> 2) << 1 | uint(a == b);
      break;
    case kOT_NotEqual:
      stack = (stack >> 2) << 1 | uint(a != b);
      break;
    case kOT_Not:
      stack ^= 1;
      break;
    case kOT_Imply:
      stack = (stack >> 2) << 1 | uint(!a || b);
      break;
    case kOT_And:
      stack = (stack >> 2) << 1 | uint(a && b);
      break;
    case kOT_Or:
      stack = (stack >> 2) << 1 | uint(a || b);
      break;
    }
  }
  return (stack & 1) != 0;
}

bool CBoolExpressionEvaluator::Evaluate(uint values) const {
  return Evaluate(CUintBitMaskIdentifierValues< uint >(values));
}

bool CBoolExpressionEvaluator::Evaluate(ulong values) const {
  return Evaluate(CUintBitMaskIdentifierValues< ulong >(values));
}

rstl::optional_object< bool >
CBoolExpressionEvaluator::EvaluateOptional(const IOptionalIdentifierValues& values) const {
  typedef rstl::optional_object< bool > TValue;
  rstl::reserved_vector< TValue, 32 > stack;
  for (const SExpression& step : mSteps) {
    switch (step.mOperator) {
    case kOT_Identifier:
      stack.push_back(values.GetValue(step.mIdentifier));
      break;
    case kOT_True:
      stack.push_back(TValue(true));
      break;
    case kOT_False:
      stack.push_back(TValue(false));
      break;
    case kOT_Not: {
      const TValue a = stack.back();
      stack.pop_back();
      stack.push_back(tristate_logical_not(a));
      break;
    }
    case kOT_Equal:
    case kOT_NotEqual:
    case kOT_Imply:
    case kOT_And:
    case kOT_Or: {
      const TValue b = stack.back();
      stack.pop_back();
      const TValue a = stack.back();
      stack.pop_back();
      switch (step.mOperator) {
      case kOT_Equal:
        stack.push_back(tristate_equal(a, b));
        break;
      case kOT_NotEqual:
        stack.push_back(tristate_not_equal(a, b));
        break;
      case kOT_Imply:
        stack.push_back(tristate_logical_imply(a, b));
        break;
      case kOT_And:
        stack.push_back(tristate_logical_and(a, b));
        break;
      default:
        stack.push_back(tristate_logical_or(a, b));
        break;
      }
      break;
    }
    }
  }
  return stack.back();
}

rstl::optional_object< bool > CBoolExpressionEvaluator::EvaluateOptional(
    const rstl::vector< rstl::optional_object< bool > >& values) const {
  return EvaluateOptional(
      CRefBitSetOptionalIdentifierValues< rstl::vector< rstl::optional_object< bool > > >(values));
}

template class NBoolExpressionEvaluator::CUintBitMaskIdentifierValues< uint >;
template class NBoolExpressionEvaluator::CRefBitSetOptionalIdentifierValues<
    rstl::vector< rstl::optional_object< bool > > >;
