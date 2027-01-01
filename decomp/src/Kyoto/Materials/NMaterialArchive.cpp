#include "Kyoto/Materials/NMaterialArchive.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Basics/CFileBasics.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CCRC32.hpp"
#include "Kyoto/FileSystem/CFileSystemRequest.hpp"
#include "Kyoto/FileSystem/CGameFile.hpp"
#include "Kyoto/FileSystem/NGameFile.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CShader.hpp"
#include "Kyoto/Graphics/SBuildShaderParams.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/NGraphicsMaterial.hpp"
#include "Kyoto/Materials/NMaterialAdvancedDepth.hpp"
#include "Kyoto/Materials/NMaterialAmbientBasePass.hpp"
#include "Kyoto/Materials/NMaterialBakedLightingProbeTexture.hpp"
#include "Kyoto/Materials/NMaterialBlend3D.hpp"
#include "Kyoto/Materials/NMaterialBloom.hpp"
#include "Kyoto/Materials/NMaterialBlur.hpp"
#include "Kyoto/Materials/NMaterialCharacter.hpp"
#include "Kyoto/Materials/NMaterialChromaticAberration.hpp"
#include "Kyoto/Materials/NMaterialClearRect.hpp"
#include "Kyoto/Materials/NMaterialClusteredCull.hpp"
#include "Kyoto/Materials/NMaterialClusteredLightPrePass.hpp"
#include "Kyoto/Materials/NMaterialColorAccessibility.hpp"
#include "Kyoto/Materials/NMaterialComputeTest.hpp"
#include "Kyoto/Materials/NMaterialDataView_Model.hpp"
#include "Kyoto/Materials/NMaterialDataView_VFX.hpp"
#include "Kyoto/Materials/NMaterialDecalGeometryStreamOut.hpp"
#include "Kyoto/Materials/NMaterialDecalTrace.hpp"
#include "Kyoto/Materials/NMaterialDecalTraceParams.hpp"
#include "Kyoto/Materials/NMaterialDeferredDecal.hpp"
#include "Kyoto/Materials/NMaterialDeferredDecalGBuffer.hpp"
#include "Kyoto/Materials/NMaterialExperiment.hpp"
#include "Kyoto/Materials/NMaterialFXAA.hpp"
#include "Kyoto/Materials/NMaterialFogParams.hpp"
#include "Kyoto/Materials/NMaterialFogShape.hpp"
#include "Kyoto/Materials/NMaterialFogVolume.hpp"
#include "Kyoto/Materials/NMaterialFont.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/NMaterialHeightfield.hpp"
#include "Kyoto/Materials/NMaterialHistogram.hpp"
#include "Kyoto/Materials/NMaterialLambert.hpp"
#include "Kyoto/Materials/NMaterialLightPrePass.hpp"
#include "Kyoto/Materials/NMaterialLightShafts.hpp"
#include "Kyoto/Materials/NMaterialLumaStats.hpp"
#include "Kyoto/Materials/NMaterialLumaUpdate.hpp"
#include "Kyoto/Materials/NMaterialMorphSprite.hpp"
#include "Kyoto/Materials/NMaterialNV12.hpp"
#include "Kyoto/Materials/NMaterialParticle.hpp"
#include "Kyoto/Materials/NMaterialPhong.hpp"
#include "Kyoto/Materials/NMaterialPhysicallyBased.hpp"
#include "Kyoto/Materials/NMaterialProbeLighting.hpp"
#include "Kyoto/Materials/NMaterialReflectionProbe.hpp"
#include "Kyoto/Materials/NMaterialSSAO.hpp"
#include "Kyoto/Materials/NMaterialShaderComplexity.hpp"
#include "Kyoto/Materials/NMaterialShadowDecalRender.hpp"
#include "Kyoto/Materials/NMaterialShadowDecalStreamOut.hpp"
#include "Kyoto/Materials/NMaterialSimpleColor.hpp"
#include "Kyoto/Materials/NMaterialSimpleDepth.hpp"
#include "Kyoto/Materials/NMaterialSimpleShadow.hpp"
#include "Kyoto/Materials/NMaterialSimpleShadowReceiver.hpp"
#include "Kyoto/Materials/NMaterialSimpleTexture.hpp"
#include "Kyoto/Materials/NMaterialSpriteList.hpp"
#include "Kyoto/Materials/NMaterialStartup.hpp"
#include "Kyoto/Materials/NMaterialStreamOutTest.hpp"
#include "Kyoto/Materials/NMaterialSurface.hpp"
#include "Kyoto/Materials/NMaterialSystemDebugFont.hpp"
#include "Kyoto/Materials/NMaterialTerrain.hpp"
#include "Kyoto/Materials/NMaterialTerrainClutterInstances.hpp"
#include "Kyoto/Materials/NMaterialTerrainOverlay.hpp"
#include "Kyoto/Materials/NMaterialTerrainShadowDecalStreamOut.hpp"
#include "Kyoto/Materials/NMaterialTextureReduce.hpp"
#include "Kyoto/Materials/NMaterialTonemap.hpp"
#include "Kyoto/Materials/NMaterialVariableRateShading.hpp"
#include "Kyoto/Materials/NMaterialVolumetricFog_Generate.hpp"
#include "Kyoto/Materials/NMaterialVolumetricFog_Render.hpp"
#include "Kyoto/Materials/NMaterialWater.hpp"
#include "Kyoto/Materials/NMaterialWaterSurfaceDynamics.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "Kyoto/Streams/CBufferedCompression.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/memory_array.hpp"

namespace NChunkFormat {
extern const CFourCC kForm_RFRM;
}

namespace NMaterialArchive {

const uint skArchiveWriteVersion = 22;
const uint skArchiveReadVersion = 22;
const uint skArchiveMetaWriteVersion = 2;
const uint skArchiveMetaReadVersion = 2;
const uint skRawAdditionalDataVersion = 3;
const CFourCC k4CC_MaterialArchiveMeta('M', 'E', 'T', 'A');
const CFourCC k4CC_MaterialArchive('M', 'T', 'R', 'L');
const CFourCC k4CC_ShadersOGL('S', 'O', 'G', 'L');
const CFourCC k4CC_ShadersDX('S', 'D', 'X', ' ');
const CFourCC k4CC_ShadersGX2('S', 'G', 'X', '2');
const CFourCC k4CC_ShadersNVN('S', 'N', 'V', 'N');
const int kInvalidShaderSource = -1;

typedef rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(35) > TSourceAllocator;

SArchiveMetaData::SArchiveMetaData(const rstl::string& name) : mName(name) {}

SArchiveMetaData::SArchiveMetaData(CInputStream& in) : mName(in) {}

void SArchiveMetaData::PutTo(COutputStream& out) const { mName.PutTo(out); }

SShaderSource::SShaderSource(EShaderSourceState state, const rstl::string& name,
                             const rstl::rc_ptr< uchar >& data, uint size)
: mState(state), mName(name), mData(data), mSize(size) {}

SShaderSource::SShaderSource(CInputStream& in)
: mState(EShaderSourceState(in.ReadUint8())), mName(in), mSize(0) {
  mSize = in.ReadUint32();
  if (mSize != 0) {
    const rstl::rc_ptr< uchar > data =
        rstl::allocate_rc_pod_array< uchar >(TSourceAllocator(), mSize);
    in.Get(data.get(), mSize, CInputStream::kRA_Advance);
    mData = data;
  }
}

void SShaderSource::PutTo(COutputStream& out) const {
  out.WriteUint8(uchar(mState));
  mName.PutTo(out);
  out.WriteUint32(mSize);
  if (mData) {
    out.Put(mData.get(), mSize);
  }
}

static inline UShaderPartRef ReadPart(CInputStream& in) {
  UShaderPartRef part;
  part.mIndex = in.ReadInt32();
  return part;
}

static inline void WritePart(COutputStream& out, const UShaderPartRef& part) {
  out.WriteInt32(int(part.mIndex));
}

SShaderImportDesc::SShaderImportDesc()
: mIdentifier(EMaterialTechnique(-1), NMaterialUtil::CPermutation())
, mHash(0)
, mVertexPart()
, mFragmentPart()
, mGeometryPart()
, mComputePart()
, x40_() {}

SShaderImportDesc::SShaderImportDesc(CInputStream& in)
: mIdentifier(in)
, mHash(in.ReadUint64())
, mVertexPart(ReadPart(in))
, mFragmentPart(ReadPart(in))
, mGeometryPart(ReadPart(in))
, mComputePart(ReadPart(in))
, x40_(ReadPart(in))
, mDefines(in)
, mAdditionalData(in) {}

void SShaderImportDesc::PutTo(COutputStream& out) const {
  mIdentifier.PutTo(out);
  out.WriteUint64(mHash);
  WritePart(out, mVertexPart);
  WritePart(out, mFragmentPart);
  WritePart(out, mGeometryPart);
  WritePart(out, mComputePart);
  WritePart(out, x40_);
  mDefines.PutTo(out);
  mAdditionalData.PutTo(out);
}

SShaderImportRange::SShaderImportRange(int first, int end) : mFirst(first), mEnd(end) {}

SMaterialImportDesc::SMaterialImportDesc(const CGuid& materialId, uint hashId,
                                         const rstl::string& name, ushort version,
                                         rstl::vector< uchar >&& additionalData)
: mMaterialId(materialId)
, mHashId(hashId)
, mName(name)
, mVersion(version)
, mAdditionalData(rstl::move(additionalData)) {}

SMaterialImportDesc::SMaterialImportDesc(const CGuid& materialId, uint hashId,
                                         const rstl::string& name, ushort version,
                                         const rstl::vector< uchar >& additionalData)
: mMaterialId(materialId)
, mHashId(hashId)
, mName(name)
, mVersion(version)
, mAdditionalData(additionalData) {}

static inline void SkipString(CInputStream& in) {
  const int length = in.ReadInt32();
  in.SkipAhead(size_t(length));
}

SMaterialImportDesc::SMaterialImportDesc(CInputStream& in)
: mMaterialId(in)
, mHashId(in.ReadUint32())
, mName((SkipString(in), rstl::string()))
, mVersion(in.ReadUint16()) {
  const int count = in.ReadInt32();
  mShaders.reserve(ulong(count));
  for (int i = 0; i < count; ++i) {
    mShaders.emplace_back(in);
  }
  mAdditionalData = rstl::vector< uchar >(in);
}

void SMaterialImportDesc::PutTo(COutputStream& out, SMaterialTOCEntry* entry) const {
  mMaterialId.PutTo(out);
  out.WriteUint32(mHashId);
  mName.PutTo(out);
  out.WriteUint16(mVersion);
  out.WriteInt32(mShaders.size());
  size_t start = out.GetWrittenBytes();
  for (int i = 0; i < mShaders.size(); ++i) {
    mShaders[i].PutTo(out);
    if (entry != nullptr) {
      entry->mShaders.push_back(SShaderTOCEntry(mShaders[i].mIdentifier, uint(start),
                                                uint(out.GetWrittenBytes() - start)));
      start = out.GetWrittenBytes();
    }
  }
  start = out.GetWrittenBytes();
  mAdditionalData.PutTo(out);
  if (entry != nullptr) {
    entry->mAdditionalData = SBufferTOCEntry(uint(start), uint(out.GetWrittenBytes() - start));
  }
}

uint build_material_hash_id(const rstl::vector< uchar >& additionalData) {
  return additionalData.empty()
             ? 0
             : CCRC32::Calculate(additionalData.data(), additionalData.size(), ~0u);
}

SBufferTOCEntry::SBufferTOCEntry(uint offset, uint size) : mOffset(offset), mSize(size) {}

SBufferTOCEntry::SBufferTOCEntry(CInputStream& in)
: mOffset(in.ReadUint32()), mSize(in.ReadUint32()) {}

void SBufferTOCEntry::PutTo(COutputStream& out) const {
  out.WriteUint32(mOffset);
  out.WriteUint32(mSize);
}

SShaderTOCEntry::SShaderTOCEntry(const CShaderIdentifier& identifier, uint offset, uint size)
: mIdentifier(identifier), mOffset(offset), mSize(size) {}

SShaderTOCEntry::SShaderTOCEntry(CInputStream& in)
: mIdentifier(in), mOffset(in.ReadUint32()), mSize(in.ReadUint32()) {}

void SShaderTOCEntry::PutTo(COutputStream& out) const {
  mIdentifier.PutTo(out);
  out.WriteUint32(mOffset);
  out.WriteUint32(mSize);
}

SMaterialTOCEntry::SMaterialTOCEntry(const CGuid& materialId, uint hashId,
                                     const rstl::string& name, ushort version)
: mMaterialId(materialId)
, mHashId(hashId)
, mName(name)
, mVersion(version)
, mAdditionalData(0, 0) {}

SMaterialTOCEntry::SMaterialTOCEntry(CInputStream& in)
: mMaterialId(in)
, mHashId(in.ReadUint32())
, mName((SkipString(in), rstl::string()))
, mVersion(in.ReadUint16())
, mShaders(in)
, mAdditionalData(in) {}

void SMaterialTOCEntry::PutTo(COutputStream& out) const {
  mMaterialId.PutTo(out);
  out.WriteUint32(mHashId);
  mName.PutTo(out);
  out.WriteUint16(mVersion);
  mShaders.PutTo(out);
  mAdditionalData.PutTo(out);
}

SMaterialArchiveTOC::SMaterialArchiveTOC() {}

SMaterialArchiveTOC::SMaterialArchiveTOC(CInputStream& in) : mParts(in), mMaterials(in) {}

void SMaterialArchiveTOC::PutTo(COutputStream& out) const {
  mParts.PutTo(out);
  mMaterials.PutTo(out);
}

IMaterialImporter::~IMaterialImporter() {}

SMaterialImportState::SMaterialImportState()
: mState(kS_Read), mStates(0xff), mMaterial(0), mShader(0), mShadersPerStep(-1) {}

bool ShouldRebuildShader(const CShader* shader, const SShaderImportDesc& desc) {
  return shader == nullptr || shader->GetShaderHash() != desc.mHash;
}

SBuildShaderParams
BuildShaderParams(const CGuid& materialId, const SShaderImportDesc& desc,
                  const rstl::ncrc_ptr< IShaderSharedBufferCache >& sharedBuffers) {
  SBuildShaderParams params;
  params.mMaterialId = materialId;
  params.mIdentifier = desc.mIdentifier;
  params.mHash = desc.mHash;
  params.mVertexPart = desc.mVertexPart.mPart;
  params.mFragmentPart = desc.mFragmentPart.mPart;
  params.mGeometryPart = desc.mGeometryPart.mPart;
  params.mComputePart = desc.mComputePart.mPart;
  params.mDefines = desc.mDefines;
  params.mAdditionalData = desc.mAdditionalData.empty() ? nullptr : &desc.mAdditionalData;
  params.mSharedBuffers = sharedBuffers;
  return params;
}

EShaderSourceState GetShaderPartSourceState(const CShaderPart& part) {
  return part.GetState() == CShaderPart::kSt_Text ? kSSS_Text : kSSS_Compiled;
}

static inline int GetIndex(const UShaderPartRef& part) {
  return part.mIndex == kInvalidShaderSource ? kInvalidShaderSource : int(part.mIndex);
}

static inline int TakeIndex(UShaderPartRef& part) {
  const int index = GetIndex(part);
  part.mPart = nullptr;
  return index;
}

static inline void FindPart(UShaderPartRef& part, int index,
                            const rstl::vector< CShaderPart >& parts) {
  if (index != kInvalidShaderSource) {
    part.mPart = &parts[index];
  }
}

static inline void FindParts(SShaderImportDesc& shader, const rstl::vector< CShaderPart >& parts) {
  const int vertex = TakeIndex(shader.mVertexPart);
  const int fragment = TakeIndex(shader.mFragmentPart);
  const int geometry = TakeIndex(shader.mGeometryPart);
  const int compute = TakeIndex(shader.mComputePart);
  FindPart(shader.mVertexPart, vertex, parts);
  FindPart(shader.mFragmentPart, fragment, parts);
  FindPart(shader.mGeometryPart, geometry, parts);
  FindPart(shader.mComputePart, compute, parts);
}

static inline void NextState(SMaterialImportState& state) {
  state.mState = SMaterialImportState::EState(state.mState + 1);
}

static inline void ReadShaders(CInputStream& in, SMaterialImportState& state) {
  const uint flags = in.ReadUint32();
  if ((flags & 1) != 0) {
    in.ReadUint32(); // its size
    const SMaterialArchiveTOC toc(in);
  }

  const int partCount = in.ReadInt32();
  state.mParts.reserve(ulong(long(state.mParts.size()) + partCount));
  for (int i = 0; i < partCount; ++i) {
    const SShaderSource source(in);
    const CShaderPart part(CShaderPart::kSo_Archive,
                           source.mState == kSSS_Text ? CShaderPart::kSt_Text
                                                      : CShaderPart::kSt_Compiled,
                           source.mName, source.mData, source.mSize);
    state.mParts.push_back(part);
  }

  const uint materialCount = in.ReadUint32();
  state.mMaterials.reserve(materialCount);
  for (uint i = 0; i < materialCount; ++i) {
    state.mMaterials.emplace_back(in);
  }
  NextState(state);
}

// False when it is of another version.
static inline bool ReadArchive(CInputStream& in, const CFourCC& shaderType,
                               SMaterialImportState& state) {
  if (CFourCC::PeekFourCC(in) == NChunkFormat::kForm_RFRM) {
    if (CFormDescriptor::PeekForm(in).GetType() == k4CC_MaterialArchiveMeta) {
      const CFormDescriptor meta(in);
      in.SkipAhead(meta.GetSize());
    }
    if (CFormDescriptor::PeekForm(in).GetType() == k4CC_MaterialArchive) {
      const CFormDescriptor form(in);
      if (form.GetVersion() != skArchiveReadVersion) {
        return false;
      }
      ulong left = form.GetSize();
      while (left != 0) {
        const CChunkDescriptor chunk(in);
        if (chunk.GetType() == shaderType) {
          ReadShaders(in, state);
          break;
        }
        left -= chunk.GetWholeSize();
        in.SkipAhead(chunk.GetSize());
      }
    }
  }
  return true;
}

rstl::ncrc_ptr< CMaterial > BuildMaterial(const SMaterialImportDesc& desc) {
  if (const SMaterialFunctionDesc* const function = NGraphicsMaterial::FindMaterialFunctionDesc(desc.mMaterialId)) {
    return function->mBuild(desc);
  }
  return rstl::make_ncrc_ptr< CMaterial_Featured >(desc, desc.mMaterialId, CMaterial_Featured::kPL_WhileUsed);
}

bool ImportMaterialArchive(CInputStream& in, const CFourCC& shaderType,
                           SMaterialImportState& state, IMaterialImporter& importer) {
  const long start = CStopwatch::Now();
  bool late = false;
  while (state.mState != SMaterialImportState::kS_Done && !late && state.IsWanted(state.mState)) {
    switch (state.mState) {
    case SMaterialImportState::kS_Read:
      if (!ReadArchive(in, shaderType, state)) {
        return false;
      }
      if (state.mState == SMaterialImportState::kS_Read) {
        state.mState = SMaterialImportState::kS_Done;
        return true;
      }
      break;
    case SMaterialImportState::kS_Materials:
      for (SMaterialImportDesc& material : state.mMaterials) {
        if (!importer.Exec(material, SShaderImportRange(0, 0))) {
          return false;
        }
      }
      NextState(state);
      break;
    case SMaterialImportState::kS_Shaders:
      if (state.mMaterial < state.mMaterials.size()) {
        SMaterialImportDesc& material = state.mMaterials[state.mMaterial];
        const int count = material.mShaders.size();
        const int end = state.mShadersPerStep == -1 || state.mShader + state.mShadersPerStep > count
                            ? count
                            : state.mShader + state.mShadersPerStep;
        const SShaderImportRange range(state.mShader, end);
        for (int i = range.mFirst; i != range.mEnd; ++i) {
          FindParts(material.mShaders[i], state.mParts);
        }
        if (!importer.Exec(material, range)) {
          return false;
        }
        state.mShader += range.mEnd - range.mFirst;
        if (state.mShader == material.mShaders.size()) {
          ++state.mMaterial;
          state.mShader = 0;
        }
      }
      if (state.mMaterial >= state.mMaterials.size()) {
        state.mState = SMaterialImportState::kS_Done;
      }
      break;
    default:
      break;
    }
    late = state.mMaxSeconds.valid() &&
           CStopwatch::ToSeconds(CStopwatch::Now() - start) > *state.mMaxSeconds;
  }
  return true;
}

static inline void MakeRoom(rstl::vector< uchar >& buffer, uint size) {
  if (uint(buffer.size()) < size) {
    buffer.resize_uninitialized(size);
  }
}

static CShaderPart ReadPart(rstl::vector< uchar >& buffer, IFileBase& file,
                            const SBufferTOCEntry& entry, size_t base) {
  MakeRoom(buffer, entry.mSize);
  file.SeekRead(buffer.data(), entry.mSize, IFileBase::kSO_Set, long(base + entry.mOffset));
  CMemoryInStream in(buffer.data(), entry.mSize, CMemoryInStream::kOS_NotOwned);
  const SShaderSource source(in);
  return CShaderPart(CShaderPart::kSo_Archive,
                     source.mState == kSSS_Text ? CShaderPart::kSt_Text : CShaderPart::kSt_Compiled,
                     source.mName, source.mData, source.mSize);
}

static inline bool IsBefore(const SShaderTOCEntry& entry, const CShaderIdentifier& identifier) {
  return entry.mIdentifier < identifier;
}

// One material of the archive. Parts that a shader uses more than once are read once.
static inline bool ImportEntry(IFileBase& file, const SMaterialArchiveTOC& toc,
                               const SMaterialTOCEntry& entry, size_t base,
                               rstl::vector< CShaderPart >& parts, IMaterialImporter& importer,
                               const NMaterialFormat::SMaterialIdentifier& identifier) {
  rstl::vector< uchar > buffer;
  MakeRoom(buffer, entry.mAdditionalData.mSize);
  file.SeekRead(buffer.data(), entry.mAdditionalData.mSize, IFileBase::kSO_Set,
                long(base + entry.mAdditionalData.mOffset));
  CMemoryInStream dataIn(buffer.data(), entry.mAdditionalData.mSize, CMemoryInStream::kOS_NotOwned);
  SMaterialImportDesc material(entry.mMaterialId, entry.mHashId, entry.mName, entry.mVersion,
                               rstl::vector< uchar >(dataIn));

  rstl::vector< uint > wanted;
  wanted.reserve(ulong(identifier.mShaders.size()));
  for (const NMaterialFormat::CMaterialIdentifierShaderEntry& shader : identifier.mShaders) {
    typedef rstl::vector< SShaderTOCEntry >::const_iterator TIterator;
    const TIterator end = entry.mShaders.end();
    TIterator found = rstl::lower_bound(entry.mShaders.begin(), end, shader.GetShader(), IsBefore);
    if (found == end || shader.GetShader() < found->mIdentifier) {
      found = end;
    }
    wanted.push_back(uint(found - entry.mShaders.begin()));
    if (found == end) {
      return false;
    }
  }
  rstl::sort(wanted.begin(), wanted.end());
  wanted.erase(rstl::unique(wanted.begin(), wanted.end(), rstl::equal_to< uint >()), wanted.end());

  parts.clear();
  parts.reserve(ulong(wanted.size() * 4));
  material.mShaders.reserve(ulong(wanted.size()));
  for (const uint index : wanted) {
    const SShaderTOCEntry& shaderEntry = entry.mShaders[int(index)];
    MakeRoom(buffer, shaderEntry.mSize);
    file.SeekRead(buffer.data(), shaderEntry.mSize, IFileBase::kSO_Set,
                  long(base + shaderEntry.mOffset));
    CMemoryInStream in(buffer.data(), shaderEntry.mSize, CMemoryInStream::kOS_NotOwned);
    SShaderImportDesc shader(in);
    const int vertex = GetIndex(shader.mVertexPart);
    const int fragment = GetIndex(shader.mFragmentPart);
    const int geometry = GetIndex(shader.mGeometryPart);
    const int compute = GetIndex(shader.mComputePart);
    if (compute >= 0 && compute < toc.mParts.size()) {
      parts.push_back(ReadPart(buffer, file, toc.mParts[compute], base));
      shader.mVertexPart.mPart = nullptr;
      shader.mFragmentPart.mPart = nullptr;
      shader.mGeometryPart.mPart = nullptr;
      shader.mComputePart.mPart = &parts.back();
    } else if (vertex == fragment || vertex == geometry) {
      parts.push_back(ReadPart(buffer, file, toc.mParts[vertex], base));
      const CShaderPart* const part = &parts.back();
      shader.mVertexPart.mPart = part;
      shader.mFragmentPart.mPart = fragment == kInvalidShaderSource ? nullptr : part;
      shader.mGeometryPart.mPart = geometry == kInvalidShaderSource ? nullptr : part;
      shader.mComputePart.mPart = nullptr;
    } else {
      parts.push_back(ReadPart(buffer, file, toc.mParts[vertex], base));
      shader.mVertexPart.mPart = &parts.back();
      shader.mFragmentPart.mPart = nullptr;
      if (fragment != kInvalidShaderSource) {
        parts.push_back(ReadPart(buffer, file, toc.mParts[fragment], base));
        shader.mFragmentPart.mPart = &parts.back();
      }
      shader.mGeometryPart.mPart = nullptr;
      if (geometry != kInvalidShaderSource) {
        parts.push_back(ReadPart(buffer, file, toc.mParts[geometry], base));
        shader.mGeometryPart.mPart = &parts.back();
      }
      shader.mComputePart.mPart = nullptr;
    }
    material.mShaders.push_back(shader);
  }
  return importer.Exec(material, SShaderImportRange(0, material.mShaders.size()));
}

static inline bool ImportChunk(IFileBase& file, char* head, rstl::vector< CShaderPart >& parts,
                               IMaterialImporter& importer,
                               const NMaterialFormat::SMaterialIdentifier& identifier) {
  file.SeekRead(head, 4, IFileBase::kSO_Cur, 0);
  CMemoryInStream flagsIn(head, 4, CMemoryInStream::kOS_NotOwned);
  if ((flagsIn.ReadUint32() & 1) == 0) {
    return false;
  }
  file.SeekRead(head, 4, IFileBase::kSO_Cur, 0);
  CMemoryInStream sizeIn(head, 4, CMemoryInStream::kOS_NotOwned);
  rstl::vector< uchar > table;
  table.resize_uninitialized(sizeIn.ReadUint32());
  file.SeekRead(table.data(), size_t(table.size()), IFileBase::kSO_Cur, 0);
  CMemoryInStream tableIn(table.data(), size_t(table.size()), CMemoryInStream::kOS_NotOwned);
  const SMaterialArchiveTOC toc(tableIn);
  const size_t base = file.GetFilePosition();
  for (const SMaterialTOCEntry& entry : toc.mMaterials) {
    if (entry.mMaterialId == identifier.mMaterialId && entry.mHashId == identifier.mHashId) {
      return ImportEntry(file, toc, entry, base, parts, importer, identifier);
    }
  }
  return false;
}

bool ImportMaterialArchiveWithTOC(IFileBase& file, const CFourCC& shaderType,
                                  rstl::vector< CShaderPart >& parts, IMaterialImporter& importer,
                                  const NMaterialFormat::SMaterialIdentifier& identifier) {
  static const size_t kFormSize = 32;
  static const size_t kChunkSize = 24;
  alignas(8) char head[80];
  file.SeekRead(head, 4, IFileBase::kSO_Set, 0);
  if (*reinterpret_cast< const CFourCC* >(head) != NChunkFormat::kForm_RFRM) {
    return true;
  }
  file.SeekRead(head, kFormSize, IFileBase::kSO_Set, 0);
  long start = 0;
  {
    CMemoryInStream in(head, kFormSize, CMemoryInStream::kOS_NotOwned);
    const CFormDescriptor form(in);
    if (form.GetType() == k4CC_MaterialArchiveMeta) {
      start = long(form.GetSize() + kFormSize);
    }
  }
  file.SeekRead(head, kFormSize, IFileBase::kSO_Set, start);
  CMemoryInStream in(head, kFormSize, CMemoryInStream::kOS_NotOwned);
  const CFormDescriptor form(in);
  if (form.GetType() != k4CC_MaterialArchive) {
    return true;
  }
  if (form.GetVersion() != skArchiveReadVersion) {
    return false;
  }
  ulong left = form.GetSize();
  while (left != 0) {
    file.SeekRead(head, kChunkSize, IFileBase::kSO_Cur, 0);
    CMemoryInStream chunkIn(head, kChunkSize, CMemoryInStream::kOS_NotOwned);
    const CChunkDescriptor chunk(chunkIn);
    if (chunk.GetType() == shaderType) {
      if (!ImportChunk(file, head, parts, importer, identifier)) {
        return false;
      }
    } else {
      file.Seek(IFileBase::kSO_Cur, long(chunk.GetSize()));
    }
    left -= chunk.GetWholeSize();
  }
  return true;
}

bool ReadArchiveMetaData(CInputStream& in, SArchiveMetaData& metaData) {
  if (CFourCC::PeekFourCC(in) == NChunkFormat::kForm_RFRM &&
      CFormDescriptor::PeekForm(in).GetType() == k4CC_MaterialArchiveMeta) {
    const CFormDescriptor form(in);
    if (form.GetVersion() == skArchiveMetaReadVersion) {
      metaData = SArchiveMetaData(in);
      return true;
    }
  }
  return false;
}

bool UpdateMaterialLibraryFromArchive(CInputStream& in, SMaterialImportState& state,
                                      IMaterialImporter* importer) {
  const CMemory::COverrideAllocationHintPusher hint(IAllocator::EHint(0x100));
  const CFourCC* shaderType = &k4CC_ShadersOGL;
  switch (CGraphicsServerDevice::GetGraphicsAPI()) {
  case kGA_OGL:
    break;
  case kGA_DX:
    shaderType = &k4CC_ShadersDX;
    break;
  case kGA_GX2:
    shaderType = &k4CC_ShadersGX2;
    break;
  case kGA_NVN:
    shaderType = &k4CC_ShadersNVN;
    break;
  default:
    return false;
  }
  rstl::optional_object< CMaterialExec::CMaterialImporter > own;
  if (importer == nullptr) {
    own = CMaterialExec::CMaterialImporter();
    importer = &*own;
  }
  return ImportMaterialArchive(in, *shaderType, state, *importer);
}

bool ImportStartupArchive() {
  const uchar* const compressed = NMaterialStartup::get_startup_archive_compressed_buffer();
  const uint compressedSize = uint(NMaterialStartup::get_startup_archive_buffer_compressed_size());
  const uint size = uint(NMaterialStartup::get_startup_archive_buffer_uncompressed_size());
  const rstl::single_ptr< uchar > data(static_cast< uchar* >(CMemory::Alloc(
      size, IAllocator::kHI_None, IAllocator::kSC_Default, 8, "NA", "uint8")));
  CBufferedCompression::DecompressBuffer(compressed, compressedSize, data.get(), size);
  CMemoryInStream in(data.get(), size);
  SMaterialImportState state;
  return UpdateMaterialLibraryFromArchive(in, state, nullptr);
}

// The name is a guess: the game's has none.
class CMaterialArchiveAsyncLoader : public IMaterialArchiveAsyncLoader {
public:
  explicit CMaterialArchiveAsyncLoader(const rstl::string& path)
  : mStage(kLS_Start)
  , mFile(CFileBasics::GetInputFile(path, IAllocator::kHI_None))
  , mSize(0) {}
  ~CMaterialArchiveAsyncLoader() override { NGameFile::cancel_read_request(mRequest); }

  void Update(const rstl::optional_object< float >& maxSeconds) override;
  bool IsDone() const override { return mStage == kLS_Done; }
  bool HasFailed() const override { return mStage == kLS_Failed; }

private:
  enum EStage { kLS_Start, kLS_Read, kLS_Wait, kLS_Import, kLS_Done, kLS_Failed };

  inline void NextStage() { mStage = EStage(mStage + 1); }

  EStage mStage;
  rstl::single_ptr< IFileBase > mFile;
  SMaterialImportState mState;
  rstl::single_ptr< uchar > mData;
  uint mSize;
  rstl::ncrc_ptr< CFileSystemRequest > mRequest;
};
CHECK_SIZEOF(CMaterialArchiveAsyncLoader, 0x78);

void CMaterialArchiveAsyncLoader::Update(const rstl::optional_object< float >& maxSeconds) {
  switch (mStage) {
  case kLS_Start:
    mStage = kLS_Read;
    [[fallthrough]];
  case kLS_Read:
    mSize = uint(mFile->GetFileSize());
    mData = rstl::single_ptr< uchar >(static_cast< uchar* >(
        CMemory::Alloc(mSize, IAllocator::EHint(2), IAllocator::kSC_Default,
                       mFile->GetReadAlignment(), "NA", "uint8")));
    mRequest = mFile->AsyncRead(mData.get(), mSize, IFileBase::kSO_Set, 0, IFileBase::kPR_Default);
    NextStage();
    [[fallthrough]];
  case kLS_Wait:
    if (!mRequest->IsComplete()) {
      break;
    }
    mRequest = rstl::ncrc_ptr< CFileSystemRequest >();
    NextStage();
    [[fallthrough]];
  case kLS_Import: {
    mState.mMaxSeconds = maxSeconds;
    mState.mShadersPerStep = 10;
    CMemoryInStream in(mData.get(), mSize);
    UpdateMaterialLibraryFromArchive(in, mState, nullptr);
    if (mState.mState == SMaterialImportState::kS_Done) {
      NextStage();
    }
    break;
  }
  default:
    break;
  }
}

IMaterialArchiveAsyncLoader::~IMaterialArchiveAsyncLoader() {}

rstl::single_ptr< IMaterialArchiveAsyncLoader > BuildAsyncLoader(const rstl::string& path) {
  return rstl::single_ptr< IMaterialArchiveAsyncLoader >(NEW CMaterialArchiveAsyncLoader(path));
}

// Every material of the engine, in the order that the game makes them.
static SMaterialFunctionDesc sFunctionDescs[] = {
    NMaterialLightPrePass::get_function_desc(),
    NMaterialFont::get_function_desc(),
    NMaterialSystemDebugFont::get_function_desc(),
    NMaterialDataView_Model::get_function_desc(),
    NMaterialDataView_VFX::get_function_desc(),
    NMaterialSurface::get_function_desc(),
    NMaterialLambert::get_function_desc(),
    NMaterialPhong::get_function_desc(),
    NMaterialPhysicallyBased::get_function_desc(),
    NMaterialParticle::get_swoosh_function_desc(),
    NMaterialParticle::get_sprite_function_desc(),
    NMaterialParticle::get_vecsprite_function_desc(),
    NMaterialParticle::get_quad_function_desc(),
    NMaterialFogShape::get_function_desc(),
    NMaterialFogVolume::get_function_desc(),
    NMaterialWater::get_function_desc(),
    NMaterialWaterSurfaceDynamics::get_function_desc(),
    NMaterialAmbientBasePass::get_function_desc(),
    NMaterialClusteredLightPrePass::get_function_desc(),
    NMaterialClusteredCull::get_function_desc(),
    NMaterialSimpleColor::get_function_desc(),
    NMaterialSimpleTexture::get_function_desc(),
    NMaterialSimpleDepth::get_function_desc(),
    NMaterialFogParams::get_function_desc(),
    NMaterialSimpleShadow::get_function_desc(),
    NMaterialSimpleShadowReceiver::get_function_desc(),
    NMaterialProbeLighting::get_function_desc(),
    NMaterialClearRect::get_function_desc(),
    NMaterialNV12::get_function_desc(),
    NMaterialFXAA::get_function_desc(),
    NMaterialBloom::get_function_desc(),
    NMaterialTonemap::get_function_desc(),
    NMaterialHistogram::get_function_desc(),
    NMaterialSSAO::get_function_desc(),
    NMaterialLumaStats::get_function_desc(),
    NMaterialBlur::get_function_desc(),
    NMaterialComputeTest::get_function_desc(),
    NMaterialTerrain::get_function_desc(),
    NMaterialTerrainClutterInstances::get_function_desc(),
    NMaterialTerrainOverlay::get_function_desc(),
    NMaterialTerrainShadowDecalStreamOut::get_function_desc(),
    NMaterialDeferredDecal::get_function_desc(),
    NMaterialDeferredDecalGBuffer::get_function_desc(),
    NMaterialCharacter::get_function_desc(),
    NMaterialAdvancedDepth::get_function_desc(),
    NMaterialLightShafts::get_function_desc(),
    NMaterialExperiment::get_function_desc(),
    NMaterialTextureReduce::get_function_desc(),
    NMaterialChromaticAberration::get_function_desc(),
    NMaterialReflectionProbe::get_function_desc(),
    NMaterialSpriteList::get_function_desc(),
    NMaterialMorphSprite::get_function_desc(),
    NMaterialVolumetricFog_Generate::get_function_desc(),
    NMaterialVolumetricFog_Render::get_function_desc(),
    NMaterialStreamOutTest::get_function_desc(),
    NMaterialBakedLightingProbeTexture::get_function_desc(),
    NMaterialShadowDecalStreamOut::get_function_desc(),
    NMaterialShadowDecalRender::get_function_desc(),
    NMaterialLumaUpdate::get_function_desc(),
    NMaterialHeightfield::get_function_desc(),
    NMaterialBlend3D::get_function_desc(),
    NMaterialDecalGeometryStreamOut::get_function_desc(),
    NMaterialDecalTrace::get_function_desc(),
    NMaterialDecalTraceParams::get_function_desc(),
    NMaterialVariableRateShading::get_function_desc(),
    NMaterialShaderComplexity::get_function_desc(),
    NMaterialColorAccessibility::get_function_desc(),
};

void AddEngineMaterialFunctionDescs(rstl::reserved_vector< rstl::memory_array< const SMaterialFunctionDesc >, 2 >& descriptions) {
  rstl::sort(sFunctionDescs, sFunctionDescs + 67, SMaterialFunctionDescCompareTypeId());
  descriptions.push_back(rstl::memory_array< const SMaterialFunctionDesc >(sFunctionDescs, 67));
}

} // namespace NMaterialArchive
