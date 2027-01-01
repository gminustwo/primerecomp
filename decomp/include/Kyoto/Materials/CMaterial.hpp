#pragma once

#include "Kyoto/CGuid.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CMaterialInstance;
class CMaterialSharedBufferCache;
class CShader;
class CShaderIdentifier;
class IMaterialShaderVisitor;
struct SMaterialDrawInfo;
namespace NMaterialArchive {
struct SMaterialImportDesc;
struct SShaderImportRange;
} // namespace NMaterialArchive
namespace NMaterialFormat {
class CMaterialIdentifierRuntime;
struct SMaterialIdentifier;
} // namespace NMaterialFormat

// What a material is applied with.
class CMaterialParams {
public:
  CMaterialParams(const CMaterialInstance& instance);

  inline const CMaterialInstance& GetInstance() const { return *mInstance; }

private:
  const CMaterialInstance* mInstance;
};

// A kind of material: its shaders and how they are chosen.
class CMaterial {
public:
  CMaterial(const CGuid& type);
  virtual ~CMaterial();

  virtual bool BuildFromArchive(NMaterialArchive::SMaterialImportDesc& desc,
                                const NMaterialArchive::SShaderImportRange& range) = 0;
  virtual bool
  BuildFromArchive_AnyThread(NMaterialArchive::SMaterialImportDesc& desc,
                             const NMaterialArchive::SShaderImportRange& range) const = 0;
  virtual bool
  BuildFromArchive_GraphicsThread(NMaterialArchive::SMaterialImportDesc& desc,
                                  const NMaterialArchive::SShaderImportRange& range) = 0;
  virtual const CShader*
  FindMatchingShader(const CMaterialParams& params, const SMaterialDrawInfo& info,
                     const NMaterialFormat::CMaterialIdentifierRuntime* identifier) const = 0;
  // These three are false when it can't be drawn with.
  virtual bool ApplyMaterial(CGraphicsDeviceContext& context, const CMaterialParams& params,
                             SMaterialDrawInfo& info) const = 0;
  virtual bool
  ApplyIdentifiedMaterial(CGraphicsDeviceContext& context, const CMaterialParams& params,
                          const NMaterialFormat::CMaterialIdentifierRuntime& identifier,
                          SMaterialDrawInfo& info) const;
  virtual bool
  ApplyRedirectedMaterial(CGraphicsDeviceContext& context, const CMaterialParams& params,
                          const NMaterialFormat::CMaterialIdentifierRuntime& identifier,
                          SMaterialDrawInfo& info) const;
  virtual bool DetachMaterial(CGraphicsDeviceContext& context, SMaterialDrawInfo& info) const;
  virtual bool
  BuildIdentifierFromLoadedMaterial(NMaterialFormat::SMaterialIdentifier& identifier) const;
  virtual int
  AlterPermutationReferenceCounts(const NMaterialFormat::CMaterialIdentifierRuntime& identifier,
                                  int change, uint* counts,
                                  const rstl::optional_object< float, true >& lifetime);
  virtual bool FlushUnusedPermutations();
  virtual void VisitShaders_GraphicsThread(IMaterialShaderVisitor& visitor) const = 0;

  inline const CGuid& GetType() const { return mType; }
  // Null when the material has none.
  inline const CMaterialSharedBufferCache* GetSharedBufferCache() const {
    return mSharedBufferCache.get();
  }

  static bool ExportInvalidMaterialPermutations(const CMaterialParams& params,
                                                NMaterialFormat::SMaterialIdentifier& identifier);

protected:
  bool ApplyShader(CGraphicsDeviceContext& context, const CShaderIdentifier& identifier,
                   CShader& shader, const CMaterialParams& params) const;

  CGuid mType;
  rstl::ncrc_ptr< CMaterialSharedBufferCache > mSharedBufferCache;
};
CHECK_SIZEOF(CMaterial, 0x28);
