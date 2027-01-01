#pragma once

#include "rstl/enum_bit_field.hpp"
#include "types.h"

// The names are the four letters the game writes for each value.
enum EMaterialFlag {
  kMF_MFTR, kMF_MFMT, kMF_MFSR, kMF_MFSK, kMF_MFVC, kMF_MF1B, kMF_MFAV, kMF_MFIN, kMF_MFCA,
  kMF_MFIM, kMF_MTSM, kMF_MFRL, kMF_MFOE, kMF_MFOT, kMF_MFCI, kMF_MFOI, kMF_MFVA, kMF_MFSU,
  kMF_MFBP, kMF_MFBL, kMF_MFLB, kMF_MF1E, kMF_MFC0, kMF_MFC1, kMF_MFC2, kMF_MFC3, kMF_MFC4,
  kMF_Count
};
typedef rstl::enum_bit_field< EMaterialFlag, uint, kMF_Count > TMaterialFlags;

enum EMaterialDataType {
  kMDT_None = -1,
  kMDT_Debug,
  kMDT_TXTR,
  kMDT_COLR,
  kMDT_SCLR,
  kMDT_INT1,
  kMDT_CPLX,
  kMDT_INT4,
  kMDT_MAT4
};

// The names are the four letters the game writes for each value.
enum EMaterialDataId {
  kMDI_Debug,
  // textures
  kMDI_CBUF, kMDI_ZBUF, kMDI_GBUF, kMDI_GFLG, kMDI_OPCT, kMDI_DIFT, kMDI_ICAN, kMDI_SINC,
  kMDI_NMAP, kMDI_MNMP, kMDI_REFL, kMDI_REFS, kMDI_REFV, kMDI_SPCT, kMDI_LIBD, kMDI_LIBS,
  kMDI_FOGR, kMDI_INDI, kMDI_OTMP, kMDI_CGMP, kMDI_OGMP, kMDI_VAND, kMDI_BLAT, kMDI_BCLR,
  kMDI_METL, kMDI_TCH0, kMDI_TCH1, kMDI_TCH2, kMDI_TCH3, kMDI_TCH4, kMDI_TCH5,
  // colors and vectors
  kMDI_DIFC, kMDI_SHRC, kMDI_SPCC, kMDI_ICNC, kMDI_ICMC, kMDI_ODAT, kMDI_MDCI, kMDI_MDOI,
  kMDI_LODC, kMDI_LODP, kMDI_VANP, kMDI_BLAL, kMDI_BLCM, kMDI_INDP, kMDI_PVLO, kMDI_PSXT,
  kMDI_PTAI, kMDI_PCMD, kMDI_BSAO, kMDI_CCH0, kMDI_CCH1, kMDI_CCH2, kMDI_CCH3, kMDI_CCH4,
  kMDI_CCH5, kMDI_CCH6, kMDI_BKLT, kMDI_BKLB, kMDI_BKLA, kMDI_BKGL, kMDI_DYIN, kMDI_CLP0,
  kMDI_HOTP,
  // whole numbers
  kMDI_SHID, kMDI_GBFF, kMDI_PMOD, kMDI_PFLG, kMDI_BLPI, kMDI_ICH0, kMDI_ICH1, kMDI_ICH2,
  // four of them
  kMDI_AUVI, kMDI_ECH0,
  // fractions
  kMDI_OPCS, kMDI_SPCP, kMDI_INDS, kMDI_BLSM, kMDI_LITS, kMDI_MDOE, kMDI_VANF, kMDI_OTHS,
  kMDI_PZSO, kMDI_RCH0, kMDI_RCH1, kMDI_RCH2,
  // matrices
  kMDI_PXFM, kMDI_MCH0,
  // everything else: layered textures come first
  kMDI_BCRL, kMDI_MTLL, kMDI_NRML, kMDI_SHDD, kMDI_SKIN, kMDI_DIMD, kMDI_LIT, kMDI_ALLD,
  kMDI_DLLD, kMDI_CLLD, kMDI_AUXF, kMDI_WIND, kMDI_WATR, kMDI_DFXS, kMDI_DFXN, kMDI_MCDD,
  kMDI_CAUS, kMDI_BLPD, kMDI_BLPT, kMDI_FOGS, kMDI_VOLF, kMDI_VFXB, kMDI_VFXD, kMDI_REFP,
  kMDI_RAIN, kMDI_XCH0, kMDI_XCH1,
  kMDI_Count
};
typedef rstl::enum_bit_field< EMaterialDataId, ulong[], kMDI_Count > TMaterialDataMask;
