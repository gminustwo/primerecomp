#pragma once

#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/initializer_list.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// How things are drawn. The names of the values are guesses; only those that are used or whose
// numbers tell what they do.

enum EPrimitive : uchar {
  kPrim_Lines = 1, kPrim_LineStrip, kPrim_Triangles, kPrim_TriangleStrip, kPrim_Invalid = 0xff
};
enum ECullMode : uchar { kCM_None, kCM_Front, kCM_Back };
enum EFrontFace { kFF_Default };
enum EFillMode { kFM_Solid = 1 };
enum EBlendMode {
  kBM_Opaque,
  kBM_Add, // whatever the alpha is
  kBM_Alpha,
  kBM_Mode3,
  kBM_Mode4,
  kBM_PremultipliedAlpha,
  kBM_Additive,
  kBM_Mode7,
  kBM_Mode8,
  kBM_Multiply,
  kBM_Mode10,
  kBM_Mode11,
  kBM_Mode12,
  kBM_Mode13,
  kBM_Mode14
};
enum EBlendEquation { kBE_Add, kBE_Equation1, kBE_Equation2, kBE_Equation3, kBE_Equation4 };
enum EBlendFactor {
  kBF_Zero,
  kBF_One,
  kBF_SourceColor,
  kBF_DestinationColor = 4,
  kBF_OneMinusDestinationColor,
  kBF_SourceAlpha = 6,
  kBF_OneMinusSourceAlpha,
  kBF_OneMinusDestinationAlpha = 9,
  kBF_Factor15 = 15,
  kBF_Factor16 = 16
};
enum ELogicOp { kLO_None = -1 };
enum EBlendModeTarget { kBMT_Target0 };
enum EDepthMode { kDM_TestAndWrite, kDM_Always, kDM_Test, kDM_Write, kDM_Mode4, kDM_Mode5 };
enum EDepthTestEnabled { kDTE_Disabled, kDTE_Enabled };
enum EDepthWriteEnabled { kDWE_Disabled, kDWE_Enabled };
enum EDepthClipEnabled { kDCE_Disabled, kDCE_Enabled };
enum EConservativeRasterEnabled { kCRE_Disabled, kCRE_Enabled };
enum EMultiSamplePattern { kMSP_Default };
enum EStencilMode { kStM_Off, kStM_Mode1, kStM_Mode2 };
enum EStencilTestEnabled { kSTE_Disabled, kSTE_Enabled };
enum EStencilFunction { kStF_Function0, kStF_Function2 = 2 };
enum EColorChannel : int { kCC_Red, kCC_Green, kCC_Blue, kCC_Alpha, kCC_Max };

struct STargetBlendMode {
  STargetBlendMode();
  STargetBlendMode(EBlendMode mode);
  STargetBlendMode(EBlendEquation colorEquation, EBlendFactor colorSource,
                   EBlendFactor colorDestination, EBlendEquation alphaEquation,
                   EBlendFactor alphaSource, EBlendFactor alphaDestination,
                   const CColor4f& constant);
  STargetBlendMode(ELogicOp op);
  STargetBlendMode(CInputStream& in);

  void PutTo(COutputStream& out) const;

  bool IsBlendOff() const;
  bool IsLogicOpOff() const;
  bool operator==(const STargetBlendMode& other) const;
  bool operator!=(const STargetBlendMode& other) const;

  static const CColor4f skDefaultConstantColor;

  EBlendMode mMode; // -1 when it isn't one of them
  EBlendEquation mColorEquation;
  EBlendFactor mColorSource;
  EBlendFactor mColorDestination;
  EBlendEquation mAlphaEquation;
  EBlendFactor mAlphaSource;
  EBlendFactor mAlphaDestination;
  CColor4f mConstant;
  ELogicOp mLogicOp;
};
CHECK_SIZEOF(STargetBlendMode, 0x30);

struct SBlendModeState {
  SBlendModeState(EBlendMode mode);
  SBlendModeState(EBlendEquation colorEquation, EBlendFactor colorSource,
                  EBlendFactor colorDestination, EBlendEquation alphaEquation,
                  EBlendFactor alphaSource, EBlendFactor alphaDestination,
                  const CColor4f& constant);
  SBlendModeState(ELogicOp op);
  SBlendModeState(std::initializer_list< STargetBlendMode > targets);
  SBlendModeState(CInputStream& in);

  void PutTo(COutputStream& out) const;

  const STargetBlendMode& GetTargetBlendMode(EBlendModeTarget target) const;

  uint mTargetMask; // the targets it is for, one bit each
  rstl::reserved_vector< STargetBlendMode, 2 > mTargets;
};
CHECK_SIZEOF(SBlendModeState, 0x68);

struct SDepthModeState {
  SDepthModeState(EDepthMode mode);
  SDepthModeState(EDepthTestEnabled test, ECompareFunction function, EDepthWriteEnabled write);
  SDepthModeState(CInputStream& in);

  void PutTo(COutputStream& out) const;

  bool operator==(const SDepthModeState& other) const;
  bool operator!=(const SDepthModeState& other) const;

  EDepthTestEnabled mTest;
  ECompareFunction mFunction;
  EDepthWriteEnabled mWrite;
};
CHECK_SIZEOF(SDepthModeState, 0xc);

// The fields' names are guesses.
struct SDepthBiasState {
  SDepthBiasState();
  SDepthBiasState(float constant, float slope, float clamp);
  SDepthBiasState(CInputStream& in);

  void PutTo(COutputStream& out) const;

  float mConstant;
  float mSlope;
  float mClamp;
};
CHECK_SIZEOF(SDepthBiasState, 0xc);

struct SStencilModeState {
  SStencilModeState(EStencilMode mode);
  SStencilModeState(EStencilTestEnabled test, ECompareFunction function, EStencilFunction x8,
                    EStencilFunction xc, EStencilFunction x10);
  SStencilModeState(CInputStream& in);

  void PutTo(COutputStream& out) const;

  bool operator==(const SStencilModeState& other) const;
  bool operator!=(const SStencilModeState& other) const;

  EStencilTestEnabled mTest;
  ECompareFunction mFunction;
  // What happens to the stencil when a test fails or both pass.
  EStencilFunction x8_;
  EStencilFunction xc_;
  EStencilFunction x10_;
};
CHECK_SIZEOF(SStencilModeState, 0x14);

struct SStencilReadWriteMask {
  SStencilReadWriteMask();
  SStencilReadWriteMask(uchar reference, uchar readMask, uchar writeMask);
  SStencilReadWriteMask(CInputStream& in);

  void PutTo(COutputStream& out) const;

  uchar mReference;
  uchar mReadMask;
  uchar mWriteMask;
};
CHECK_SIZEOF(SStencilReadWriteMask, 3);

struct SAlphaToCoverageState {
  SAlphaToCoverageState(bool enabled);
  SAlphaToCoverageState(CInputStream& in);

  static SAlphaToCoverageState Enabled();
  static SAlphaToCoverageState Disabled();

  void PutTo(COutputStream& out) const;

  bool mEnabled;
};
CHECK_SIZEOF(SAlphaToCoverageState, 1);

struct SColorMaskState {
  typedef rstl::enum_bit_field< EColorChannel, uchar, kCC_Max > TChannels;

  SColorMaskState(TChannels channels, uchar targets);
  SColorMaskState(CInputStream& in);

  static SColorMaskState FullColorWrite(uchar targets);
  static SColorMaskState NoColorWrite(uchar targets);

  void PutTo(COutputStream& out) const;

  TChannels mChannels;
  uchar mTargets; // one bit each
};
CHECK_SIZEOF(SColorMaskState, 2);

struct SRasterControlState {
  SRasterControlState();
  SRasterControlState(EDepthClipEnabled depthClip);
  SRasterControlState(EDepthClipEnabled depthClip, EMultiSamplePattern pattern);
  SRasterControlState(EDepthClipEnabled depthClip, EConservativeRasterEnabled conservative);
  SRasterControlState(EDepthClipEnabled depthClip, EMultiSamplePattern pattern,
                      EConservativeRasterEnabled conservative);
  // Leaves mConservative as it is: the stream has no value for it.
  SRasterControlState(CInputStream& in);

  static EMultiSamplePattern GetDefaultSamplePattern();
  static void SetDefaultSamplePattern(EMultiSamplePattern pattern);
  static void SetDefaultDepthClip(EDepthClipEnabled depthClip);

  void PutTo(COutputStream& out) const;

  EDepthClipEnabled mDepthClip;
  EMultiSamplePattern mSamplePattern;
  EConservativeRasterEnabled mConservative;
};
CHECK_SIZEOF(SRasterControlState, 0xc);
