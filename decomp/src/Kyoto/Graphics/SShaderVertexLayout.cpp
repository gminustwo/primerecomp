#include "Kyoto/Graphics/SShaderVertexLayout.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

SShaderVertexLayoutEntry::SShaderVertexLayoutEntry(EVertexComponent component, int location)
: mComponent(component), mLocation(location) {}

SShaderVertexLayoutEntry::SShaderVertexLayoutEntry(CInputStream& in)
: mComponent(EVertexComponent(in.ReadInt32())), mLocation(in.ReadInt32()) {}

void SShaderVertexLayoutEntry::PutTo(COutputStream& out) const {
  out.WriteInt32(mComponent);
  out.WriteInt32(mLocation);
}

bool SShaderVertexLayoutEntrySort::operator()(const SShaderVertexLayoutEntry& a,
                                              const SShaderVertexLayoutEntry& b) const {
  return a.mComponent == b.mComponent ? a.mLocation < b.mLocation : a.mComponent < b.mComponent;
}

SShaderVertexLayout::SShaderVertexLayout() {}

SShaderVertexLayout::SShaderVertexLayout(CInputStream& in) : mEntries(in) {}

void SShaderVertexLayout::PutTo(COutputStream& out) const { mEntries.PutTo(out); }
