#pragma once

#include "Kyoto/Graphics/NLightProbe.hpp"
#include "Kyoto/Math/CVector3i.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// A file of light probes (LTPB). The names of the fields are guesses.
namespace NProbeResourceFormat {

struct SMetaData {
  SMetaData();
  SMetaData(CInputStream& in);
  void PutTo(COutputStream& out) const;
  static uint PeekVersion(CInputStream& in);

  uint mVersion;
  uint mTileCount;
  rstl::vector< ulong > mTileOffsets; // where each tile's description starts
  rstl::vector< ulong > mDataOffsets; // where each tile's texels start
};
CHECK_SIZEOF(SMetaData, 0x28);

struct STileMetaData {
  STileMetaData();
  STileMetaData(const CVector3i& tile, NLightProbe::EProbeNonlinearGPUTextureLayer layer);
  STileMetaData(CInputStream& in);
  void PutTo(COutputStream& out) const;

  CVector3i mTile;
  NLightProbe::EProbeNonlinearGPUTextureLayer mLayer;
};
CHECK_SIZEOF(STileMetaData, 0x10);

} // namespace NProbeResourceFormat
