#pragma once

#include "Kyoto/Graphics/CMeshDrawFilter.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// A part of a model with one material. The names of the fields are guesses.
class CRenderMesh {
public:
  CRenderMesh(ushort material, uchar vertexBuffer, uchar indexBuffer, uint firstIndex, uint indexCount,
              TMeshFlags flags);
  CRenderMesh(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint GetDynamicLightCount() const;

  inline uint GetMaterialIndex() const { return mMaterial; }
  inline uint GetVertexBufferIndex() const { return mVertexBuffer; }
  inline uint GetIndexBufferIndex() const { return mIndexBuffer; }
  inline uint GetFirstIndex() const { return mFirstIndex; }
  inline uint GetIndexCount() const { return mIndexCount; }
  inline TMeshFlags GetFlags() const { return mFlags; }

private:
  // All of them are numbers in the model's lists.
  ushort mMaterial;
  uchar mVertexBuffer;
  uchar mIndexBuffer;
  uint mFirstIndex;
  uint mIndexCount;
  TMeshFlags mFlags;
};
CHECK_SIZEOF(CRenderMesh, 0x10);
