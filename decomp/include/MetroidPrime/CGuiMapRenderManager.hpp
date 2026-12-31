#pragma once

#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsIndexBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CRenderPass_FXAA.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/Graphics/SProjectionState.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGuiMapContextSceneNode;
class CMaterialInstance;
class CScene;
class CSceneRenderContext;
class CTransform4f;
struct SGuiMapRenderData;
struct SMaterialDrawInfo;

// Draws the maps of the user interface. The names of the fields are guesses.
class CGuiMapRenderManager {
public:
  enum EMapRenderPass { kMRP_Game, kMRP_HUD };        // the names are guesses
  enum EMapDoorType { kMDT_0, kMDT_1, kMDT_2 };       // the names are guesses

  CGuiMapRenderManager();
  ~CGuiMapRenderManager();

  void RenderGame(CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                  ushort list);
  void RenderHUD(CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                 ushort list);
  void RenderToScreen(CScene& scene, CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                      EMapRenderPass pass, ushort list);

public:
  typedef rstl::ncrc_ptr< CGraphicsTextureToken > TTexture;
  typedef rstl::ncrc_ptr< CGraphicsVertexBufferToken > TVertexBuffer;
  typedef rstl::ncrc_ptr< CGraphicsIndexBufferToken > TIndexBuffer;
  typedef rstl::single_ptr< CMaterialInstanceData > TMaterial;
  typedef rstl::bit_vector< rstl::vector< uint > > TBits;
  typedef rstl::vector< SDrawInstancedIndexedIndirectData > TDraws;

  struct SInstanceBuffer {
    SInstanceBuffer();
    ~SInstanceBuffer();

    TVertexBuffer mBuffer;
    uint mStride;
  };

  struct SWorldIndirectIndexData {
    void Resize(int count);

    TDraws x0_;
    TDraws x10_;
    TDraws x20_;
    TDraws x30_;
  };

  struct SDoorState {
    int mDoor;
    float mDistance; // squared
    CColor4f mColor;
  };

  void GenerateMap(CScene& scene, CGraphicsDeviceContext& context, CGuiMapContextSceneNode& node, EMapRenderPass pass);
  bool Update(CGuiMapContextSceneNode& node);
  void UpdateMapState(const SGuiMapRenderData& data);
  void UpdateWorldData(const SGuiMapRenderData& data);
  void UpdateUniverseData(const SGuiMapRenderData& data);
  void UpdateDoorStates(const SGuiMapRenderData& data);
  bool ShouldRenderUniverseMap(const SGuiMapRenderData& data) const;
  bool ShouldRenderArea(const SGuiMapRenderData& data, int area) const;
  float GetMapFrameLerp(const SGuiMapRenderData& data) const;
  void ClearFrameBuffer(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, EMapRenderPass pass) const;
  TTexture RenderWorldMap(CGraphicsDeviceContext& context, const SGuiMapRenderData& data, CScene& scene,
                          CGraphicsFrameBufferToken& target);
  TTexture RenderUniverse(CGraphicsDeviceContext& context, const SGuiMapRenderData& data, CScene& scene,
                          CGraphicsFrameBufferToken& target);
  void RenderFXAA(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target, TTexture& texture);
  void RenderMapTexture(CGraphicsDeviceContext& context, const SGuiMapRenderData& data,
                        const CGraphicsVertexBufferToken& vertices, const TTexture& texture, float alpha) const;
  void RenderMapTexture(CGraphicsDeviceContext& context, const SGuiMapRenderData& data,
                        const CGraphicsVertexBufferToken& vertices, const TIndexBuffer& indices,
                        const TTexture& texture, float alpha, bool colorBlind) const;
  void RenderOutlines(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                      const SGuiMapRenderData& data) const;
  void RenderOutlineType(NGuiMapFormat::EOutlineRenderType type, CGraphicsDeviceContext& context,
                         const CSceneRenderContext& renderContext, CMaterialInstance& instance,
                         const SGuiMapRenderData& data) const;
  void RenderGeometry(EPrimitive primitive, const TDraws& draws, const CColor4f& color, CMaterialInstance& instance,
                      SMaterialDrawInfo& info, CGraphicsDeviceContext& context) const;
  void RenderDoors(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                   const SGuiMapRenderData& data) const;
  void RenderDoorOutlines(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext, float alpha,
                          const SGuiMapRenderData& data) const;
  void RenderDoorSurfaces(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                          const SGuiMapRenderData& data, EMapDoorType type) const;
  void RenderPathSurfaces(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                          const SGuiMapRenderData& data) const;
  void RenderSurfaceType(NGuiMapFormat::ESurfaceRenderType type, CGraphicsDeviceContext& context,
                         const CSceneRenderContext& renderContext, CMaterialInstance& instance,
                         const SGuiMapRenderData& data) const;
  void RenderFaceSurfaces(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                          const SGuiMapRenderData& data) const;
  void RenderIcons(CGraphicsDeviceContext& context, const CSceneRenderContext& renderContext,
                   const SGuiMapRenderData& data) const;
  void RenderModels(CScene& scene, CGraphicsDeviceContext& context, CSceneRenderContext& renderContext,
                    const SGuiMapRenderData& data) const;
  void RenderScanLines(CGraphicsDeviceContext& context, const SGuiMapRenderData& data) const;
  void RenderWorldHexHighlights(CGraphicsDeviceContext& context, const SGuiMapRenderData& data,
                                const CTransform4f& transform) const;
  void RenderWorldHexSurfaces(CGraphicsDeviceContext& context, const SGuiMapRenderData& data, int world,
                              const CTransform4f& transform) const;
  void RenderWorldHexOutlines(CGraphicsDeviceContext& context, const SGuiMapRenderData& data, int world) const;

  SInstanceBuffer x0_;
  SInstanceBuffer x18_;
  rstl::vector< SInstanceBuffer > mWorldInstances;
  SInstanceBuffer x40_;
  CMaterialInstanceData* x58_;
  TMaterial mLitColorMaterial;
  TMaterial mColorMaterial;
  TMaterial mColorMaterial2;
  TMaterial mDoorMaterial;
  TMaterial mMapMaterial;
  TMaterial mMapColorBlindMaterial;
  TMaterial mHexOutlineMaterial;
  TMaterial mHexSurfaceMaterial;
  TMaterial mClearMaterial;
  rstl::reserved_vector< TMaterial, 10 > mIconMaterials;
  rstl::optional_object< TCachedToken< CGraphicsTextureToken > > mTexture;
  TMaterial mTextureMaterial;
  NGuiMapFormat::CGuiMapRenderData mRenderData;
  rstl::vector< rstl::single_ptr< NGuiMapFormat::CUniverseWorldResourceData > > mWorlds;
  rstl::vector< CVector4f, TGraphicsAllocator > x318_;
  int mState;
  NGuiMapFormat::EViewDirection mViewDirection;
  int mPlayerAreaIndex;
  int mSelectedAreaIndex;
  TBits mAreasVisible;
  TBits mAreasVisited;
  TBits mDoorsVisible;
  TBits mDoorsVisited;
  int mHintCount;
  CAABox2i mViewport;
  CColor4f mDoorColor;
  TVertexBuffer mQuadVertices;
  TVertexBuffer mFrameVertices;
  TIndexBuffer mFrameIndices;
  TVertexBuffer mCubeVertices;
  TIndexBuffer mCubeIndices;
  TVertexBuffer x410_;
  TIndexBuffer x420_;
  TVertexBuffer x430_;
  TIndexBuffer x440_;
  TVertexBuffer mScreenVertices;
  rstl::vector< int > mVisibleAreas;
  rstl::vector< SDoorState > x470_;
  rstl::vector< NGuiMapFormat::SDoorInstance, TGraphicsAllocator > x480_;
  rstl::vector< NGuiMapFormat::SDoorInstance, TGraphicsAllocator > x490_;
  rstl::vector< NGuiMapFormat::SIconInstance, TGraphicsAllocator > mIcons;
  rstl::reserved_vector< rstl::optional_object< TCachedToken< CGraphicsTextureToken > >, 10 > mIconTextures;
  rstl::reserved_vector< CVector4f, 10 > mIconSizes;
  rstl::ncrc_ptr< CGraphicsFrameBufferToken > mFrameBuffer;
  TTexture mResult;
  SProjectionState mProjection;
  bool mShowSelectedHex : 1;
  bool mShowPlayerHex : 1;
  bool mSameHex : 1;
  CColor4f x6b8_;
  CColor4f x6c8_;
  CVector4f x6d8_;
  int mPass;
  bool mSelectedAreaVisited;
  SWorldIndirectIndexData mVisitedDraws;
  SWorldIndirectIndexData mUnvisitedDraws;
  SWorldIndirectIndexData mPlayerAreaDraws;
  SWorldIndirectIndexData mSelectedAreaDraws;
  rstl::single_ptr< CRenderPass_FXAA > mFXAA;
  float mLostHealth;
  float mLowHealth;
};
CHECK_OFFSETOF(CGuiMapRenderManager, mRenderData, 0x128);
CHECK_OFFSETOF(CGuiMapRenderManager, mQuadVertices, 0x3c0);
CHECK_OFFSETOF(CGuiMapRenderManager, mFrameBuffer, 0x670);
CHECK_SIZEOF(CGuiMapRenderManager, 0x800);
