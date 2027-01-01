#pragma once

#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// Where a shader takes one component of a vertex. The names of the fields are guesses.
struct SShaderVertexLayoutEntry {
  SShaderVertexLayoutEntry(EVertexComponent component, int location);
  SShaderVertexLayoutEntry(CInputStream& in);

  void PutTo(COutputStream& out) const;

  EVertexComponent mComponent;
  int mLocation;
};
CHECK_SIZEOF(SShaderVertexLayoutEntry, 0x8);

struct SShaderVertexLayoutEntrySort {
  bool operator()(const SShaderVertexLayoutEntry& a, const SShaderVertexLayoutEntry& b) const;
};

struct SShaderVertexLayout {
  SShaderVertexLayout();
  SShaderVertexLayout(CInputStream& in);

  void PutTo(COutputStream& out) const;

  rstl::vector< SShaderVertexLayoutEntry > mEntries;
};
CHECK_SIZEOF(SShaderVertexLayout, 0x10);
