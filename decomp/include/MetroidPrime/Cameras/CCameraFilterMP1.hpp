#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGameRenderCommandState;
class CStateManager;
class CStreamedGeometrySceneNodeMPTProxy;
struct SBlendModeState;

// The GameCube game's screen filters.
namespace NCameraFilterMP1 {

extern const CColor4f& skIdentityColorMultiply;

// The names are guesses.
struct SRadialGradientColorData {
  CColor4f mInnerColor;
  CColor4f mOuterColor;
  CColor4f mTint;
};
CHECK_SIZEOF(SRadialGradientColorData, 0x30);

class CCameraFilterPass {
public:
  // The names are those that GetFilterTypeName gives.
  enum EFilterType {
    kFT_Passthru,
    kFT_Multiply,
    kFT_Invert,
    kFT_Add,
    kFT_Subtract,
    kFT_Blend,
    kFT_Widescreen,
    kFT_SceneAdd,
    kFT_NoColor
  };
  // Up to the credits' bars those that GetFilterShapeName gives, the others are guesses.
  enum EFilterShape {
    kFS_Fullscreen,
    kFS_FullscreenHalvesLeftRight,
    kFS_FullscreenHalvesTopBottom,
    kFS_FullscreenQuarters,
    kFS_CinemaBars,
    kFS_ScanLinesEven,
    kFS_ScanLinesOdd,
    kFS_RandomStatic,
    kFS_HUDOnlyStatic,
    kFS_CinemaBarsForCredits,
    kFS_ScaledQuarters,
    kFS_PlayerDeathEffect,
    kFS_ScaledFullscreen,
    kFS_TintedRadialGradient,
    kFS_Max
  };

  enum EStreamedGeoType { kSGT_World, kSGT_Gui }; // the names are guesses

  CCameraFilterPass(EStreamedGeoType geometry = kSGT_World);

  static const char* GetFilterTypeName(EFilterType type);
  static const char* GetFilterShapeName(EFilterShape shape);

  void SetFilter(EFilterType type, EFilterShape shape, float time, const CColor4f& color,
                 const rstl::optional_object< CToken >& texture,
                 const rstl::optional_object< SRadialGradientColorData >& gradient);
  void DisableFilter(float time);
  void Update(float dt);
  float GetT(bool invert) const;

  void Draw(const CStateManager& mgr, int stage) const;
  static void DrawFilter(const CStateManager& mgr, int stage,
                         CStreamedGeometrySceneNodeMPTProxy& geometry, EFilterType type,
                         EFilterShape shape, const CColor4f& color,
                         const rstl::optional_object< SRadialGradientColorData >& gradient,
                         const rstl::optional_object< CToken >& texture, float scale);
  static void DrawFilter(const CStateManager& mgr, int stage,
                         CStreamedGeometrySceneNodeMPTProxy& geometry, EFilterType type,
                         EFilterShape shape, const CColor4f& color,
                         const rstl::optional_object< CToken >& texture, float scale);

  static CObjectTag sBarTextureTag;
  static CObjectTag sCloudTextureTag;

private:
  static void DrawFilterShape(const CStateManager& mgr, int stage,
                              CStreamedGeometrySceneNodeMPTProxy& geometry, EFilterShape shape,
                              const SBlendModeState& blend, const CColor4f& color,
                              const rstl::optional_object< SRadialGradientColorData >& gradient,
                              const rstl::optional_object< CToken >& texture, float scale);
  static void DrawScanLines(CGameRenderCommandState& state, int stage,
                            CStreamedGeometrySceneNodeMPTProxy& geometry, const CColor4f& color,
                            const SBlendModeState& blend, bool even);
  static void DrawFullScreenTexturedQuad(CGameRenderCommandState& state, int stage,
                                         CStreamedGeometrySceneNodeMPTProxy& geometry,
                                         const CColor4f& color, const SBlendModeState& blend,
                                         const rstl::optional_object< CToken >& texture,
                                         float scale);
  static void DrawFullScreenColoredQuad(CGameRenderCommandState& state, int stage,
                                        CStreamedGeometrySceneNodeMPTProxy& geometry,
                                        const CColor4f& color, const SBlendModeState& blend);
  static void DrawFullScreenTexturedQuadQuarters(CGameRenderCommandState& state, int stage,
                                                 CStreamedGeometrySceneNodeMPTProxy& geometry,
                                                 const CColor4f& color,
                                                 const SBlendModeState& blend,
                                                 const rstl::optional_object< CToken >& texture,
                                                 float scale);
  static void DrawFullScreenStatic(const CStateManager& mgr, int stage,
                                   CStreamedGeometrySceneNodeMPTProxy& geometry,
                                   const CColor4f& color);
  static void DrawHUDOnlyStatic(const CStateManager& mgr, int stage,
                                CStreamedGeometrySceneNodeMPTProxy& geometry,
                                const CColor4f& color, float strength);
  static void DrawWideScreen(CGameRenderCommandState& state, int stage,
                             CStreamedGeometrySceneNodeMPTProxy& geometry, const CColor4f& color,
                             const SBlendModeState& blend,
                             const rstl::optional_object< CToken >& texture, float scale);
  static void DrawPlayerDeathEffect(const CStateManager& mgr, int stage,
                                    CStreamedGeometrySceneNodeMPTProxy& geometry,
                                    const CColor4f& color);
  static void DrawFullScreenTintedRadialGradient(
      CGameRenderCommandState& state, int stage, CStreamedGeometrySceneNodeMPTProxy& geometry,
      const rstl::optional_object< SRadialGradientColorData >& gradient);

  EStreamedGeoType mGeometry;
  EFilterType mCurType; // from here to the texture, the GameCube game's names
  EFilterType mNextType;
  EFilterShape mShape;
  float mDuration;
  float mRemainingTime;
  CColor4f mPrevColor;
  CColor4f mCurColor;
  CColor4f mNextColor;
  rstl::optional_object< SRadialGradientColorData > mGradient;
  rstl::optional_object< CToken > mTexture;
};
CHECK_SIZEOF(CCameraFilterPass, 0x90);

class CCameraBlurPass {
public:
  // The last one's name is a guess: only the background of the pause screens asks for it, for its last frames.
  enum EBlurType { kBT_NoBlur, kBT_LoBlur, kBT_HiBlur, kBT_XRay, kBT_Held };

  static const float skXRayViewportScaleX;
  static const float skXRayViewportScaleY;

  CCameraBlurPass();

  static const char* GetBlurTypeName(EBlurType type);

  void SetBlur(EBlurType type, float amount, float duration);
  void DisableBlur(float duration);
  void Update(float dt);
  void Draw(const CStateManager& mgr) const;
  inline EBlurType GetCurType() const { return mCurType; }
  inline float GetCurAmount() const { return mCurAmount; }

private:
  EBlurType mCurType; // the GameCube game's names
  EBlurType mEndType;
  float mPrevAmount;
  float mCurAmount;
  float mEndAmount;
  float mTotalTime;
  float mRemainingTime;
};
CHECK_SIZEOF(CCameraBlurPass, 0x1c);

} // namespace NCameraFilterMP1
