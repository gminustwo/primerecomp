#include "Kyoto/Materials/CLayeredTextureData.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialTextureRawData.hpp"
#include "Kyoto/Materials/CMaterialTextureTokenData.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CLayeredTextureBaseData::SBlendRegs::SBlendRegs(const CColor4f& layer0, const CColor4f& layer1,
                                                const CColor4f& blend)
: mLayer0(layer0), mLayer1(layer1), mBlend(blend) {}

CLayeredTextureBaseData::SBlendRegs::SBlendRegs(CInputStream& in)
: mLayer0(in), mLayer1(in), mBlend(in) {}

void CLayeredTextureBaseData::SBlendRegs::PutTo(COutputStream& out) const {
  mLayer0.PutTo(out);
  mLayer1.PutTo(out);
  mBlend.PutTo(out);
}

CLayeredTextureBaseData::SBlendRegs CLayeredTextureBaseData::SBlendRegs::BuildAdd() {
  return SBlendRegs(CColor4f(1.0f, 1.0f, 1.0f, 1.0f), CColor4f(1.0f, 1.0f, 1.0f, 0.0f),
                    CColor4f(0.0f, 0.0f, 0.0f, 1.0f));
}

CLayeredTextureBaseData::SBlendRegs CLayeredTextureBaseData::SBlendRegs::BuildSubtract() {
  return SBlendRegs(CColor4f(1.0f, 1.0f, 1.0f, 1.0f), CColor4f(-1.0f, -1.0f, -1.0f, 0.0f),
                    CColor4f(0.0f, 0.0f, 0.0f, 1.0f));
}

CLayeredTextureBaseData::SBlendRegs CLayeredTextureBaseData::SBlendRegs::BuildMultiply() {
  return SBlendRegs(CColor4f(0.0f, 0.0f, 0.0f, 0.0f), CColor4f(0.0f, 0.0f, 0.0f, 1.0f),
                    CColor4f(0.0f, 0.0f, 0.0f, 0.0f));
}

CLayeredTextureBaseData::SBlendRegs CLayeredTextureBaseData::SBlendRegs::BuildOverlay() {
  return SBlendRegs(CColor4f(1.0f, 1.0f, 1.0f, 1.0f), CColor4f(1.0f, 1.0f, 1.0f, 0.0f),
                    CColor4f(0.0f, 0.0f, 0.0f, 0.0f));
}

CLayeredTextureBaseData::CLayeredTextureBaseData(EMaterialDataId id, EBlendControl blendControl,
                                                 const SBlendRegs& regs, TFlags flags)
: CMaterialData(id, kMDT_CPLX)
, mBlendControl(blendControl)
, mBlendRegs(regs)
, mFlags(flags) {}

CLayeredTextureBaseData::CLayeredTextureBaseData(EMaterialDataId id, CInputStream& in)
: CMaterialData(id, kMDT_CPLX)
, mBlendControl(EBlendControl(in.ReadInt32()))
, mBlendRegs(in)
, mFlags(in.ReadUint8()) {}

void CLayeredTextureBaseData::PutTo(COutputStream& out, EBlendControl blendControl,
                                    const SBlendRegs& regs, TFlags flags) {
  out.WriteInt32(blendControl);
  regs.PutTo(out);
  out.WriteUint8(flags.GetBits());
}

static CMaterialTextureData* LoadTexture(EMaterialDataId id, const CObjectId& owner,
                                         IObjectStore& store, CInputStream& in) {
  const CObjectId textureId(in);
  if (textureId == CObjectId::Invalid()) {
    return nullptr;
  }
  const uint type = __builtin_bswap32(NTextureFormat::k4CC_TextureAsset.GetValue());
  const TToken< CGraphicsTextureToken > texture =
      store.GetObj(CObjectTag(type, textureId, owner, nullptr));
  const STextureUsageInfo usage(in);
  return NEW CMaterialTextureTokenData(id, texture, usage);
}

CLayeredTextureData::CLayeredTextureData(EMaterialDataId id, const CObjectId& owner,
                                         IObjectStore& store, CInputStream& in)
: CLayeredTextureBaseData(id, in)
, mTexture0(LoadTexture(id, owner, store, in))
, mTexture1(LoadTexture(id, owner, store, in))
, mBlendTexture(LoadTexture(id, owner, store, in)) {}

CLayeredTextureData::CLayeredTextureData(EMaterialDataId id, EBlendControl blendControl,
                                         const SBlendRegs& regs, TFlags flags)
: CLayeredTextureBaseData(id, blendControl, regs, flags) {}

CLayeredTextureData::CLayeredTextureData(EMaterialDataId id, EBlendControl blendControl,
                                         const SBlendRegs& regs, TFlags flags,
                                         TTexturePtr&& texture0, TTexturePtr&& texture1,
                                         TTexturePtr&& blendTexture)
: CLayeredTextureBaseData(id, blendControl, regs, flags)
, mTexture0(static_cast< TTexturePtr&& >(texture0))
, mTexture1(static_cast< TTexturePtr&& >(texture1))
, mBlendTexture(static_cast< TTexturePtr&& >(blendTexture)) {}

void CLayeredTextureData::PutTo(COutputStream& out, EBlendControl blendControl,
                                const SBlendRegs& regs, TFlags flags, const CObjectId& texture0,
                                const STextureUsageInfo& usage0, const CObjectId& texture1,
                                const STextureUsageInfo& usage1, const CObjectId& blendTexture,
                                const STextureUsageInfo& blendUsage) {
  CLayeredTextureBaseData::PutTo(out, blendControl, regs, flags);
  texture0.PutTo(out);
  if (texture0 != CObjectId::Invalid()) {
    usage0.PutTo(out);
  }
  texture1.PutTo(out);
  if (texture1 != CObjectId::Invalid() && blendControl != kBC_Disabled) {
    usage1.PutTo(out);
  }
  blendTexture.PutTo(out);
  if (blendTexture != CObjectId::Invalid() && blendControl == kBC_Separate) {
    blendUsage.PutTo(out);
  }
}

CLayeredTextureData* CLayeredTextureData::BuildBlack(EMaterialDataId id) {
  auto* data = NEW CLayeredTextureData(id, kBC_Embedded, SBlendRegs::BuildAdd(), TFlags());
  data->mTexture0.reset(
      NEW CMaterialTextureRawData(id, CGraphicsUtilCache::Get()->GetBlackTexture()));
  data->mTexture1.reset(
      NEW CMaterialTextureRawData(id, CGraphicsUtilCache::Get()->GetBlackTexture()));
  return data;
}

CLayeredTextureData* CLayeredTextureData::BuildGrey(EMaterialDataId id) {
  auto* data = NEW CLayeredTextureData(id, kBC_Embedded, SBlendRegs::BuildAdd(), TFlags());
  data->mTexture0.reset(
      NEW CMaterialTextureRawData(id, CGraphicsUtilCache::Get()->GetGreyTextureSrgb()));
  data->mTexture1.reset(
      NEW CMaterialTextureRawData(id, CGraphicsUtilCache::Get()->GetGreyTextureSrgb()));
  return data;
}

CLayeredTextureData* CLayeredTextureData::BuildWhite(EMaterialDataId id) {
  auto* data = NEW CLayeredTextureData(id, kBC_Embedded, SBlendRegs::BuildAdd(), TFlags());
  data->mTexture0.reset(
      NEW CMaterialTextureRawData(id, CGraphicsUtilCache::Get()->GetWhiteTexture()));
  data->mTexture1.reset(
      NEW CMaterialTextureRawData(id, CGraphicsUtilCache::Get()->GetWhiteTexture()));
  return data;
}

CLayeredTextureData* CLayeredTextureData::BuildNeutralNormal(EMaterialDataId id) {
  auto* data = NEW CLayeredTextureData(id, kBC_Embedded, SBlendRegs::BuildAdd(), TFlags());
  data->mTexture0.reset(
      NEW CMaterialTextureRawData(id, CGraphicsUtilCache::Get()->GetNeutralNormalMap()));
  data->mTexture1.reset(
      NEW CMaterialTextureRawData(id, CGraphicsUtilCache::Get()->GetNeutralNormalMap()));
  return data;
}

CLayeredTextureData* CLayeredTextureData::BuildPureDielectricMaxRough() {
  auto* data = NEW CLayeredTextureData(kMDI_MTLL, kBC_Embedded, SBlendRegs::BuildAdd(), TFlags());
  data->mTexture0.reset(NEW CMaterialTextureRawData(
      kMDI_MTLL, CGraphicsUtilCache::Get()->GetPureDielectricMaxRoughTexture()));
  data->mTexture1.reset(NEW CMaterialTextureRawData(
      kMDI_MTLL, CGraphicsUtilCache::Get()->GetPureDielectricMaxRoughTexture()));
  return data;
}

CLayeredTextureData* CLayeredTextureData::BuildPureMetalMidRough() {
  auto* data = NEW CLayeredTextureData(kMDI_MTLL, kBC_Embedded, SBlendRegs::BuildAdd(), TFlags());
  data->mTexture0.reset(NEW CMaterialTextureRawData(
      kMDI_MTLL, CGraphicsUtilCache::Get()->GetPureMetalMidRoughTexture()));
  data->mTexture1.reset(NEW CMaterialTextureRawData(
      kMDI_MTLL, CGraphicsUtilCache::Get()->GetPureMetalMidRoughTexture()));
  return data;
}

bool CLayeredTextureData::IsReady() const {
  if (!mTexture0->IsReady()) {
    return false;
  }
  if (GetBlendControl() != kBC_Disabled || mTexture1.get() != nullptr) {
    if (mTexture1.get() == nullptr || !mTexture1->IsReady()) {
      return false;
    }
  }
  return mBlendTexture.get() == nullptr || mBlendTexture->IsReady();
}

CLayeredTextureData::~CLayeredTextureData() {}
