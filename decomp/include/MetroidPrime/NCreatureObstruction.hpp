#pragma once

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CStateManager;

// Only what the typedefs use.
namespace NCreatureObstruction {
struct SObstructedPathQueryOptions { // the names of the fields are guesses
  inline SObstructedPathQueryOptions(const CVector3f& start, const CVector3f& end, float radius)
  : mStart(start), mEnd(end), mRadius(radius) {}

  rstl::reserved_vector< TUniqueId, 6 > mIgnored;
  CVector3f mStart;
  CVector3f mEnd;
  float mRadius;
  CDataEnumBitField mFactions;
};
CHECK_SIZEOF(SObstructedPathQueryOptions, 0xa0);

struct SObstructedPointQueryOptions { // the names of the fields are guesses
  inline SObstructedPointQueryOptions(const CVector3f& position, float radius) : mPosition(position), mRadius(radius) {}

  rstl::reserved_vector< TUniqueId, 6 > mIgnored;
  CVector3f mPosition;
  float mRadius;
  CDataEnumBitField mFactions;
};
CHECK_SIZEOF(SObstructedPointQueryOptions, 0x98);

bool IsPathObstructed(const CStateManager& mgr, const SObstructedPathQueryOptions& options);
bool IsPointObstructed(const CStateManager& mgr, const SObstructedPointQueryOptions& options);
} // namespace NCreatureObstruction
