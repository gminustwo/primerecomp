#pragma once
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/CSceneRenderSort.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CGameRenderBucketsMP1.hpp"
#include "MetroidPrime/IGameRenderer.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAABox;
class CGameProjectileMP1;
class CGameRenderCommandState;
class CGuiRenderCommandState;
class CParticleGen;

namespace NSceneRenderSort {
// The plane is a water's surface here. The names are guesses, see CStateManagerGameLogicMP1::AddDrawableActor.
constexpr ESortType kST_Normal = kST_Unsorted;
constexpr ESortType kST_InWater = kST_BelowPlane;
constexpr ESortType kST_Water = kST_AbovePlane;
} // namespace NSceneRenderSort

// What draws the scene for MP1: the GameCube game's CCubeRenderer, as far as it is left.
class CGameRendererMP1 final : public IGameRenderer {
public:
  enum EDrawableSorting { kDS_SortedCallback, kDS_UnsortedCallback }; // the GameCube game's names
  typedef void (*TDrawableCallback)(const void* drawable, const void* context, int type);

  CGameRendererMP1();
  ~CGameRendererMP1() override;
  void Initialize() override;
  void Shutdown() override;
  void SetClearScreenColor(bool clear) override;
  void SetFxaaQuality(NFXAA::EQuality quality) override;
  void SetZoneAndRoomGroupIds(uchar zone, uchar room) override;
  void RenderScene(CStateManager& mgr, const CGameDrawState& state, rstl::ncrc_ptr< CSceneProxy >& scene) override;

  void SetRenderCommandStates(const rstl::ncrc_ptr< CGameRenderCommandState >& state,
                              const rstl::ncrc_ptr< CGuiRenderCommandState >& guiState);
  void SetCameraToWorldTransform(const CTransform4f& xf);
  void SetDrawableCallback(TDrawableCallback callback, const void* context);
  void AddDrawable(const void* drawable, const CVector3f& pos, const CAABox& box, float bias,
                   NSceneRenderSort::ESortType sort, int type, EDrawableSorting sorting);
  void AddPlaneObject(const void* drawable, const CAABox& box, const CPlane& plane, int type);
  void AddParticleGen(const CParticleGen& gen, float bias);
  void AddParticleGenExplicit(const CParticleGen& gen, const CVector3f& pos, const CAABox& box, float bias);
  void AddProjectile(const CGameProjectileMP1& projectile);
  void DrawSortedGeometry(const CStateManager& mgr, CGameRenderCommandState& state, uint a, uint b);

  inline void SetPvsMode(int mode) { mPvsMode = mode; } // the GameCube game's; 1 while the game isn't drawn

private:
  static void BucketRenderCallback(EDrawableType type, const void* drawable, SCallbackContextData* context);

  rstl::single_ptr< CRenderJobProxy > mGameJob;
  rstl::single_ptr< CRenderJobProxy > mAuxJob;
  TDrawableCallback mCallback;
  const void* mCallbackContext;
  CTransform4f mCameraToWorld;
  CPlane mViewPlane;
  rstl::single_ptr< CGameRenderBucketsMP1 > mBuckets;
  int mPvsMode;
};
CHECK_SIZEOF(CGameRendererMP1, 0x78);
