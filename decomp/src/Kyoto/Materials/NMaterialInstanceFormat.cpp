#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/STextureUsageInfo.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialInstanceDataBuilder.hpp"
#include "Kyoto/Materials/NGraphicsMaterial.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CChunkDescriptor.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

namespace NChunkFormat {
extern const CFourCC kForm_RFRM;
}

namespace NMaterialInstanceFormat {

// The names of the values are guesses, but for the numbers'.
enum EDataType {
  kDT_Int1 = NCustomMaterial::kDT_Int1,
  kDT_Float4 = NCustomMaterial::kDT_Float4,
  kDT_Color = NCustomMaterial::kDT_Color,
  kDT_Texture2D = 5,
  kDT_Texture2DArray,
  kDT_TextureCube,
  kDT_Texture3D,
  kDT_Int4 = NCustomMaterial::kDT_Int4,
};

// For a texture that the file leaves out.
static inline rstl::ncrc_ptr< CGraphicsTextureToken > get_black_texture(uchar type) {
  rstl::ncrc_ptr< CGraphicsTextureToken > texture;
  switch (type) {
  case kDT_Texture2D:
    texture = CGraphicsUtilCache::Get()->GetBlackTexture();
    break;
  case kDT_Texture2DArray:
    texture = CGraphicsUtilCache::Get()->GetBlackTextureArray();
    break;
  case kDT_TextureCube:
    texture = CGraphicsUtilCache::Get()->GetBlackCubeMap();
    break;
  case kDT_Texture3D:
    texture = CGraphicsUtilCache::Get()->GetBlackTextureVolume();
    break;
  }
  return texture;
}

static inline void load_data(CMaterialInstanceDataBuilder& builder, CInputStream& in, IObjectStore& store,
                             const CObjectId& id) {
  const uint count = in.ReadUint32();
  for (uint i = 0; i != count; ++i) {
    const uchar type = in.ReadUint8();
    const EMaterialDataId dataId = NGraphicsMaterial::MaterialDataIdFromFourCC(CFourCC(in));
    switch (type) {
    case kDT_Int1:
      builder.AddInt(dataId, in.ReadInt32());
      break;
    case kDT_Float4:
    case kDT_Color:
      builder.AddColor(dataId, CColor4f(in));
      break;
    case kDT_Texture2D:
    case kDT_Texture2DArray:
    case kDT_TextureCube:
    case kDT_Texture3D: {
      const CGuid textureId(in);
      STextureUsageInfo usage(in);
      if (textureId == CGuid::skInvalidGuidBase) {
        const rstl::ncrc_ptr< CGraphicsTextureToken > texture = get_black_texture(type);
        if (texture) {
          builder.AddTextureRaw(dataId, texture);
        }
      } else {
        if ((usage.mWrapU == ETextureWrap(4) || usage.mWrapV == ETextureWrap(4) || usage.mWrapW == ETextureWrap(4)) &&
            usage.mBorder == ETextureBorder(-1)) {
          usage.mBorder = ETextureBorder(0);
        }
        const TCachedToken< CGraphicsTextureToken > texture(
            store.GetObj(NTextureFormat::build_texture_tag(CObjectId(textureId), id)));
        builder.AddTextureToken(dataId, texture, usage);
      }
      break;
    }
    case kDT_Int4:
      builder.AddInt4(dataId, CVector4i(in));
      break;
    }
  }
}

static inline TMaterialFlags load_flags(CInputStream& in) {
  TMaterialFlags flags;
  for (uint left = in.ReadUint32(); left != 0; --left) {
    const EMaterialFlag flag = NGraphicsMaterial::MaterialFlagFromFourCC(CFourCC(in));
    if (flag == EMaterialFlag(-1)) {
      break;
    }
    flags.Set(flag, true);
  }
  return flags;
}

static const CFactoryFnReturn FMaterialInstanceFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data,
                                                       int size, IObjectStore* store) {
  const CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size, CMemoryInStream::kOS_NotOwned);
  if (CFourCC::PeekFourCC(in) != NChunkFormat::kForm_RFRM) {
    return CFactoryFnReturn();
  }
  const CFormDescriptor form(in);
  const CChunkDescriptor chunk(in);
  const CGuid type(in);
  const CGuid materialId(in);
  const uint materialSetHash = in.ReadUint32();
  const NMaterialInstance::TTraits traits(in.ReadUint8());
  const uint cullMode = in.ReadUint32();
  const uint blendMode = in.ReadUint32();
  rstl::vector< NMaterialInstance::CVariableDesc > variables(in);
  CMaterialInstanceDataBuilder builder;
  load_data(builder, in, *store, tag.GetRequester());
  const TMaterialFlags flags = load_flags(in);
  rstl::single_ptr< CMaterialInstanceData > instance = builder.Finalize(type, flags);
  CMaterialInstanceData_NoData noData(type, TMaterialFlags());
  TToken< NMaterialFormat::CMaterialResourceToken > material(
      store->GetObj(NMaterialFormat::build_tag(CObjectId(materialId), tag.GetRequester())));
  NMaterialInstance::CMaterialInstanceResource* const resource = NEW NMaterialInstance::CMaterialInstanceResource(
      rstl::move(instance), rstl::move(noData), rstl::move(material), rstl::move(variables), materialSetHash,
      traits, ECullMode(cullMode), EBlendMode(blendMode));
  return CFactoryFnReturn(rstl::auto_ptr< IObj >(
      NEW TObjOwnerDerivedFromIObj< NMaterialInstance::CMaterialInstanceResource >(resource)));
}

uint get_asset_type() { return 'MATI'; }

CObjectTag build_tag(const CObjectId& id, const CObjectId& requester) {
  return CObjectTag('MATI', id, requester, nullptr);
}

static inline SFactoryDefinition make_factory_def(SFactoryDefinition::TFactory factory, uint type) {
  SFactoryDefinition definition;
  definition.mFactory = factory;
  definition.x8_ = 0;
  definition.mType = type;
  return definition;
}

const SFactoryDefinition& material_instance_factory_def() {
  static const SFactoryDefinition definition = make_factory_def(&FMaterialInstanceFactory, 'MATI');
  return definition;
}

} // namespace NMaterialInstanceFormat
