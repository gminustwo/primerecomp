#pragma once

#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/pair.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox2f;
class CColor4f;
class CColor4i;
class CVector2f;

// Collects the vertices of a mesh one number after the other and makes buffers of them. A vertex
// ends when something is set that it already has.
class CGraphicsStreamBuilder {
public:
  enum ETexCoordSlot : int { kTCS_0, kTCS_1, kTCS_2, kTCS_3 };
  enum EColorSlot : int { kCS_0, kCS_1 };
  // Which way the front is; the names are guesses.
  enum EQuadOrientation : int { kQO_Front, kQO_Back };

  struct SStreamVertex {
    rstl::optional_object< CVector3f > mPosition;
    rstl::optional_object< CVector3f > mNormal;
    rstl::optional_object< CVector4f > mTangent;
    rstl::optional_object< CVector4f > mTexCoords[4];
    rstl::optional_object< CVector4f > mColors[2];
    rstl::optional_object< uint > mPackedColors[2];
  };

  typedef rstl::ncrc_ptr< CGraphicsVertexBufferToken > TVertexBuffer;
  typedef rstl::ncrc_ptr< CGraphicsIndexBufferToken > TIndexBuffer;

  CGraphicsStreamBuilder();

  void Reset();
  void ReserveVertexBufferSpace(int count);
  void ReserveIndexBufferSpace(int count);

  void StreamPosition(const CVector3f& position);
  void StreamNormal(const CVector3f& normal);
  void StreamTangent(const CVector4f& tangent);
  void StreamTexCoord2f(ETexCoordSlot slot, const CVector2f& texCoord);
  void StreamTexCoord4f(ETexCoordSlot slot, const CVector4f& texCoord);
  void StreamColor(const CColor4f& color);
  void StreamColor(EColorSlot slot, const CColor4f& color);
  void StreamColor(const CColor4i& color);
  void StreamColor(EColorSlot slot, const CColor4i& color);
  void StreamIndex(uint index);

  void OffsetVerts(const CVector3f& offset, int first, int count);
  void OffsetAllVerts(const CVector3f& offset);

  // Null when there is nothing to put in it.
  TVertexBuffer BuildVertexBuffer(EBufferType type);
  TIndexBuffer BuildIndexBuffer(EBufferType type);

  static rstl::pair< TVertexBuffer, TIndexBuffer >
  BuildTexturedQuad(EBufferType type, const CAABox2f& bounds, float z, const CAABox2f& texCoords,
                    EQuadOrientation orientation);
  // From -1 to 1.
  static rstl::pair< TVertexBuffer, TIndexBuffer >
  BuildUniformTexturedQuad(EBufferType type, float z, EQuadOrientation orientation);

private:
  typedef rstl::tracked_allocator< IAllocator::ECategory(4), IAllocator::EHint(0), 8 > TAllocator;

  void FlushCurrentVertex();

  uint mComponents; // a bit for each EVertexComponent of the finished vertices
  uint mCurrentComponents;
  rstl::vector< SStreamVertex, TAllocator > mVertices;
  SStreamVertex mCurrent;
  rstl::vector< uint, TAllocator > mIndices;
  uint mMaxIndex;
  EVertexDataFormat mTexCoordFormat;
  EVertexDataFormat mCurrentTexCoordFormat;
  EVertexDataFormat mColorFormat;
  EVertexDataFormat mCurrentColorFormat;
};
CHECK_SIZEOF(CGraphicsStreamBuilder::SStreamVertex, 0xbc);
CHECK_SIZEOF(CGraphicsStreamBuilder, 0x100);
