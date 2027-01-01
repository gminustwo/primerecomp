#pragma once

#include "MetroidPrime/CValidConnectionPredicate.hpp"

// Which of the linked objects count, by the entity they belong to. Only what the typedefs use.
namespace NEntityUtils {
class CIsActiveEntityPredicate : public CValidConnectionPredicate {
public:
  ~CIsActiveEntityPredicate() override {}
  bool IsValid(const CStateManagerObject& objects, TUniqueId id) const override;
};
class CIsValidEntityPredicate : public CValidConnectionPredicate {
public:
  ~CIsValidEntityPredicate() override {}
  bool IsValid(const CStateManagerObject& objects, TUniqueId id) const override;
};

class CIsActiveEntityAndNotEqualPredicate : public CValidConnectionPredicate {
public:
  explicit CIsActiveEntityAndNotEqualPredicate(TUniqueId id);
  ~CIsActiveEntityAndNotEqualPredicate() override {}
  bool IsValid(const CStateManagerObject& objects, TUniqueId id) const override;

private:
  TUniqueId mId;
};

class CIsActiveIgnoreLayerStateEntityPredicate : public CValidConnectionPredicate {
public:
  ~CIsActiveIgnoreLayerStateEntityPredicate() override {}
  bool IsValid(const CStateManagerObject& objects, TUniqueId id) const override;
};
} // namespace NEntityUtils
