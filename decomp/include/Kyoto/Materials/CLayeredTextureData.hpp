#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/single_ptr.hpp"

class CInputStream;
class CObjectId;
class COutputStream;
class IObjectStore;
struct STextureUsageInfo;

// How the two layers of a texture are put together.
class CLayeredTextureBaseData : public CMaterialData {
public:
  // Where the weight of the second layer comes from. The names follow the shader's options.
  enum EBlendControl { kBC_Embedded, kBC_Separate, kBC_External, kBC_Disabled };
  enum EFlag { kF_1TangentStream, kF_2TangentStreams, kF_Count };
  typedef rstl::enum_bit_field< EFlag, uchar, kF_Count > TFlags;

  // Factors of the first layer, the second and the blended one; the last name is a guess.
  struct SBlendRegs {
    SBlendRegs(const CColor4f& layer0, const CColor4f& layer1, const CColor4f& blend);
    SBlendRegs(CInputStream& in);

    void PutTo(COutputStream& out) const;

    static SBlendRegs BuildAdd();
    static SBlendRegs BuildSubtract();
    static SBlendRegs BuildMultiply();
    static SBlendRegs BuildOverlay();

    CColor4f mLayer0;
    CColor4f mLayer1;
    CColor4f mBlend;
  };

  CLayeredTextureBaseData(EMaterialDataId id, EBlendControl blendControl, const SBlendRegs& regs,
                          TFlags flags);
  CLayeredTextureBaseData(EMaterialDataId id, CInputStream& in);
  ~CLayeredTextureBaseData() override {}

  inline EBlendControl GetBlendControl() const { return mBlendControl; }
  inline const SBlendRegs& GetBlendRegs() const { return mBlendRegs; }
  inline TFlags GetFlags() const { return mFlags; }

  static void PutTo(COutputStream& out, EBlendControl blendControl, const SBlendRegs& regs,
                    TFlags flags);

private:
  EBlendControl mBlendControl;
  SBlendRegs mBlendRegs;
  TFlags mFlags;
};
CHECK_SIZEOF(CLayeredTextureBaseData, 0x48);

class CLayeredTextureData : public CLayeredTextureBaseData {
public:
  typedef rstl::single_ptr< CMaterialTextureData > TTexturePtr;

  CLayeredTextureData(EMaterialDataId id, const CObjectId& owner, IObjectStore& store,
                      CInputStream& in);
  CLayeredTextureData(EMaterialDataId id, EBlendControl blendControl, const SBlendRegs& regs,
                      TFlags flags);
  CLayeredTextureData(EMaterialDataId id, EBlendControl blendControl, const SBlendRegs& regs,
                      TFlags flags, TTexturePtr&& texture0, TTexturePtr&& texture1,
                      TTexturePtr&& blendTexture);
  ~CLayeredTextureData() override;
  bool IsReady() const override;

  inline const CMaterialTextureData* GetTexture0() const { return mTexture0.get(); }
  inline const CMaterialTextureData* GetTexture1() const { return mTexture1.get(); }
  inline const CMaterialTextureData* GetBlendTexture() const { return mBlendTexture.get(); }

  static void PutTo(COutputStream& out, EBlendControl blendControl, const SBlendRegs& regs,
                    TFlags flags, const CObjectId& texture0, const STextureUsageInfo& usage0,
                    const CObjectId& texture1, const STextureUsageInfo& usage1,
                    const CObjectId& blendTexture, const STextureUsageInfo& blendUsage);

  // Both layers with one of the plain textures.
  static CLayeredTextureData* BuildBlack(EMaterialDataId id);
  static CLayeredTextureData* BuildGrey(EMaterialDataId id);
  static CLayeredTextureData* BuildWhite(EMaterialDataId id);
  static CLayeredTextureData* BuildNeutralNormal(EMaterialDataId id);
  static CLayeredTextureData* BuildPureDielectricMaxRough();
  static CLayeredTextureData* BuildPureMetalMidRough();

private:
  TTexturePtr mTexture0;
  TTexturePtr mTexture1;
  TTexturePtr mBlendTexture;
};
CHECK_SIZEOF(CLayeredTextureData, 0x60);
