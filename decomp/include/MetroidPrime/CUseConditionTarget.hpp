#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CEntityGOC;

// The other object a condition is about; it can be asked about as if it were somewhere else.
class CUseConditionTarget {
public:
  inline explicit CUseConditionTarget(const CEntityGOC& entity) : mEntity(&entity) {}
  inline CUseConditionTarget(const CEntityGOC& entity, const rstl::optional_object< CTransform4f >& transform)
  : mEntity(&entity), mTransform(transform) {}
  inline virtual ~CUseConditionTarget() {}

  const CTransform4f& GetTransform() const;
  // The game inlines these; the names are guesses.
  inline const CEntityGOC* GetEntityGOC() const { return mEntity; }
  inline bool HasTransform() const { return mTransform.valid(); }

private:
  const CEntityGOC* mEntity;
  rstl::optional_object< CTransform4f > mTransform;
};
CHECK_SIZEOF(CUseConditionTarget, 0x48);
