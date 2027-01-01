#pragma once

#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

namespace NBoolExpressionEvaluator {

// What a step does with the results before it. The names are guesses.
enum EOperatorType {
  kOT_Identifier = -1, // the value of an identifier
  kOT_True,
  kOT_False,
  kOT_Equal,
  kOT_NotEqual,
  kOT_Not,
  kOT_Imply,
  kOT_And,
  kOT_Or
};

struct SExpression {
  SExpression();
  SExpression(CInputStream& in);
  inline SExpression(EOperatorType type, uint identifier)
  : mOperator(type), mIdentifier(identifier) {}

  void PutTo(COutputStream& out) const;

  EOperatorType mOperator;
  uint mIdentifier;
};
CHECK_SIZEOF(SExpression, 0x8);

NBoolExpressionEvaluator::SExpression build_operator(EOperatorType type);
NBoolExpressionEvaluator::SExpression build_identifier(uint identifier);

// Logic with a third state: a value that isn't known.
rstl::optional_object< bool > tristate_equal(const rstl::optional_object< bool >& a,
                                             const rstl::optional_object< bool >& b);
rstl::optional_object< bool > tristate_not_equal(const rstl::optional_object< bool >& a,
                                                 const rstl::optional_object< bool >& b);
rstl::optional_object< bool > tristate_logical_not(const rstl::optional_object< bool >& a);
rstl::optional_object< bool > tristate_logical_imply(const rstl::optional_object< bool >& a,
                                                     const rstl::optional_object< bool >& b);
rstl::optional_object< bool > tristate_logical_and(const rstl::optional_object< bool >& a,
                                                   const rstl::optional_object< bool >& b);
rstl::optional_object< bool > tristate_logical_or(const rstl::optional_object< bool >& a,
                                                  const rstl::optional_object< bool >& b);

// Where an expression finds the values of its identifiers.
class IIdentifierValues {
public:
  virtual ~IIdentifierValues() {}
  virtual uint GetCount() const = 0;
  virtual bool GetValue(uint identifier) const = 0;
};

class IOptionalIdentifierValues {
public:
  virtual ~IOptionalIdentifierValues() {}
  virtual uint GetCount() const = 0;
  virtual rstl::optional_object< bool > GetValue(uint identifier) const = 0;
};

// In the bits of a number.
template < typename T >
class CUintBitMaskIdentifierValues : public IIdentifierValues {
public:
  inline explicit CUintBitMaskIdentifierValues(T bits) : mBits(bits) {}

  uint GetCount() const override { return sizeof(T) * 8; }
  bool GetValue(uint identifier) const override { return (mBits & (1ul << identifier)) != 0; }

private:
  T mBits;
};

// In someone else's bit_vector.
template < typename T >
class CRefBitSetIdentifierValues : public IIdentifierValues {
public:
  inline explicit CRefBitSetIdentifierValues(const T& values) : mValues(values) {}

  uint GetCount() const override { return uint(mValues.size()); }
  bool GetValue(uint identifier) const override { return mValues[identifier]; }

private:
  const T& mValues;
};

// In someone else's list of values that may not be known.
template < typename T >
class CRefBitSetOptionalIdentifierValues : public IOptionalIdentifierValues {
public:
  inline explicit CRefBitSetOptionalIdentifierValues(const T& values) : mValues(values) {}

  uint GetCount() const override { return uint(mValues.size()); }
  rstl::optional_object< bool > GetValue(uint identifier) const override {
    return mValues.data()[identifier];
  }

private:
  const T& mValues;
};

} // namespace NBoolExpressionEvaluator

// A condition on numbered yes or no values, kept as the steps of a stack machine.
class CBoolExpressionEvaluator {
public:
  CBoolExpressionEvaluator();
  explicit CBoolExpressionEvaluator(rstl::vector< NBoolExpressionEvaluator::SExpression >&& steps);
  CBoolExpressionEvaluator(CInputStream& in);
  CBoolExpressionEvaluator(CBoolExpressionEvaluator&& other);
  CBoolExpressionEvaluator(const CBoolExpressionEvaluator& other);
  ~CBoolExpressionEvaluator();

  CBoolExpressionEvaluator& operator=(CBoolExpressionEvaluator&& other);
  CBoolExpressionEvaluator& operator=(const CBoolExpressionEvaluator& other);

  void PutTo(COutputStream& out) const;

  // Without steps there is no condition.
  bool IsValid() const;
  // Whether there are values for all identifiers.
  bool IsEvaluable(uint values) const;
  bool IsEvaluable(const NBoolExpressionEvaluator::IIdentifierValues& values) const;
  bool IsEvaluable(ulong values) const;

  bool Evaluate(const NBoolExpressionEvaluator::IIdentifierValues& values) const;
  bool Evaluate(uint values) const;
  bool Evaluate(ulong values) const;
  rstl::optional_object< bool >
  EvaluateOptional(const NBoolExpressionEvaluator::IOptionalIdentifierValues& values) const;
  rstl::optional_object< bool >
  EvaluateOptional(const rstl::vector< rstl::optional_object< bool > >& values) const;

private:
  inline bool HasIdentifiersBelow(uint count) const;

  rstl::vector< NBoolExpressionEvaluator::SExpression > mSteps;
};
CHECK_SIZEOF(CBoolExpressionEvaluator, 0x10);
