#pragma once

#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "types.h"

class CAABox;
class CGraphicsDeviceContext;
class CModelRenderableDrawContext;
class CRenderModel;
class CSceneRenderContext;

// Binds the state for each mesh of a model, unless the one before had the same, and puts the cull mode back at the end.
// The names of the fields are guesses.
class CModelRenderableDrawHelper {
public:
  CModelRenderableDrawHelper(CGraphicsDeviceContext& context, const CModelRenderableDrawContext& drawContext);
  CModelRenderableDrawHelper(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                             const CMaterialInstance* instance, ECompareFunction compare, EDepthWriteEnabled depthWrite,
                             bool noDepthFx, bool keepGfxState, const CAABox* bounds);
  ~CModelRenderableDrawHelper();

  // The classes of meshes that are drawn with the sorted ones, one bit each.
  static ushort BuildSortedMeshClassMask(const CSceneRenderContext& renderContext);
  NModelFormat::EMeshClass GetForcedAlphaMeshClassEquivalent(NModelFormat::EMeshClass meshClass);

  void SetupStateForMesh_Unsorted(const CRenderModel& model, ushort mesh, bool allowVertexBlend);
  void SetupStateForMesh_Unsorted(NModelFormat::EMeshClass meshClass, bool twoSided, bool vertexBlend);
  void SetupStateForMesh_Sorted(NModelFormat::EMeshClass meshClass, bool twoSided, const CAABox& bounds);
  void SetupStateForMesh_ForcedSorted(NModelFormat::EMeshClass meshClass, bool twoSided, const CAABox& bounds);

  void SetupGfxStateForUnsortedMeshClass(NModelFormat::EMeshClass meshClass);
  void SetupMtrlLinksForUnsortedMeshClass(NModelFormat::EMeshClass meshClass, bool vertexBlend);
  void SetupTwoSidedState(bool twoSided);
  void SetupGfxStateForSortedMeshClass(NModelFormat::EMeshClass meshClass);
  void SetupMtrlLinksForSortedMeshClass(NModelFormat::EMeshClass meshClass);
  void SetupDepthFXForSortedMeshClass(NModelFormat::EMeshClass meshClass, const CAABox& bounds);
  void SetupDepthFXForSortedMeshClass(NModelFormat::EMeshClass meshClass, const CAABox& bounds,
                                      CMaterialInstance& instance);
  void SetupDepthWrite(EDepthWriteEnabled depthWrite);

  // The names are guesses.
  inline CMaterialInstance& Instance() { return mInstance; }
  inline void KeepLinks() { mLinkState = mInstance.GetState(); } // what was added so far is for all meshes
  inline bool IsSortedMeshClass(NModelFormat::EMeshClass meshClass) const {
    return (mSortedMeshClasses >> meshClass) & 1;
  }

private:
  inline ECullMode GetCullMode(bool twoSided) const { return twoSided ? kCM_None : ECullMode(mCullMode); }

  CGraphicsDeviceContext& mContext;
  const CSceneRenderContext& mRenderContext;
  ushort mSortedMeshClasses;
  uchar mCullMode; // what was bound before
  ECompareFunction mCompare;
  EDepthWriteEnabled mDepthWrite;
  const CAABox* mBounds; // of all copies together
  CMaterialInstance mInstance;
  CMaterialInstance::SMaterialInstanceLinkState mLinkState; // without what is only for one class of mesh
  NModelFormat::EMeshClass mMeshClass;
  bool mTwoSided : 1;
  bool mVertexBlend : 1;
  bool mNoDepthFx : 1;
  bool mKeepGfxState : 1;
};
CHECK_SIZEOF(CModelRenderableDrawHelper, 0x238);
