#include "MetroidPrime/CScriptLoadUnitResourceData.hpp"

#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

CScriptLoadUnitResourceData::CScriptLoadUnitResourceData(CInputStream& in)
: mId(CGuid::skInvalidGuidBase), mVariableId(CGuid::skInvalidGuidBase) {
  const CFormDescriptor form(in);
  {
    const CChunkDescriptor chunk(in);
    in.SkipAhead(in.ReadUint32()); // its name
    mId = CGuid(in);
    mVariableId = CGuid(in);
    mFlags = CScriptLoadUnit::TFlags(in.ReadUint16());
    const uint size = in.ReadUint32();
    if (size != 0) {
      const rstl::ncrc_ptr< rstl::vector< uchar > > logic = rstl::make_ncrc_ptr< rstl::vector< uchar > >();
      mLogic = logic;
      logic->resize_uninitialized(size);
      in.ReadBytes(logic->data(), size);
    }
    in.SkipAhead(in.ReadUint32());
  }
  {
    const CChunkDescriptor chunk(in);
    const uint count = in.ReadUint32();
    mAssets.reserve(count);
    for (uint i = 0; i < count; ++i) {
      mAssets.push_back(CObjectId(in));
    }
  }
  {
    const CChunkDescriptor chunk(in);
    const uint count = in.ReadUint32();
    mLayers.reserve(count);
    for (uint i = 0; i < count; ++i) {
      mLayers.push_back(CGuid(in));
    }
  }
}
