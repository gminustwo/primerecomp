#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Materials/NMaterialArchive.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "rstl/initializer_list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsIndexBufferToken;
class CGraphicsVertexBufferToken;
class CMaterial;
class CMaterialInstance;
class CMaterialInstanceData;
class CShader;
class IMaterialShaderVisitor;
class IShaderSharedBufferCache;
struct SVertexBufferBindLayout;
namespace NMaterialFormat {
class CMaterialIdentifierRuntime;
class CMaterialResourceToken;
struct SMaterialIdentifier;
} // namespace NMaterialFormat

namespace NMaterialExec {

// Whether the one who asked has to put the material where all are. The values' names are guesses.
enum EResponsibleForInstall : uchar { kRFI_No, kRFI_Yes };

// A material that is being loaded. Nobody can draw with it until it is installed. The names are
// guesses.
class IMaterialConstruction {
public:
  virtual ~IMaterialConstruction() {}
  virtual bool IsInstalled() const = 0;
  virtual rstl::ncrc_ptr< CMaterial >& Material() = 0;
  virtual void Install() = 0;
};

} // namespace NMaterialExec

// Knows every kind of material there is and draws with them.
class CMaterialExec {
public:
  // Puts the materials of an archive where all are.
  class CMaterialImporter : public NMaterialArchive::IMaterialImporter {
  public:
    ~CMaterialImporter() override;
    bool Exec(NMaterialArchive::SMaterialImportDesc& material,
              const NMaterialArchive::SShaderImportRange& shaders) override;
  };

  static bool Initialize();
  static bool Shutdown();

  // Take in what is in an archive.
  static bool UpdateMaterialCache(const rstl::string& path);
  static bool UpdateMaterialCache(const uchar* data, uint size);
  // Makes the material when there is none like it yet.
  static const rstl::ncrc_ptr< CMaterial >&
  InitializeMaterial(const NMaterialArchive::SMaterialImportDesc& desc);
  // The one that is being loaded, or a new one.
  static rstl::rc_ptr< NMaterialExec::IMaterialConstruction >
  FindMaterialConstruction(const NMaterialArchive::SMaterialImportDesc& desc,
                           NMaterialExec::EResponsibleForInstall& responsible);

  // False when a material can't say what it has.
  static bool BuildIdentifiersForLoadedMaterials(
      rstl::vector< NMaterialFormat::SMaterialIdentifier >& identifiers);
  static int
  AlterMaterialReferenceCounts(const NMaterialFormat::CMaterialIdentifierRuntime& identifier,
                               int change, uint* counts,
                               const rstl::optional_object< float, true >& lifetime);
  static bool FlushUnusedMaterialPermutations();

  // The identifier can be null.
  static const CShader*
  FindMaterialShader(const CMaterialInstance& instance,
                     const NMaterialFormat::CMaterialIdentifierRuntime* identifier,
                     SMaterialDrawInfo& info);
  static void VisitCachedMaterialShaders(IMaterialShaderVisitor& visitor);

  // A handle is the type's place among those that were asked for.
  static int RetrieveCachedMaterialHandleByTypeId(const CGuid& type);
  static CGuid RetrieveCachedMaterialIdByHandle(uint handle);
  static bool MaterialHandleIsOfValue(uint handle, std::initializer_list< CGuid > types);

  // The buffers of variables that the shaders of all materials share.
  static rstl::ncrc_ptr< IShaderSharedBufferCache > GlobalSharedBufferCache();
  // For all shaders of the instance's material.
  static bool BindCachedMaterialData(CGraphicsDeviceContext& context,
                                     const CMaterialInstance& instance, TMaterialDataMask mask);
  static bool UnbindCachedMaterialData(CGraphicsDeviceContext& context,
                                       const CMaterialInstance& instance, TMaterialDataMask mask);

  // The material that was applied, null when it couldn't be. It has to be detached after drawing.
  static const CMaterial* ApplyMaterial(CGraphicsDeviceContext& context,
                                        const CMaterialInstance& instance,
                                        SMaterialDrawInfo& info);
  static const CMaterial* ApplyMaterial(CGraphicsDeviceContext& context,
                                        const CMaterialInstanceData& data,
                                        SMaterialDrawInfo& info);

  // With the shaders that were chosen for the instance when it was made.
  static const CMaterial*
  ApplyMaterialWithResource(CGraphicsDeviceContext& context, const CMaterialInstance& instance,
                            const NMaterialFormat::CMaterialResourceToken& resource,
                            SMaterialDrawInfo& info);

  static void DrawInstancedMesh(CGraphicsDeviceContext& context,
                                const CGraphicsVertexBufferToken& vertexBuffer,
                                const CGraphicsVertexBufferToken& instances,
                                const CMaterialInstanceData& material, EPrimitive primitive,
                                uint firstVertex, uint vertexCount, uint firstInstance,
                                uint instanceCount, EMaterialTechnique technique);
  static void DrawInstancedMesh(CGraphicsDeviceContext& context,
                                const CGraphicsVertexBufferToken& vertexBuffer,
                                const CGraphicsVertexBufferToken& instances,
                                const CMaterialInstance& material, EPrimitive primitive,
                                uint firstVertex, uint vertexCount, uint firstInstance,
                                uint instanceCount, EMaterialTechnique technique);
  static void DrawInstancedMesh(CGraphicsDeviceContext& context,
                                const CGraphicsVertexBufferToken& vertexBuffer,
                                const CMaterialInstanceData& material, EPrimitive primitive,
                                uint firstVertex, uint vertexCount, uint instanceCount,
                                EMaterialTechnique technique);
  static void DrawInstancedMesh(CGraphicsDeviceContext& context,
                                const CGraphicsVertexBufferToken& vertexBuffer,
                                const CMaterialInstance& material, EPrimitive primitive,
                                uint firstVertex, uint vertexCount, uint instanceCount,
                                EMaterialTechnique technique);
  static void DrawIndexedInstancedMesh(CGraphicsDeviceContext& context,
                                       const CGraphicsVertexBufferToken& vertexBuffer,
                                       const CGraphicsIndexBufferToken& indexBuffer,
                                       const CGraphicsVertexBufferToken& instances,
                                       const CMaterialInstanceData& material, EPrimitive primitive,
                                       uint firstIndex, uint indexCount, uint firstInstance,
                                       uint instanceCount, EMaterialTechnique technique);
  static void DrawIndexedInstancedMesh(CGraphicsDeviceContext& context,
                                       const CGraphicsVertexBufferToken& vertexBuffer,
                                       const CGraphicsIndexBufferToken& indexBuffer,
                                       const CGraphicsVertexBufferToken& instances,
                                       const CMaterialInstance& material, EPrimitive primitive,
                                       uint firstIndex, uint indexCount, uint firstInstance,
                                       uint instanceCount, EMaterialTechnique technique);
  // With a resource's shaders. False when nothing was drawn.
  static bool DrawIndexedInstancedMeshWithResource(
      CGraphicsDeviceContext& context, const CGraphicsVertexBufferToken& vertexBuffer,
      const CGraphicsIndexBufferToken& indexBuffer, const CGraphicsVertexBufferToken& instances,
      const CMaterialInstance& material, const NMaterialFormat::CMaterialResourceToken& resource,
      EPrimitive primitive, uint firstIndex, uint indexCount, uint firstInstance,
      uint instanceCount, EMaterialTechnique technique);
  // The other technique is for when the first can't be drawn with.
  static void DrawIndexedInstancedMeshWithResource(
      CGraphicsDeviceContext& context, const CGraphicsVertexBufferToken& vertexBuffer,
      const CGraphicsIndexBufferToken& indexBuffer, const CGraphicsVertexBufferToken& instances,
      const CMaterialInstance& material, const NMaterialFormat::CMaterialResourceToken& resource,
      EPrimitive primitive, uint firstIndex, uint indexCount, uint firstInstance,
      uint instanceCount, EMaterialTechnique technique, EMaterialTechnique otherTechnique);
  static bool DrawIndexedInstancedMeshWithResource(
      CGraphicsDeviceContext& context, const SVertexBufferBindLayout& vertexBuffers,
      const CGraphicsIndexBufferToken& indexBuffer, const CMaterialInstance& material,
      const NMaterialFormat::CMaterialResourceToken& resource, EPrimitive primitive,
      uint firstIndex, uint indexCount, uint firstInstance, uint instanceCount,
      EMaterialTechnique technique);
  static void DrawIndexedInstancedMeshWithResource(
      CGraphicsDeviceContext& context, const SVertexBufferBindLayout& vertexBuffers,
      const CGraphicsIndexBufferToken& indexBuffer, const CMaterialInstance& material,
      const NMaterialFormat::CMaterialResourceToken& resource, EPrimitive primitive,
      uint firstIndex, uint indexCount, uint firstInstance, uint instanceCount,
      EMaterialTechnique technique, EMaterialTechnique otherTechnique);
  static void DrawIndexedMesh(CGraphicsDeviceContext& context,
                              const CGraphicsVertexBufferToken& vertexBuffer,
                              const CGraphicsIndexBufferToken& indexBuffer,
                              const CMaterialInstanceData& material, EPrimitive primitive,
                              uint firstIndex, uint indexCount, EMaterialTechnique technique);
  static void DrawIndexedMesh(CGraphicsDeviceContext& context,
                              const CGraphicsVertexBufferToken& vertexBuffer,
                              const CGraphicsIndexBufferToken& indexBuffer,
                              const CMaterialInstance& material, EPrimitive primitive,
                              uint firstIndex, uint indexCount, EMaterialTechnique technique);
  static void DrawIndexedMeshOffset(CGraphicsDeviceContext& context,
                                    const CGraphicsVertexBufferToken& vertexBuffer,
                                    const CGraphicsIndexBufferToken& indexBuffer,
                                    const CMaterialInstance& material, EPrimitive primitive,
                                    uint firstVertex, uint firstIndex, uint indexCount,
                                    EMaterialTechnique technique);
  static bool DrawIndexedMeshWithResource(CGraphicsDeviceContext& context,
                                          const SVertexBufferBindLayout& vertexBuffers,
                                          const CGraphicsIndexBufferToken& indexBuffer,
                                          const CMaterialInstance& material,
                                          const NMaterialFormat::CMaterialResourceToken& resource,
                                          EPrimitive primitive, uint firstIndex, uint indexCount,
                                          EMaterialTechnique technique);
  static void DrawIndexedMeshWithResource(CGraphicsDeviceContext& context,
                                          const SVertexBufferBindLayout& vertexBuffers,
                                          const CGraphicsIndexBufferToken& indexBuffer,
                                          const CMaterialInstance& material,
                                          const NMaterialFormat::CMaterialResourceToken& resource,
                                          EPrimitive primitive, uint firstIndex, uint indexCount,
                                          EMaterialTechnique technique,
                                          EMaterialTechnique otherTechnique);
  static bool DrawIndexedMeshWithResource(CGraphicsDeviceContext& context,
                                          const CGraphicsVertexBufferToken& vertexBuffer,
                                          const CGraphicsIndexBufferToken& indexBuffer,
                                          const CMaterialInstance& material,
                                          const NMaterialFormat::CMaterialResourceToken& resource,
                                          EPrimitive primitive, uint firstIndex, uint indexCount,
                                          EMaterialTechnique technique);
  static void DrawIndexedMeshWithResource(CGraphicsDeviceContext& context,
                                          const CGraphicsVertexBufferToken& vertexBuffer,
                                          const CGraphicsIndexBufferToken& indexBuffer,
                                          const CMaterialInstance& material,
                                          const NMaterialFormat::CMaterialResourceToken& resource,
                                          EPrimitive primitive, uint firstIndex, uint indexCount,
                                          EMaterialTechnique technique,
                                          EMaterialTechnique otherTechnique);
  static void DrawMesh(CGraphicsDeviceContext& context,
                       const CGraphicsVertexBufferToken& vertexBuffer,
                       const CMaterialInstanceData& material, EPrimitive primitive,
                       uint firstVertex, uint vertexCount, EMaterialTechnique technique);
  static void DrawMesh(CGraphicsDeviceContext& context,
                       const CGraphicsVertexBufferToken& vertexBuffer,
                       const CMaterialInstance& material, EPrimitive primitive, uint firstVertex,
                       uint vertexCount, EMaterialTechnique technique);
  static void DispatchCompute(CGraphicsDeviceContext& context,
                              const CMaterialInstanceData& material, uint x, uint y, uint z);
  static void DispatchCompute(CGraphicsDeviceContext& context, const CMaterialInstance& material,
                              uint x, uint y, uint z);
};

// Keeps the shared buffers filled in with an instance's data.
class CScopedMaterialDataCache {
public:
  CScopedMaterialDataCache(CGraphicsDeviceContext& context, const CMaterialInstance& instance,
                           TMaterialDataMask mask);
  ~CScopedMaterialDataCache();

private:
  CGraphicsDeviceContext& mContext;
  const CMaterialInstance& mInstance;
  TMaterialDataMask mMask;
};
CHECK_SIZEOF(CScopedMaterialDataCache, 0x20);

// Keeps a material applied, to draw with it more than once.
class CScopedMaterialBind {
public:
  CScopedMaterialBind(CGraphicsDeviceContext& context, const CMaterialInstanceData& material,
                      const SMaterialDrawInfo& info);
  CScopedMaterialBind(CGraphicsDeviceContext& context, const CMaterialInstance& material,
                      const SMaterialDrawInfo& info);
  CScopedMaterialBind(CGraphicsDeviceContext& context, const CMaterialInstance& material,
                      const NMaterialFormat::CMaterialResourceToken& resource,
                      const SMaterialDrawInfo& info);
  ~CScopedMaterialBind();

  inline bool IsBound() const { return mMaterial != nullptr; } // the name is a guess

private:
  CGraphicsDeviceContext& mContext;
  const CMaterial* mMaterial; // null when it couldn't be applied
  SMaterialDrawInfo mInfo;
};
CHECK_SIZEOF(CScopedMaterialBind, 0x168);
