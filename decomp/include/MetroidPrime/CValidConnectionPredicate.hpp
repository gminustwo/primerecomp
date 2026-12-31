#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "types.h"

class CStateManagerObject;

// Which of the objects a link or connection leads to count. By itself: all.
class CValidConnectionPredicate {
public:
  virtual ~CValidConnectionPredicate();
  virtual bool IsValid(const CStateManagerObject& objects, TUniqueId id) const;
};
