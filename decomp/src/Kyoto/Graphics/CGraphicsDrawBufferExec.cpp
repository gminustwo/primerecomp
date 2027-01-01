#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsDrawBuffer.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/NMaterialSimpleColor.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/new.hpp"

namespace {
typedef CGraphicsDrawBuffer::SVertex SVertex;
typedef CGraphicsDrawBuffer::TBatch TBatch;
typedef CGraphicsDrawBuffer::TBatchBin TBatchBin;

const EPrimitive skPrimitives[CGraphicsDrawBuffer::kBP_Count] = {
    kPrim_Triangles, kPrim_TriangleStrip, kPrim_Lines, kPrim_LineStrip};

inline uint count_vertices(const TBatchBin& bin) {
  uint count = 0;
  for (int i = 0; i < bin.size(); ++i) {
    count += uint(bin[ulong(i)].size());
  }
  return count;
}

inline uint count_indices(const CGraphicsDrawBuffer& buffer) {
  uint count = count_vertices(buffer.GetBatchBin(CGraphicsDrawBuffer::kBP_Triangles));
  const TBatchBin& strips = buffer.GetBatchBin(CGraphicsDrawBuffer::kBP_TriangleStrip);
  if (!strips.empty()) {
    count += count_vertices(strips);
    count += uint(strips.size() * 2 - 2); // two more between strips
  }
  count += count_vertices(buffer.GetBatchBin(CGraphicsDrawBuffer::kBP_Lines));
  const TBatchBin& lineStrips = buffer.GetBatchBin(CGraphicsDrawBuffer::kBP_LineStrip);
  for (int i = 0; i < lineStrips.size(); ++i) {
    const int twice = lineStrips[ulong(i)].size() * 2;
    count += uint((twice < 3 ? 2 : twice) - 2);
  }
  return count;
}
} // namespace

CGraphicsDrawBufferExec::CGraphicsDrawBufferExec()
: mVertexBuffer(CGraphicsTokenFactory::BuildVertexBufferToken())
, mIndexBuffer(CGraphicsTokenFactory::BuildIndexBufferToken())
, mMaterial(NMaterialSimpleColor::build_vertex_color_sample_instance())
, mDrawBuffer(nullptr)
, mChangeCount(-1) {}

CGraphicsDrawBufferExec::~CGraphicsDrawBufferExec() {}

rstl::single_ptr< CMaterialInstanceData >
CGraphicsDrawBufferExec::BuildMaterialWithUniformColorMod() {
  return NMaterialSimpleColor::build_vertex_color_uniform_color_instance(
      CColor4f(1.0f, 1.0f, 1.0f, 1.0f));
}

int CGraphicsDrawBufferExec::GetUniformColorModDataId() { return 51; }

void CGraphicsDrawBufferExec::DrawBuffer(CGraphicsDeviceContext& context,
                                         const CGraphicsDrawBuffer& buffer,
                                         const CTransform4f& xf) {
  const CMaterialInstanceData& material = *mMaterial;
  if (SetDrawBuffer(buffer)) {
    Render(context, material, xf);
  }
}

void CGraphicsDrawBufferExec::DrawBufferWithMaterial(CGraphicsDeviceContext& context,
                                                     const CMaterialInstanceData& material,
                                                     const CGraphicsDrawBuffer& buffer,
                                                     const CTransform4f& xf) {
  if (SetDrawBuffer(buffer)) {
    Render(context, material, xf);
  }
}

void CGraphicsDrawBufferExec::DrawBufferWithMaterial(CGraphicsDeviceContext& context,
                                                     const CMaterialInstance& material,
                                                     const CGraphicsDrawBuffer& buffer,
                                                     const CTransform4f& xf) {
  if (SetDrawBuffer(buffer)) {
    Render(context, material, xf);
  }
}

bool CGraphicsDrawBufferExec::SetDrawBuffer(const CGraphicsDrawBuffer& buffer) {
  const uint vertexCount = buffer.GetVertexCount();
  if (vertexCount == 0) {
    return false;
  }
  if (mDrawBuffer == &buffer && mChangeCount == buffer.GetChangeCount()) {
    return true;
  }
  mDrawBuffer = &buffer;
  mChangeCount = buffer.GetChangeCount();

  const uint vertexSize = vertexCount * uint(sizeof(SVertex));
  rstl::auto_ptr< uchar > vertexData(NEW uchar[vertexSize]);
  SVertex* out = reinterpret_cast< SVertex* >(vertexData.get());
  rstl::vector< uint > indices;
  indices.reserve(count_indices(buffer));
  uint vertex = 0;
  mMeshes.clear();
  for (int i = 0; i < CGraphicsDrawBuffer::kBP_Count; ++i) {
    const TBatchBin& bin = buffer.GetBatchBin(CGraphicsDrawBuffer::EBatchPrimitive(i));
    if (bin.empty() || bin.front().empty()) {
      continue;
    }
    int count = 0;
    for (const TBatch& batch : bin) {
      rstl::uninitialized_copy_n(batch.data(), ulong(batch.size()), out);
      out += batch.size();
      count += batch.size();
    }
    const int firstIndex = indices.size();
    switch (i) {
    case CGraphicsDrawBuffer::kBP_Triangles:
    case CGraphicsDrawBuffer::kBP_Lines:
      for (int j = 0; j != count; ++j) {
        indices.push_back(vertex++);
      }
      mMeshes.push_back(SRenderMesh(skPrimitives[i], uint(firstIndex), uint(count)));
      break;
    case CGraphicsDrawBuffer::kBP_TriangleStrip: {
      TBatchBin::const_iterator batch = bin.begin();
      for (int j = 0; j < batch->size(); ++j) {
        indices.push_back(vertex++);
      }
      for (++batch; batch != bin.end(); ++batch) {
        if (!batch->empty()) {
          // Two corners twice, so that nothing is seen between the strips.
          indices.push_back(vertex - 1);
          indices.push_back(vertex);
          for (int j = 0; j < batch->size(); ++j) {
            indices.push_back(vertex++);
          }
        }
      }
      mMeshes.push_back(
          SRenderMesh(skPrimitives[i], uint(firstIndex), uint(indices.size() - firstIndex)));
      break;
    }
    case CGraphicsDrawBuffer::kBP_LineStrip: {
      for (TBatchBin::const_iterator batch = bin.begin(); batch != bin.end(); ++batch) {
        if (batch != bin.begin() && !batch->empty()) {
          ++vertex;
        }
        for (int j = 1; j < batch->size(); ++j) {
          indices.push_back(vertex++);
          indices.push_back(vertex);
        }
      }
      // They go with the lines.
      SRenderMesh* lines = nullptr;
      for (SRenderMesh& mesh : mMeshes) {
        if (mesh.mPrimitive == kPrim_Lines) {
          lines = &mesh;
          break;
        }
      }
      if (lines == nullptr) {
        mMeshes.push_back(SRenderMesh(kPrim_Lines, uint(firstIndex), 0));
        lines = &mMeshes.back();
      }
      lines->mIndexCount += uint(indices.size() - firstIndex);
      break;
    }
    }
  }

  CGraphicsVertexComponentCollector collector(2);
  collector.Add(kVC_Position, kVDF_Float3);
  collector.Add(kVC_Color0, kVDF_Float4);
  collector.Finalize();
  SBuildVertexBufferParams vertexParams;
  vertexParams.mComponents.swap(collector.Components());
  vertexParams.mVertexCount = vertexCount;
  vertexParams.mBuffers.reserve(1);
  vertexParams.mBuffers.push_back(SVertexDataBuffer(0, kBT_0, vertexData, vertexSize));
  if (!CGraphicsServerDevice::BuildVertexBufferResource(*mVertexBuffer, vertexParams)) {
    return false;
  }
  SBuildIndexBufferParams indexParams;
  indexParams.mDataType = CGraphicsIndexBufferToken::kDT_Uint32;
  indexParams.mSize = uint(indices.size()) * uint(sizeof(uint));
  indexParams.mType = kBT_0;
  indexParams.mData = rstl::auto_ptr< uchar >(reinterpret_cast< uchar* >(indices.data()), false);
  return CGraphicsServerDevice::BuildIndexBufferResource(*mIndexBuffer, indexParams);
}

void CGraphicsDrawBufferExec::Render(CGraphicsDeviceContext& context,
                                     const CMaterialInstance& material,
                                     const CTransform4f& xf) const {
  context.TransformCache().BindModelToWorld(xf);
  for (const SRenderMesh& mesh : mMeshes) {
    CMaterialExec::DrawIndexedMesh(context, *mVertexBuffer, *mIndexBuffer, material,
                                   mesh.mPrimitive, mesh.mFirstIndex, mesh.mIndexCount,
                                   EMaterialTechnique(-1));
  }
}

void CGraphicsDrawBufferExec::Render(CGraphicsDeviceContext& context,
                                     const CMaterialInstanceData& material,
                                     const CTransform4f& xf) const {
  context.TransformCache().BindModelToWorld(xf);
  for (const SRenderMesh& mesh : mMeshes) {
    CMaterialExec::DrawIndexedMesh(context, *mVertexBuffer, *mIndexBuffer, material,
                                   mesh.mPrimitive, mesh.mFirstIndex, mesh.mIndexCount,
                                   EMaterialTechnique(-1));
  }
}

void CGraphicsDrawBufferExec::RenderInstanced(CGraphicsDeviceContext& context,
                                              const CMaterialInstance& material,
                                              const CTransform4f& xf,
                                              const CGraphicsVertexBufferToken& instances,
                                              uint firstInstance, uint instanceCount) const {
  context.TransformCache().BindModelToWorld(xf);
  for (const SRenderMesh& mesh : mMeshes) {
    CMaterialExec::DrawIndexedInstancedMesh(context, *mVertexBuffer, *mIndexBuffer, instances,
                                            material, mesh.mPrimitive, mesh.mFirstIndex,
                                            mesh.mIndexCount, firstInstance, instanceCount,
                                            EMaterialTechnique(-1));
  }
}

void CGraphicsDrawBufferExec::RenderInstanced(CGraphicsDeviceContext& context,
                                              const CMaterialInstanceData& material,
                                              const CTransform4f& xf,
                                              const CGraphicsVertexBufferToken& instances,
                                              uint firstInstance, uint instanceCount) const {
  context.TransformCache().BindModelToWorld(xf);
  for (const SRenderMesh& mesh : mMeshes) {
    CMaterialExec::DrawIndexedInstancedMesh(context, *mVertexBuffer, *mIndexBuffer, instances,
                                            material, mesh.mPrimitive, mesh.mFirstIndex,
                                            mesh.mIndexCount, firstInstance, instanceCount,
                                            EMaterialTechnique(-1));
  }
}

CGraphicsDrawBufferExec::SRenderMesh::SRenderMesh(EPrimitive primitive, uint firstIndex,
                                                  uint indexCount)
: mPrimitive(primitive), mFirstIndex(firstIndex), mIndexCount(indexCount) {}
