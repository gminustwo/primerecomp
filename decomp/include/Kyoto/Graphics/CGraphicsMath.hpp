#pragma once

#include "Kyoto/Graphics/NTextureSelection.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "types.h"

class CAABox;
class CAABox2f;
class CAABox2i;
class CColor4f;
class CAbsAngle;
class CFrustumPlanes;
class CGraphicsTransformCache;
class CMatrix4f;
class CRelAngle;
class CSphere;
class CTransform4f;
class CVector2d;
class CVector2f;
class CVector2i;
class CVector3f;
class CVector4f;
class CVector4i;
struct SProjectionState;

class CGraphicsMath {
public:
  static float SRGB_To_Linear(float value);
  static float SRGB_To_Linear(uchar value);
  static CColor4f SRGB_To_Linear(const CColor4f& color);
  static CColor4f Linear_To_SRGB(const CColor4f& color);
  static float SRGB_MidValue();
  // The three are in the blue, green and red of the texture.
  static CColor4f BuildPackedMetalValue(float metalness, float roughness, float occlusion);

  static float GetMetallicFromMetalValue(const CColor4f& value);
  static float GetRoughnessFromMetalValue(const CColor4f& value);
  static float GetDetailAOFromMetalValue(const CColor4f& value);
  static float CalculateGlossFromRoughness(float roughness);
  static CColor4f CalculateDiffuseFromBaseColorMetal(const CColor4f& baseColor, const CColor4f& metal);
  // With how smooth it is in the alpha.
  static CColor4f CalculateSpecularFromBaseColorMetal(const CColor4f& baseColor, const CColor4f& metal);

  static CVector2f GetViewFrustumNearPlaneDimensions(const SProjectionState& state);
  static CVector2d GetViewFrustumNearPlaneDimensionsD(const SProjectionState& state);
  static CAABox2f GetNearPlaneFromProj(const SProjectionState& state);
  // The type it returns is a guess.
  static CRelAngle GetHorizontalFovFromVerticalFov(const CAbsAngle& fov, float aspect);
  static SProjectionState BuildProjectionStateForCube(float near, float far);
  // For drawing in a rectangle's own units.
  static void SetupOrthoScreenSpaceDraw(CGraphicsTransformCache& transforms, const CAABox2f& box);
  static void SetupOrthoScreenSpaceDraw(CGraphicsTransformCache& transforms, float left, float bottom, float right,
                                        float top);
  // From a point between the two corners of a screen to the near plane, whose size is the last one.
  static CVector2f ConvertScreenToViewSpace(const CVector2f& point, const CVector2f& min, const CVector2f& max,
                                            const CVector2f& planeSize);
  static CVector2d ConvertScreenToViewSpace(const CVector2d& point, const CVector2d& min, const CVector2d& max,
                                            const CVector2d& planeSize);
  static CAABox2f ConvertScreenToViewSpace(const CAABox2f& box, const CVector2f& min, const CVector2f& max,
                                           const CVector2f& planeSize);
  static CVector3f ProjectToNormalizedSpace(const CTransform4f& xf, const SProjectionState& state,
                                            const CVector3f& point);
  static CVector3f ProjectToNormalizedSpace(const CTransform4f& xf, const CMatrix4f& projection,
                                            const CVector3f& point);
  // The space around something, seen from a camera.
  static CAABox ProjectToNormalizedSpace(const CTransform4f& xf, const SProjectionState& state, const CAABox& box);
  static CMatrix4f BuildProjectionMatrix(const SProjectionState& state);
  static CMatrix4f BuildProjectionMatrixInverse(const SProjectionState& state);
  // X and Z point the other way in one of the two. It is the same transform both ways.
  static const CTransform4f& GetRetroToGfxSpaceTransform();
  static const CTransform4f& GetGfxToRetroSpaceTransform();
  static CFrustumPlanes RebuildFrustumFromState(const CTransform4f& xf,
                                                const SProjectionState& state);
  static CFrustumPlanes RebuildFrustumWithClipPlanes(const CTransform4f& xf, const SProjectionState& state, float near,
                                                     float far);
  static CAABox BuildBoundsFromFrustum(const CFrustumPlanes& frustum);
  static CAABox BuildBoundsFromFrustum(const CFrustumPlanes& frustum, const CMatrix4f& projection);
  static CAABox BuildBoundsFromFrustum(const CFrustumPlanes& frustum, const CTransform4f& xf);
  static void CreateNativeWorldToViewRotation(const CTransform4f& viewToWorld, CTransform4f& worldToView);
  static void CreateNativeWorldToView(const CTransform4f& viewToWorld, CTransform4f& worldToView);
  static CVector2i ProjectToViewportSpace(const CAABox2i& viewport, const CMatrix4f& projection,
                                          const CTransform4f& view, const CVector3f& point);
  // The pixels something covers.
  static CAABox2i ProjectToViewportSpace(const CAABox2i& viewport, const CMatrix4f& projection,
                                         const CTransform4f& view, const CAABox& box);
  static CAABox2i ProjectToViewportSpace(const CAABox2i& viewport, const CMatrix4f& projection,
                                         const CTransform4f& view, const CSphere& sphere);
  static CAABox2i ProjectToViewportSpace(const CAABox2i& viewport, const CMatrix4f& projection,
                                         const CTransform4f& view, const CFrustumPlanes& frustum);
  static CAABox2i ConvertBox2fTo2i(const CAABox2f& box);
  static CAABox2f ConvertBox2iTo2f(const CAABox2i& box);
  static CAABox2i ConvertViewportBoxToNativeI(const CAABox2i& box, uint targetHeight);
  static CAABox2f ConvertViewportBoxToNativeF(const CAABox2f& box, float targetHeight);
  static CVector4i ConvertVec4fTo4i(const CVector4f& v);
  static CAABox2i ConvertTopLeftViewportBoxToRetroI(const CAABox2i& box, uint targetHeight);
  static CAABox2i ConvertBottomLeftViewportBoxToRetroI(const CAABox2i& box, uint targetHeight);
  static CAABox2i ConvertBottomLeftOriginBoxToNativeI(const CAABox2i& box, uint targetHeight);
  static CAABox2i ConvertTopLeftOriginBoxToNativeI(const CAABox2i& box, uint targetHeight);

  static uint GetPrimitiveCountFromIndexCount(EPrimitive primitive, uint indexCount);
  // Something that keeps its place and size but turns with the camera.
  static CTransform4f BuildCameraOrientedTransform(const CTransform4f& camera, const CTransform4f& object);
  // As far away as it takes to have all of it in the picture.
  static CTransform4f BuildCameraTransformToFocusOnObject(const CTransform4f& camera, const SProjectionState& state,
                                                          const CAABox& box);
  static CTransform4f BuildCameraTransformForCubeFace(const CVector3f& position, ETextureSelection face);
  static ECullMode PickOppositeCullMode(ECullMode mode);
  // 1 or -1: which way around the texture's axes are.
  static float CalculateTangentSpaceScalar(const CVector3f& normal, const CVector3f& tangent, const CVector3f& binormal);
  // From -1 to 1 to where a shadow map is read.
  static CMatrix4f BuildShadowMapViewportMatrix();
  static float ExtractRetroViewNearDepth(const CMatrix4f& projection);
  static float ComputeNdcDepthFromRetroDepth(const CMatrix4f& projection, float depth);
  static CMatrix4f BuildDepthRangeMatrix(float near, float far);
  static CMatrix4f BuildDepthRangeMatrixInverse(float near, float far);
  // How many pixels something of size 1 has at a distance of 1.
  static float PixelsPerUnit(const CVector2i& viewport, const SProjectionState& state);
  // How many sizes a texture has down to a single pixel.
  static uchar CalcMipCount(uint size);
  static uchar CalcMipCount(uint width, uint height);
  static uchar CalcMipCount(uint width, uint height, uint depth);
};
