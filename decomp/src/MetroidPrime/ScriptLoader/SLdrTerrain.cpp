// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTerrain.hpp"

SLdrTerrain::SLdrTerrain()
: x8_(CObjectId::Invalid())
, x18_(CObjectId::Invalid())
, x28_(CObjectId::Invalid())
, x38_(CObjectId::Invalid())
, x48_(CObjectId::Invalid())
, x58_(CObjectId::Invalid())
, x68_(CObjectId::Invalid())
, xb8_(2e+01f)
, xbc_(8.0f)
, xc0_(ELdrTerrainLODMeshExtent(4))
, xc4_(ELdrTerrainLODMeshExtent(4))
, xc8_(0)
, xcc_(0)
, xd0_(0)
, xd4_(0) {}

SLdrTerrain::~SLdrTerrain() {}

void SLdrTerrain::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTerrain::Load(SLdrTerrain& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x75cdd4db:
      to.x8_ = CObjectId(in);
      break;
    case 0xddf77cf1:
      to.x18_ = CObjectId(in);
      break;
    case 0xfd072651:
      to.x28_ = CObjectId(in);
      break;
    case 0xd3e53459:
      to.x38_ = CObjectId(in);
      break;
    case 0x8d90d13e:
      to.x48_ = CObjectId(in);
      break;
    case 0x9273fb7c:
      to.x58_ = CObjectId(in);
      break;
    case 0x92c4d305:
      to.x68_ = CObjectId(in);
      break;
    case 0xfedd2083:
      SLdrModelLightingData::Load(to.mModelLightingData, in, context);
      break;
    case 0x962701b3:
      NScriptLoader::LoadStructures(to.x90_, in, context);
      break;
    case 0x43014f6c:
      to.xb8_ = in.ReadReal32();
      break;
    case 0x305ca20d:
      to.xbc_ = in.ReadReal32();
      break;
    case 0xacc18846:
      to.xc0_ = LdrToEnum_TerrainLODMeshExtent(in);
      break;
    case 0xc1c92a91:
      to.xc4_ = LdrToEnum_TerrainLODMeshExtent(in);
      break;
    case 0xc3e42de1:
      to.xc8_ = in.ReadUint32();
      break;
    case 0x200071d9:
      to.xcc_ = in.ReadUint32();
      break;
    case 0x7d0771a4:
      to.xd0_ = in.ReadUint32();
      break;
    case 0xe2093bf0:
      to.xd4_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTerrain::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfedd2083:
      size += SLdrModelLightingData::CalculateAllocatedMemorySize(in);
      break;
    case 0x962701b3:
      NScriptLoader::AddListSize< SLdrTerrainClutterSet >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTerrain::DeepCopyTo(const SLdrTerrain& from, SLdrTerrain& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x28_ = from.x28_;
  to.x38_ = from.x38_;
  to.x48_ = from.x48_;
  to.x58_ = from.x58_;
  to.x68_ = from.x68_;
  SLdrModelLightingData::DeepCopyTo(from.mModelLightingData, to.mModelLightingData);
  NScriptLoader::DeepCopy(from.x90_, to.x90_);
  to.xb8_ = from.xb8_;
  to.xbc_ = from.xbc_;
  to.xc0_ = from.xc0_;
  to.xc4_ = from.xc4_;
  to.xc8_ = from.xc8_;
  to.xcc_ = from.xcc_;
  to.xd0_ = from.xd0_;
  to.xd4_ = from.xd4_;
}

SLdrTerrain SLdrTerrain::MakeCopy(const SLdrTerrain& from) {
  SLdrTerrain copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTerrain);
