#pragma once

#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CMaterialInstance;
class CTransform4f;

// Corners with colors for simple shapes, sorted by the kind of shape. The names of the fields are guesses.
class CGraphicsDrawBuffer {
public:
  // The names of the values are guesses.
  enum EBatchPrimitive : int {
    kBP_Invalid = -1, kBP_Triangles, kBP_TriangleStrip, kBP_Lines, kBP_LineStrip, kBP_Count
  };
  struct SVertex {
    SVertex(const CVector3f& position, const CColor4f& color);

    CVector3f mPosition;
    CColor4f mColor;
  };
  typedef rstl::vector< SVertex > TBatch;
  typedef rstl::vector< TBatch > TBatchBin;

  CGraphicsDrawBuffer();
  ~CGraphicsDrawBuffer();

  // Room for so many more batches of a kind, and for corners in the one that is open.
  void ReserveBatchSpace(EBatchPrimitive primitive, uint count);
  void ReserveBatchSpaceByDoubling(EBatchPrimitive primitive, uint count);
  void ReserveSpaceInCurrentBatch(uint count);

  void BeginBatch(EBatchPrimitive primitive);
  // Those of a line strip go to the lines, all but the ends twice.
  void SubmitVertex(const CVector3f& position, const CColor4f& color);
  void EndBatch();
  void TransformAndSubmitBatch(EBatchPrimitive primitive, const CTransform4f& xf,
                               const rstl::vector< CVector3f >& points, const CColor4f& color);
  void Insert(const CGraphicsDrawBuffer& other);
  void Clear();

  const TBatchBin& GetBatchBin(EBatchPrimitive primitive) const;
  inline uint GetVertexCount() const { return mVertexCount; }
  inline int GetChangeCount() const { return mChangeCount; }

private:
  EBatchPrimitive mCurrentPrimitive;
  TBatchBin mBatchBins[kBP_Count];
  CAABox mBounds;
  uint mVertexCount;
  uint mVerticesInBatch;
  int mChangeCount;
  bool mTranslucent; // a color that isn't opaque
};
CHECK_SIZEOF(CGraphicsDrawBuffer, 0x70);

// Draws such shapes with buffers of its own. The names of the fields are guesses.
class CGraphicsDrawBufferExec {
public:
  struct SRenderMesh {
    SRenderMesh(EPrimitive primitive, uint firstIndex, uint indexCount);

    EPrimitive mPrimitive;
    uint mFirstIndex;
    uint mIndexCount;
  };

  CGraphicsDrawBufferExec();
  ~CGraphicsDrawBufferExec();

  static rstl::single_ptr< CMaterialInstanceData > BuildMaterialWithUniformColorMod();
  static int GetUniformColorModDataId();

  void DrawBuffer(CGraphicsDeviceContext& context, const CGraphicsDrawBuffer& buffer,
                  const CTransform4f& xf);
  void DrawBufferWithMaterial(CGraphicsDeviceContext& context,
                              const CMaterialInstanceData& material,
                              const CGraphicsDrawBuffer& buffer, const CTransform4f& xf);
  void DrawBufferWithMaterial(CGraphicsDeviceContext& context, const CMaterialInstance& material,
                              const CGraphicsDrawBuffer& buffer, const CTransform4f& xf);

  // Fills the buffers when they don't have these shapes yet. False when there is nothing to draw.
  bool SetDrawBuffer(const CGraphicsDrawBuffer& buffer);
  void Render(CGraphicsDeviceContext& context, const CMaterialInstance& material,
              const CTransform4f& xf) const;
  void Render(CGraphicsDeviceContext& context, const CMaterialInstanceData& material,
              const CTransform4f& xf) const;
  void RenderInstanced(CGraphicsDeviceContext& context, const CMaterialInstance& material,
                       const CTransform4f& xf, const CGraphicsVertexBufferToken& instances,
                       uint firstInstance, uint instanceCount) const;
  void RenderInstanced(CGraphicsDeviceContext& context, const CMaterialInstanceData& material,
                       const CTransform4f& xf, const CGraphicsVertexBufferToken& instances,
                       uint firstInstance, uint instanceCount) const;

private:
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mVertexBuffer;
  rstl::ncrc_ptr< CGraphicsIndexBufferToken > mIndexBuffer;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  rstl::reserved_vector< SRenderMesh, 4 > mMeshes;
  const CGraphicsDrawBuffer* mDrawBuffer;
  int mChangeCount;
};
CHECK_SIZEOF(CGraphicsDrawBufferExec, 0x70);
