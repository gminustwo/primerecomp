#pragma once

#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// How high one has to jump on a way, up and down. Which is which is a guess.
struct SJumpHeightInfo {
  inline SJumpHeightInfo(float up, float down) : mUp(up), mDown(down) {}
  explicit SJumpHeightInfo(CInputStream& in);

  void PutTo(COutputStream& out) const;

  float mUp;
  float mDown;
};
CHECK_SIZEOF(SJumpHeightInfo, 0x8);

// The jumps between all regions of an area.
class CAreaJumpLinkHeightData {
public:
  explicit CAreaJumpLinkHeightData(uint numRegions);
  explicit CAreaJumpLinkHeightData(CInputStream& in);
  CAreaJumpLinkHeightData(const CAreaJumpLinkHeightData& other) = default;

  void PutTo(COutputStream& out);
  // False when there are too many different ones, or when one of the two is missing.
  bool AddJumpLinkHeightData(uint from, uint to, SJumpHeightInfo info);
  const SJumpHeightInfo& GetHeightForPath(uint from, uint to) const;

private:
  uint mNumRegions;
  rstl::vector< SJumpHeightInfo > mHeights; // the first is no jump, the second no way at all
  rstl::vector< ushort > mIndices;
  rstl::vector< uchar > mSmallIndices;
  bool mIsSmall; // the other indices are empty then
};
CHECK_SIZEOF(CAreaJumpLinkHeightData, 0x40);
