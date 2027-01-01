#pragma once

#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CMaterialCache.hpp"
#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Graphics/CRenderMesh.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CMaterial;
class CMaterialInstance;
struct SMaterialDrawInfo;

namespace NModelLod {
class CPickParams;
}

// The meshes of a level of detail, by when they are drawn. The names are guesses.
enum EMeshGroup { kMG_All, kMG_Unsorted, kMG_Sorted, kMG_Shadow, kMG_4, kMG_Count };

// Where the levels of detail start. The names are guesses.
struct SRenderModelLODRule {
  enum EType { kT_None = -1, kT_CameraDistance = 1, kT_ScreenSize = 2 };

  SRenderModelLODRule();

  EType mType;
  rstl::reserved_vector< float, 8 > mDistances; // squares
};
CHECK_SIZEOF(SRenderModelLODRule, 0x28);

// The numbers of the meshes, which are in one list for all levels. The name is a guess.
struct SRenderModelLOD {
  rstl::memory_array< const ushort > mMeshes[kMG_Count];
};
CHECK_SIZEOF(SRenderModelLOD, 0x50);

// What a model's file says of its meshes.
struct SMeshLoadInformation {
  SMeshLoadInformation();

  rstl::vector< CRenderMesh > mMeshes;
  rstl::vector< ushort > mMeshNumbers;
  rstl::vector< SRenderModelLOD > mLods;
  rstl::vector< uchar > mMeshClasses;    // two bits for each mesh
  rstl::vector< uchar > mTwoSidedMeshes; // one
  rstl::single_ptr< SRenderModelLODRule > mLodRule;
};
CHECK_SIZEOF(SMeshLoadInformation, 0x58);

// More about some kinds of models.
class IModelCustomData {
public:
  virtual ~IModelCustomData();
  virtual void PutTo(COutputStream& out) const = 0;
};

// A model as it was loaded, shared by everything that draws it. The names of the fields are guesses.
class CRenderModel {
public:
  typedef rstl::vector< rstl::ncrc_ptr< CGraphicsVertexBufferToken > > TVertexBuffers;
  typedef rstl::vector< rstl::ncrc_ptr< CGraphicsIndexBufferToken > > TIndexBuffers;
  typedef rstl::vector< rstl::rc_ptr< CModelDataSource > > TDataSources;

  CRenderModel();
  ~CRenderModel();

  void TakeOwnership(SMeshLoadInformation&& meshes, CMaterialCache&& materials, TVertexBuffers&& vertexBuffers,
                     TIndexBuffers&& indexBuffers, TDataSources&& dataSources,
                     rstl::single_ptr< IModelCustomData >&& customData, const CAABox& bounds);

  // radiusSquared is that of a sphere around the model, scale what the square of the distance is multiplied with.
  uint PickLodLevel(const NModelLod::CPickParams& params, const CVector3f& center, float radiusSquared,
                    float scale) const;
  uint PickLodLevelByCameraDistance(const SRenderModelLODRule& rule, const NModelLod::CPickParams& params,
                                    const CVector3f& center, float scale) const;
  uint PickLodLevelByScreenSize(const NModelLod::CPickParams& params, const CVector3f& center,
                                float radiusSquared) const;
  void PickLodLevels(const NModelLod::CPickParams& params, const CVector3f* centers, const float* radiiSquared,
                     const float* scales, uchar* levels, uint count) const;
  uint GetBiasedLodLevel(const NModelLod::CPickParams& params, uint level) const;

  // The material that was applied. When it can't be, the second instance is tried before the first, then the other
  // technique. Null when nothing works; else it has to be detached after drawing.
  const CMaterial* SetupMaterialForRenderMesh(CGraphicsDeviceContext& context, const CRenderMesh& mesh,
                                              const CMaterialInstance& instance, const CMaterialInstance* fallback,
                                              EMaterialTechnique fallbackTechnique, SMaterialDrawInfo& info) const;
  bool SetupMaterialAndRenderMesh(CGraphicsDeviceContext& context, const CRenderMesh& mesh,
                                  const CMaterialInstance& instance, const CMaterialInstance* fallback,
                                  EMaterialTechnique fallbackTechnique, SMaterialDrawInfo& info) const;
  void RenderMeshInstancedNoMaterial(CGraphicsDeviceContext& context, const CRenderMesh& mesh,
                                     SMaterialDrawInfo& info) const;
  void RenderMeshNoMaterial(CGraphicsDeviceContext& context, const CRenderMesh& mesh) const;

  bool AnyMeshesHaveAllFlags(TMeshFlags flags) const;
  bool ModelAllowsVertexBlend() const;
  bool ModelAllowsAnyLighting() const;
  bool ModelAllowsBakedLightingProbes() const;

  // The names are guesses.
  inline const rstl::vector< CRenderMesh >& GetMeshes() const { return mMeshes; }
  inline const rstl::vector< SRenderModelLOD >& GetLods() const { return mLods; }
  inline const rstl::memory_array< const ushort >& GetMeshes(uint lod, EMeshGroup group) const {
    return mLods[lod].mMeshes[group];
  }
  inline NModelFormat::EMeshClass GetMeshClass(uint mesh) const {
    return NModelFormat::EMeshClass((mMeshClasses[mesh >> 2] >> ((mesh & 3) << 1)) & 3);
  }
  inline bool IsMeshTwoSided(uint mesh) const { return (mTwoSidedMeshes[mesh >> 3] >> (mesh & 7)) & 1; }
  inline const CMaterialCache& GetMaterialCache() const { return mMaterials; }
  inline const TVertexBuffers& GetVertexBuffers() const { return mVertexBuffers; }
  inline const TIndexBuffers& GetIndexBuffers() const { return mIndexBuffers; }
  inline const CGraphicsVertexBufferToken& GetVertexBuffer(const CRenderMesh& mesh) const {
    return *mVertexBuffers[mesh.GetVertexBufferIndex()];
  }
  inline const CGraphicsIndexBufferToken& GetIndexBuffer(const CRenderMesh& mesh) const {
    return *mIndexBuffers[mesh.GetIndexBufferIndex()];
  }
  inline const CAABox& GetBounds() const { return mBounds; }
  inline const TDataSources& GetDataSources() const { return mDataSources; }
  inline const IModelCustomData* GetCustomData() const { return mCustomData.get(); }

private:
  rstl::vector< CRenderMesh > mMeshes;
  rstl::vector< SRenderModelLOD > mLods;
  rstl::vector< ushort > mMeshNumbers;
  rstl::vector< uchar > mMeshClasses;
  rstl::vector< uchar > mTwoSidedMeshes;
  CMaterialCache mMaterials;
  TVertexBuffers mVertexBuffers;
  TIndexBuffers mIndexBuffers;
  CAABox mBounds;
  TDataSources mDataSources;
  rstl::single_ptr< SRenderModelLODRule > mLodRule;
  rstl::single_ptr< IModelCustomData > mCustomData;
};
CHECK_SIZEOF(CRenderModel, 0xd8);
