#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/Graphics/CShaderPart.hpp"
#include "Kyoto/Materials/CShaderDefines.hpp"
#include "Kyoto/Materials/CShaderIdentifier.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CMaterial;
class COutputStream;
class CShader;
class IFileBase;
class IShaderSharedBufferCache;
struct SBuildShaderParams;
struct SMaterialFunctionDesc;
namespace NMaterialFormat {
struct SMaterialIdentifier;
}

// The files that hold materials with their shaders. The names of the fields are guesses.
namespace NMaterialArchive {

extern const uint skArchiveWriteVersion;
extern const uint skArchiveReadVersion;
extern const uint skArchiveMetaWriteVersion;
extern const uint skArchiveMetaReadVersion;
extern const uint skRawAdditionalDataVersion;
extern const CFourCC k4CC_MaterialArchiveMeta;
extern const CFourCC k4CC_MaterialArchive;
extern const CFourCC k4CC_ShadersOGL;
extern const CFourCC k4CC_ShadersDX;
extern const CFourCC k4CC_ShadersGX2;
extern const CFourCC k4CC_ShadersNVN;
extern const int kInvalidShaderSource;

struct SArchiveMetaData {
  SArchiveMetaData(const rstl::string& name);
  SArchiveMetaData(CInputStream& in);
  void PutTo(COutputStream& out) const;

  rstl::string mName;
};
CHECK_SIZEOF(SArchiveMetaData, 0x18);

enum EShaderSourceState { kSSS_Text, kSSS_Compiled };

struct SShaderSource {
  SShaderSource(EShaderSourceState state, const rstl::string& name,
                const rstl::rc_ptr< uchar >& data, uint size);
  SShaderSource(CInputStream& in);
  void PutTo(COutputStream& out) const;

  EShaderSourceState mState;
  rstl::string mName;
  rstl::rc_ptr< uchar > mData;
  uint mSize;
};
CHECK_SIZEOF(SShaderSource, 0x38);

// In a file the number of the part, or kInvalidShaderSource; later where it is.
union UShaderPartRef {
  long mIndex;
  const CShaderPart* mPart;
};

// The parts' names are guesses, but for the first and the compute part.
struct SShaderImportDesc {
  SShaderImportDesc();
  SShaderImportDesc(CInputStream& in);
  void PutTo(COutputStream& out) const;

  CShaderIdentifier mIdentifier;
  ulong mHash;
  UShaderPartRef mVertexPart;
  UShaderPartRef mFragmentPart;
  UShaderPartRef mGeometryPart;
  UShaderPartRef mComputePart;
  UShaderPartRef x40_; // never looked up
  CShaderDefines mDefines;
  rstl::vector< uchar > mAdditionalData;
};
CHECK_SIZEOF(SShaderImportDesc, 0x80);

struct SShaderImportRange {
  SShaderImportRange(int first, int end);

  int mFirst;
  int mEnd;
};
CHECK_SIZEOF(SShaderImportRange, 0x8);

// Where something is, from the end of the table.
struct SBufferTOCEntry {
  SBufferTOCEntry(uint offset, uint size);
  SBufferTOCEntry(CInputStream& in);
  void PutTo(COutputStream& out) const;

  uint mOffset;
  uint mSize;
};
CHECK_SIZEOF(SBufferTOCEntry, 0x8);

struct SShaderTOCEntry {
  SShaderTOCEntry(const CShaderIdentifier& identifier, uint offset, uint size);
  SShaderTOCEntry(CInputStream& in);
  void PutTo(COutputStream& out) const;

  CShaderIdentifier mIdentifier;
  uint mOffset;
  uint mSize;
};
CHECK_SIZEOF(SShaderTOCEntry, 0x20);

struct SMaterialTOCEntry {
  SMaterialTOCEntry(const CGuid& materialId, uint hashId, const rstl::string& name, ushort version);
  SMaterialTOCEntry(CInputStream& in);
  void PutTo(COutputStream& out) const;

  CGuid mMaterialId;
  uint mHashId;
  rstl::string mName; // not kept when it is read
  ushort mVersion;
  rstl::vector< SShaderTOCEntry > mShaders;
  SBufferTOCEntry mAdditionalData;
};
CHECK_SIZEOF(SMaterialTOCEntry, 0x50);

struct SMaterialArchiveTOC {
  SMaterialArchiveTOC();
  SMaterialArchiveTOC(CInputStream& in);
  void PutTo(COutputStream& out) const;

  rstl::vector< SBufferTOCEntry > mParts;
  rstl::vector< SMaterialTOCEntry > mMaterials;
};
CHECK_SIZEOF(SMaterialArchiveTOC, 0x20);

struct SMaterialImportDesc {
  SMaterialImportDesc(const CGuid& materialId, uint hashId, const rstl::string& name,
                      ushort version, rstl::vector< uchar >&& additionalData);
  SMaterialImportDesc(const CGuid& materialId, uint hashId, const rstl::string& name,
                      ushort version, const rstl::vector< uchar >& additionalData);
  SMaterialImportDesc(CInputStream& in);
  // Also says in the entry where each shader and the additional data are.
  void PutTo(COutputStream& out, SMaterialTOCEntry* entry) const;

  CGuid mMaterialId;
  uint mHashId;
  rstl::string mName; // not kept when it is read
  ushort mVersion;
  rstl::vector< SShaderImportDesc > mShaders;
  rstl::vector< uchar > mAdditionalData;
  rstl::vector< rstl::ncrc_ptr< CShader > > mBuilt;
};
CHECK_SIZEOF(SMaterialImportDesc, 0x68);

class IMaterialImporter {
public:
  virtual ~IMaterialImporter();
  virtual bool Exec(SMaterialImportDesc& material, const SShaderImportRange& shaders) = 0;
};

// How far the import of one archive is.
struct SMaterialImportState {
  enum EState { kS_Read, kS_Materials, kS_Shaders, kS_Done };

  SMaterialImportState();

  inline bool IsWanted(EState state) const { return (mStates & (1 << state)) != 0; }

  EState mState;
  uchar mStates; // the ones to go through, a bit each
  rstl::vector< CShaderPart > mParts;
  rstl::vector< SMaterialImportDesc > mMaterials;
  int mMaterial;
  int mShader;
  int mShadersPerStep; // -1: all of a material's
  rstl::optional_object< float > mMaxSeconds;
};
CHECK_SIZEOF(SMaterialImportState, 0x40);

// Reads an archive in the background and imports it bit by bit. The functions' names are guesses.
class IMaterialArchiveAsyncLoader {
public:
  virtual ~IMaterialArchiveAsyncLoader();
  // Without a time it imports ten shaders.
  virtual void Update(const rstl::optional_object< float >& maxSeconds) = 0;
  virtual bool IsDone() const = 0;
  virtual bool HasFailed() const = 0;
};

uint build_material_hash_id(const rstl::vector< uchar >& additionalData);

bool ShouldRebuildShader(const CShader* shader, const SShaderImportDesc& desc);
SBuildShaderParams
BuildShaderParams(const CGuid& materialId, const SShaderImportDesc& desc,
                  const rstl::ncrc_ptr< IShaderSharedBufferCache >& sharedBuffers);
EShaderSourceState GetShaderPartSourceState(const CShaderPart& part);
rstl::ncrc_ptr< CMaterial > BuildMaterial(const SMaterialImportDesc& desc);

// False when it can't be read. Stops when the time is over, to be called again.
bool ImportMaterialArchive(CInputStream& in, const CFourCC& shaderType,
                           SMaterialImportState& state, IMaterialImporter& importer);
// Only one material, with the shaders of it that are asked for. The archive has to have a table, and
// the parts stay the caller's.
bool ImportMaterialArchiveWithTOC(IFileBase& file, const CFourCC& shaderType,
                                  rstl::vector< CShaderPart >& parts, IMaterialImporter& importer,
                                  const NMaterialFormat::SMaterialIdentifier& identifier);
rstl::single_ptr< IMaterialArchiveAsyncLoader > BuildAsyncLoader(const rstl::string& path);
bool ReadArchiveMetaData(CInputStream& in, SArchiveMetaData& metaData);
// The code of the engine's own materials, for NGraphicsMaterial::SetMaterialDescriptions.
void AddEngineMaterialFunctionDescs(rstl::reserved_vector< rstl::memory_array< const SMaterialFunctionDesc >, 2 >& descriptions);
// The one in the program itself.
bool ImportStartupArchive();
// Without an importer the materials go where all are.
bool UpdateMaterialLibraryFromArchive(CInputStream& in, SMaterialImportState& state,
                                      IMaterialImporter* importer);

} // namespace NMaterialArchive
