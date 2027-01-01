#include "Kyoto/Materials/NGraphicsMaterial.hpp"

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/SMaterialFunctionDesc.hpp"
#include "rstl/algorithm.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"

const CGuid skInvalidMaterialId(CGuid::skInvalidGuidBase);
const CGuid skUnknownMaterialId("a3aeaff5-d312-4a49-a485-feb236d7eabc");

extern const CGuid skInvalidMaterialId;
extern const CGuid skUnknownMaterialId;

// A value and the four letters it has in files.
template < typename E >
struct SCode {
  E mValue;
  CFourCC mCode;
};

template < typename E >
struct SCodeLess {
  inline bool operator()(const SCode< E >& a, const SCode< E >& b) const {
    return a.mCode.GetValue() < b.mCode.GetValue();
  }
  inline bool operator()(const SCode< E >& a, const CFourCC& b) const { return a.mCode.GetValue() < b.GetValue(); }
  inline bool operator()(const CFourCC& a, const SCode< E >& b) const { return a.GetValue() < b.mCode.GetValue(); }
};

// The game fills all three at the start, so the compiler must not take this one for a constant.
[[gnu::used]] static SCode< EMaterialDataType > sTypeCodes[] = {
    {kMDT_Debug, CFourCC(0u)},
    {kMDT_TXTR, CFourCC('T', 'X', 'T', 'R')},
    {kMDT_COLR, CFourCC('C', 'O', 'L', 'R')},
    {kMDT_SCLR, CFourCC('S', 'C', 'L', 'R')},
    {kMDT_INT1, CFourCC('I', 'N', 'T', '1')},
    {kMDT_CPLX, CFourCC('C', 'P', 'L', 'X')},
    {kMDT_INT4, CFourCC('I', 'N', 'T', '4')},
    {kMDT_MAT4, CFourCC('M', 'A', 'T', '4')},
};

// These two are sorted by the letters when they are first used.
static SCode< EMaterialFlag > sFlagCodes[] = {
    {kMF_MFTR, CFourCC('M', 'F', 'T', 'R')},
    {kMF_MFMT, CFourCC('M', 'F', 'M', 'T')},
    {kMF_MFSR, CFourCC('M', 'F', 'S', 'R')},
    {kMF_MFSK, CFourCC('M', 'F', 'S', 'K')},
    {kMF_MFVC, CFourCC('M', 'F', 'V', 'C')},
    {kMF_MF1B, CFourCC('M', 'F', '1', 'B')},
    {kMF_MFAV, CFourCC('M', 'F', 'A', 'V')},
    {kMF_MFIN, CFourCC('M', 'F', 'I', 'N')},
    {kMF_MFCA, CFourCC('M', 'F', 'C', 'A')},
    {kMF_MFIM, CFourCC('M', 'F', 'I', 'M')},
    {kMF_MTSM, CFourCC('M', 'T', 'S', 'M')},
    {kMF_MFRL, CFourCC('M', 'F', 'R', 'L')},
    {kMF_MFOE, CFourCC('M', 'F', 'O', 'E')},
    {kMF_MFOT, CFourCC('M', 'F', 'O', 'T')},
    {kMF_MFCI, CFourCC('M', 'F', 'C', 'I')},
    {kMF_MFOI, CFourCC('M', 'F', 'O', 'I')},
    {kMF_MFVA, CFourCC('M', 'F', 'V', 'A')},
    {kMF_MFSU, CFourCC('M', 'F', 'S', 'U')},
    {kMF_MFBP, CFourCC('M', 'F', 'B', 'P')},
    {kMF_MFBL, CFourCC('M', 'F', 'B', 'L')},
    {kMF_MFLB, CFourCC('M', 'F', 'L', 'B')},
    {kMF_MF1E, CFourCC('M', 'F', '1', 'E')},
    {kMF_MFC0, CFourCC('M', 'F', 'C', '0')},
    {kMF_MFC1, CFourCC('M', 'F', 'C', '1')},
    {kMF_MFC2, CFourCC('M', 'F', 'C', '2')},
    {kMF_MFC3, CFourCC('M', 'F', 'C', '3')},
    {kMF_MFC4, CFourCC('M', 'F', 'C', '4')},
};

static SCode< EMaterialDataId > sIdCodes[] = {
    {kMDI_Debug, CFourCC(0u)},
    {kMDI_CBUF, CFourCC('C', 'B', 'U', 'F')},
    {kMDI_ZBUF, CFourCC('Z', 'B', 'U', 'F')},
    {kMDI_GBUF, CFourCC('G', 'B', 'U', 'F')},
    {kMDI_GFLG, CFourCC('G', 'F', 'L', 'G')},
    {kMDI_OPCT, CFourCC('O', 'P', 'C', 'T')},
    {kMDI_DIFT, CFourCC('D', 'I', 'F', 'T')},
    {kMDI_ICAN, CFourCC('I', 'C', 'A', 'N')},
    {kMDI_SINC, CFourCC('S', 'I', 'N', 'C')},
    {kMDI_NMAP, CFourCC('N', 'M', 'A', 'P')},
    {kMDI_MNMP, CFourCC('M', 'N', 'M', 'P')},
    {kMDI_REFL, CFourCC('R', 'E', 'F', 'L')},
    {kMDI_REFS, CFourCC('R', 'E', 'F', 'S')},
    {kMDI_REFV, CFourCC('R', 'E', 'F', 'V')},
    {kMDI_SPCT, CFourCC('S', 'P', 'C', 'T')},
    {kMDI_LIBD, CFourCC('L', 'I', 'B', 'D')},
    {kMDI_LIBS, CFourCC('L', 'I', 'B', 'S')},
    {kMDI_FOGR, CFourCC('F', 'O', 'G', 'R')},
    {kMDI_INDI, CFourCC('I', 'N', 'D', 'I')},
    {kMDI_OTMP, CFourCC('O', 'T', 'M', 'P')},
    {kMDI_CGMP, CFourCC('C', 'G', 'M', 'P')},
    {kMDI_OGMP, CFourCC('O', 'G', 'M', 'P')},
    {kMDI_VAND, CFourCC('V', 'A', 'N', 'D')},
    {kMDI_BLAT, CFourCC('B', 'L', 'A', 'T')},
    {kMDI_BCLR, CFourCC('B', 'C', 'L', 'R')},
    {kMDI_METL, CFourCC('M', 'E', 'T', 'L')},
    {kMDI_TCH0, CFourCC('T', 'C', 'H', '0')},
    {kMDI_TCH1, CFourCC('T', 'C', 'H', '1')},
    {kMDI_TCH2, CFourCC('T', 'C', 'H', '2')},
    {kMDI_TCH3, CFourCC('T', 'C', 'H', '3')},
    {kMDI_TCH4, CFourCC('T', 'C', 'H', '4')},
    {kMDI_TCH5, CFourCC('T', 'C', 'H', '5')},
    {kMDI_DIFC, CFourCC('D', 'I', 'F', 'C')},
    {kMDI_SHRC, CFourCC('S', 'H', 'R', 'C')},
    {kMDI_SPCC, CFourCC('S', 'P', 'C', 'C')},
    {kMDI_ICNC, CFourCC('I', 'C', 'N', 'C')},
    {kMDI_ICMC, CFourCC('I', 'C', 'M', 'C')},
    {kMDI_ODAT, CFourCC('O', 'D', 'A', 'T')},
    {kMDI_MDCI, CFourCC('M', 'D', 'C', 'I')},
    {kMDI_MDOI, CFourCC('M', 'D', 'O', 'I')},
    {kMDI_LODC, CFourCC('L', 'O', 'D', 'C')},
    {kMDI_LODP, CFourCC('L', 'O', 'D', 'P')},
    {kMDI_VANP, CFourCC('V', 'A', 'N', 'P')},
    {kMDI_BLAL, CFourCC('B', 'L', 'A', 'L')},
    {kMDI_BLCM, CFourCC('B', 'L', 'C', 'M')},
    {kMDI_INDP, CFourCC('I', 'N', 'D', 'P')},
    {kMDI_PVLO, CFourCC('P', 'V', 'L', 'O')},
    {kMDI_PSXT, CFourCC('P', 'S', 'X', 'T')},
    {kMDI_PTAI, CFourCC('P', 'T', 'A', 'I')},
    {kMDI_PCMD, CFourCC('P', 'C', 'M', 'D')},
    {kMDI_BSAO, CFourCC('B', 'S', 'A', 'O')},
    {kMDI_CCH0, CFourCC('C', 'C', 'H', '0')},
    {kMDI_CCH1, CFourCC('C', 'C', 'H', '1')},
    {kMDI_CCH2, CFourCC('C', 'C', 'H', '2')},
    {kMDI_CCH3, CFourCC('C', 'C', 'H', '3')},
    {kMDI_CCH4, CFourCC('C', 'C', 'H', '4')},
    {kMDI_CCH5, CFourCC('C', 'C', 'H', '5')},
    {kMDI_CCH6, CFourCC('C', 'C', 'H', '6')},
    {kMDI_BKLT, CFourCC('B', 'K', 'L', 'T')},
    {kMDI_BKLB, CFourCC('B', 'K', 'L', 'B')},
    {kMDI_BKLA, CFourCC('B', 'K', 'L', 'A')},
    {kMDI_BKGL, CFourCC('B', 'K', 'G', 'L')},
    {kMDI_DYIN, CFourCC('D', 'Y', 'I', 'N')},
    {kMDI_CLP0, CFourCC('C', 'L', 'P', '0')},
    {kMDI_HOTP, CFourCC('H', 'O', 'T', 'P')},
    {kMDI_SHID, CFourCC('S', 'H', 'I', 'D')},
    {kMDI_GBFF, CFourCC('G', 'B', 'F', 'F')},
    {kMDI_PMOD, CFourCC('P', 'M', 'O', 'D')},
    {kMDI_PFLG, CFourCC('P', 'F', 'L', 'G')},
    {kMDI_BLPI, CFourCC('B', 'L', 'P', 'I')},
    {kMDI_ICH0, CFourCC('I', 'C', 'H', '0')},
    {kMDI_ICH1, CFourCC('I', 'C', 'H', '1')},
    {kMDI_ICH2, CFourCC('I', 'C', 'H', '2')},
    {kMDI_AUVI, CFourCC('A', 'U', 'V', 'I')},
    {kMDI_ECH0, CFourCC('E', 'C', 'H', '0')},
    {kMDI_OPCS, CFourCC('O', 'P', 'C', 'S')},
    {kMDI_SPCP, CFourCC('S', 'P', 'C', 'P')},
    {kMDI_INDS, CFourCC('I', 'N', 'D', 'S')},
    {kMDI_BLSM, CFourCC('B', 'L', 'S', 'M')},
    {kMDI_LITS, CFourCC('L', 'I', 'T', 'S')},
    {kMDI_MDOE, CFourCC('M', 'D', 'O', 'E')},
    {kMDI_VANF, CFourCC('V', 'A', 'N', 'F')},
    {kMDI_OTHS, CFourCC('O', 'T', 'H', 'S')},
    {kMDI_PZSO, CFourCC('P', 'Z', 'S', 'O')},
    {kMDI_RCH0, CFourCC('R', 'C', 'H', '0')},
    {kMDI_RCH1, CFourCC('R', 'C', 'H', '1')},
    {kMDI_RCH2, CFourCC('R', 'C', 'H', '2')},
    {kMDI_PXFM, CFourCC('P', 'X', 'F', 'M')},
    {kMDI_MCH0, CFourCC('M', 'C', 'H', '0')},
    {kMDI_SHDD, CFourCC('S', 'H', 'D', 'D')},
    {kMDI_SKIN, CFourCC('S', 'K', 'I', 'N')},
    {kMDI_DIMD, CFourCC('D', 'I', 'M', 'D')},
    {kMDI_LIT, CFourCC('L', 'I', 'T', ' ')},
    {kMDI_ALLD, CFourCC('A', 'L', 'L', 'D')},
    {kMDI_DLLD, CFourCC('D', 'L', 'L', 'D')},
    {kMDI_CLLD, CFourCC('C', 'L', 'L', 'D')},
    {kMDI_AUXF, CFourCC('A', 'U', 'X', 'F')},
    {kMDI_WIND, CFourCC('W', 'I', 'N', 'D')},
    {kMDI_WATR, CFourCC('W', 'A', 'T', 'R')},
    {kMDI_DFXS, CFourCC('D', 'F', 'X', 'S')},
    {kMDI_DFXN, CFourCC('D', 'F', 'X', 'N')},
    {kMDI_MCDD, CFourCC('M', 'C', 'D', 'D')},
    {kMDI_CAUS, CFourCC('C', 'A', 'U', 'S')},
    {kMDI_BLPD, CFourCC('B', 'L', 'P', 'D')},
    {kMDI_BLPT, CFourCC('B', 'L', 'P', 'T')},
    {kMDI_FOGS, CFourCC('F', 'O', 'G', 'S')},
    {kMDI_VOLF, CFourCC('V', 'O', 'L', 'F')},
    {kMDI_VFXB, CFourCC('V', 'F', 'X', 'B')},
    {kMDI_VFXD, CFourCC('V', 'F', 'X', 'D')},
    {kMDI_REFP, CFourCC('R', 'E', 'F', 'P')},
    {kMDI_RAIN, CFourCC('R', 'A', 'I', 'N')},
    {kMDI_XCH0, CFourCC('X', 'C', 'H', '0')},
    {kMDI_XCH1, CFourCC('X', 'C', 'H', '1')},
    {kMDI_BCRL, CFourCC('B', 'C', 'R', 'L')},
    {kMDI_MTLL, CFourCC('M', 'T', 'L', 'L')},
    {kMDI_NRML, CFourCC('N', 'R', 'M', 'L')},
};

template < typename E >
struct SSortedCodes : public rstl::memory_array< const SCode< E > > {
  typedef rstl::memory_array< const SCode< E > > base;
  template < int N >
  inline SSortedCodes(SCode< E > (&codes)[N]) {
    rstl::sort(codes, codes + N, SCodeLess< E >());
    base::operator=(base(codes, N));
  }
};

static inline const SSortedCodes< EMaterialDataId >& GetIdCodes() {
  static const SSortedCodes< EMaterialDataId > skCodes(sIdCodes);
  return skCodes;
}

static inline const SSortedCodes< EMaterialFlag >& GetFlagCodes() {
  static const SSortedCodes< EMaterialFlag > skCodes(sFlagCodes);
  return skCodes;
}

static inline EMaterialDataType find_type(const CFourCC& code) {
  for (const SCode< EMaterialDataType >& item : sTypeCodes) {
    if (item.mCode == code) {
      return item.mValue;
    }
  }
  return kMDT_None;
}

static inline rstl::optional_object< CFourCC > find_type_code(EMaterialDataType type) {
  for (const SCode< EMaterialDataType >& item : sTypeCodes) {
    if (item.mValue == type) {
      return item.mCode;
    }
  }
  return rstl::optional_object< CFourCC >();
}

// -1 when there is none.
template < typename E >
static inline E find_value(const SSortedCodes< E >& codes, const CFourCC& code) {
  const SCode< E >* const found = rstl::binary_find(codes.begin(), codes.end(), code, SCodeLess< E >());
  return found == codes.end() ? E(-1) : found->mValue;
}

template < typename E >
static inline rstl::optional_object< CFourCC > find_code(const SSortedCodes< E >& codes, E value) {
  for (const SCode< E >& item : codes) {
    if (item.mValue == value) {
      return item.mCode;
    }
  }
  return rstl::optional_object< CFourCC >();
}

EMaterialDataType cinput_stream_helper(const TType< EMaterialDataType >&, CInputStream& in) {
  return find_type(CFourCC(in));
}

EMaterialDataType NGraphicsMaterial::MaterialDataTypeFromFourCC(const CFourCC& code) { return find_type(code); }

void coutput_stream_helper(const EMaterialDataType& value, COutputStream& out) { find_type_code(value)->PutTo(out); }

rstl::optional_object< CFourCC > NGraphicsMaterial::FourCCFromMaterialDataType(EMaterialDataType type) {
  return find_type_code(type);
}

EMaterialDataId cinput_stream_helper(const TType< EMaterialDataId >&, CInputStream& in) {
  const CFourCC code(in);
  return find_value(GetIdCodes(), code);
}

EMaterialDataId NGraphicsMaterial::MaterialDataIdFromFourCC(const CFourCC& code) {
  return find_value(GetIdCodes(), code);
}

void coutput_stream_helper(const EMaterialDataId& value, COutputStream& out) {
  find_code(GetIdCodes(), value)->PutTo(out);
}

rstl::optional_object< CFourCC > NGraphicsMaterial::FourCCFromMaterialDataId(EMaterialDataId id) {
  return find_code(GetIdCodes(), id);
}

EMaterialFlag cinput_stream_helper(const TType< EMaterialFlag >&, CInputStream& in) {
  const CFourCC code(in);
  return find_value(GetFlagCodes(), code);
}

EMaterialFlag NGraphicsMaterial::MaterialFlagFromFourCC(const CFourCC& code) {
  return find_value(GetFlagCodes(), code);
}

void coutput_stream_helper(const EMaterialFlag& value, COutputStream& out) {
  find_code(GetFlagCodes(), value)->PutTo(out);
}

rstl::optional_object< CFourCC > NGraphicsMaterial::FourCCFromMaterialFlag(EMaterialFlag flag) {
  return find_code(GetFlagCodes(), flag);
}

static NGraphicsMaterial::TDescriptions sDescriptions;

bool NMaterialTypeId::is_invalid_or_unknown(const CGuid& type) {
  return type == skInvalidMaterialId || type == skUnknownMaterialId;
}

void NGraphicsMaterial::SetMaterialDescriptions(const TDescriptions& descriptions) { sDescriptions = descriptions; }

static inline const SMaterialFunctionDesc* find_desc(const CGuid& type) {
  for (const rstl::memory_array< const SMaterialFunctionDesc >& list : sDescriptions) {
    const SMaterialFunctionDesc* const found =
        rstl::binary_find(list.begin(), list.end(), type, SMaterialFunctionDescCompareTypeId());
    if (found != list.end()) {
      return found;
    }
  }
  return nullptr;
}

const SMaterialFunctionDesc* NGraphicsMaterial::FindMaterialFunctionDesc(const CGuid& type) { return find_desc(type); }

void NGraphicsMaterial::VisitMaterialFunctionDescs(void (*visit)(const SMaterialFunctionDesc& desc, void* context),
                                                   void* context) {
  if (visit == nullptr) {
    return;
  }
  for (const rstl::memory_array< const SMaterialFunctionDesc >& list : sDescriptions) {
    for (const SMaterialFunctionDesc& desc : list) {
      visit(desc, context);
    }
  }
}

bool NGraphicsMaterial::IsCoreMaterialType(const CGuid& type) { return find_desc(type) != nullptr; }

EMaterialDataType NGraphicsMaterial::MaterialDataTypeFromMaterialDataId(EMaterialDataId id) {
  if (id == kMDI_Debug) {
    return kMDT_Debug;
  }
  if (id >= kMDI_CBUF && id <= kMDI_TCH5) {
    return kMDT_TXTR;
  }
  if (id >= kMDI_DIFC && id <= kMDI_HOTP) {
    return kMDT_COLR;
  }
  if (id >= kMDI_OPCS && id <= kMDI_RCH2) {
    return kMDT_SCLR;
  }
  if (id >= kMDI_SHID && id <= kMDI_ICH2) {
    return kMDT_INT1;
  }
  if (id >= kMDI_BCRL && id <= kMDI_XCH1) {
    return kMDT_CPLX;
  }
  if (id >= kMDI_AUVI && id <= kMDI_ECH0) {
    return kMDT_INT4;
  }
  if (id >= kMDI_PXFM && id <= kMDI_MCH0) {
    return kMDT_MAT4;
  }
  return kMDT_None;
}

bool NGraphicsMaterial::IsColorPass(EMaterialPass pass) { return (pass >= 1 && pass <= 3) || pass == 5; }

bool NGraphicsMaterial::IsSortedGeometryPass(EMaterialPass pass) { return pass == 2 || pass == 3; }

rstl::vector< CGuid > NGraphicsMaterial::EnumerateCoreExportableMaterials() {
  rstl::vector< CGuid > types;
  for (const rstl::memory_array< const SMaterialFunctionDesc >& list : sDescriptions) {
    for (const SMaterialFunctionDesc& desc : list) {
      if (!desc.mPermutationsMayGo) {
        continue;
      }
      const ulong count = types.size() + 1;
      if (count > ulong(types.capacity())) {
        ulong room = types.capacity() != 0 ? types.capacity() * 2 : 1;
        while (room < count) {
          room *= 2;
        }
        types.reserve(room);
      }
      types.push_back(desc.mTypeId);
    }
  }
  return types;
}
