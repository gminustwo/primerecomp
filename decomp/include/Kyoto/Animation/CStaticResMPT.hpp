#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "types.h"

// Which model something without animations has, and how big it is.
class CStaticResMPT {
public:
  inline CStaticResMPT(const CObjectId& id, const CScale3f& scale) : mId(id), mScale(scale) {}

  inline const CObjectId& GetId() const { return mId; }
  inline const CScale3f& GetScale() const { return mScale; }

private:
  CObjectId mId;
  CScale3f mScale;
};
