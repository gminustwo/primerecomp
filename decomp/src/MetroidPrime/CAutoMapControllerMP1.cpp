#include "MetroidPrime/CAutoMapControllerMP1.hpp"

#include "GuiSys/CGuiMapContextSceneNodeProxy.hpp"
#include "GuiSys/SGuiMapRenderData.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CCappedCylinder.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/NCollisionRayCast.hpp"
#include "MetroidPrime/CDummyWorldMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CMapAreaMP1.hpp"
#include "MetroidPrime/CMapWorldInfoMP1.hpp"
#include "MetroidPrime/CMapWorldMP1.hpp"
#include "MetroidPrime/CRedundantHintSetMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakAutoMapperMP1.hpp"

using NGuiMapFormat::CMapRenderState;
using NGuiMapFormat::SUniverseRenderColors;
using NGuiMapFormat::TUniverseRenderColors;

static inline const CMapWorldInfoMP1& map_world_info(const CObjectId& world) {
  return *gpGameState->StateForWorld(world).GetMapWorldInfo();
}

inline void CAutoMapControllerMP1::FindWorldIndex(const CObjectId& world, int& index) const {
  const CMapUniverseMP1& universe = *mUniverse.GetLast();
  for (int i = 0; i < universe.GetNumMapWorldDatas(); ++i) {
    if (universe.GetMapWorldData(i).GetWorldAssetId() == world) {
      index = i;
      break;
    }
  }
}

CAutoMapControllerMP1::CAutoMapControllerMP1(const CStateManager& mgr)
: mUniverse(gpResourceStore->GetObj("LMPU_MapUniverse"))
, mFocusWorldIndex(0)
, mFocusWorld(static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic())->GetWorld())
, mPlayerWorld(nullptr)
, mWorldChanged(true)
, mUniverseOffsets(6, CVector3f(0.f, 0.f, 0.f))
, mWorldColors(6, TUniverseRenderColors(2))
, mFocusWorldAssetId(CObjectId::Invalid())
, mPlayerAreaAssetId(mgr.AreaManager()->GetCurrentAreaAssetId())
, mSelectedWorldAssetId(CObjectId::Invalid())
, mSelectedAreaAssetId(mPlayerAreaAssetId)
, x26c_(0) {
  mUniverse.Lock();
  mFocusWorldAssetId = static_cast< const CStateManagerGameLogicMP1* >(mgr.GameLogic())->GetWorld()->IGetWorldAssetId();
  mUniverseOffsets[0] = gpTweakAutoMapper->x1fc_;
  mUniverseOffsets[1] = gpTweakAutoMapper->x208_;
  mUniverseOffsets[2] = gpTweakAutoMapper->x214_;
  mUniverseOffsets[3] = gpTweakAutoMapper->x220_;
  mUniverseOffsets[4] = gpTweakAutoMapper->x22c_;
  mUniverseOffsets[5] = gpTweakAutoMapper->x238_;
  const CColor4f surface0 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x358_);
  const CColor4f outline0 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x368_);
  const CColor4f surface1 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x378_);
  const CColor4f outline1 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x388_);
  const CColor4f surface2 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x398_);
  const CColor4f outline2 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x3a8_);
  const CColor4f surface3 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x3b8_);
  const CColor4f outline3 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x3c8_);
  const CColor4f surface4 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x3d8_);
  const CColor4f outline4 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x3e8_);
  const CColor4f surface5 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x3f8_);
  const CColor4f outline5 = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x408_);
  mWorldColors[0][0].mOutline = CColor4f::ScaleRGB(outline0, gpTweakAutoMapper->x438_);
  mWorldColors[0][0].mSurface = CColor4f::ScaleRGB(surface0, gpTweakAutoMapper->x438_);
  mWorldColors[1][0].mOutline = CColor4f::ScaleRGB(outline1, gpTweakAutoMapper->x43c_);
  mWorldColors[1][0].mSurface = CColor4f::ScaleRGB(surface1, gpTweakAutoMapper->x43c_);
  mWorldColors[2][0].mOutline = CColor4f::ScaleRGB(outline2, gpTweakAutoMapper->x440_);
  mWorldColors[2][0].mSurface = CColor4f::ScaleRGB(surface2, gpTweakAutoMapper->x440_);
  mWorldColors[3][0].mOutline = CColor4f::ScaleRGB(outline3, gpTweakAutoMapper->x444_);
  mWorldColors[3][0].mSurface = CColor4f::ScaleRGB(surface3, gpTweakAutoMapper->x444_);
  mWorldColors[4][0].mOutline = CColor4f::ScaleRGB(outline4, gpTweakAutoMapper->x448_);
  mWorldColors[4][0].mSurface = CColor4f::ScaleRGB(surface4, gpTweakAutoMapper->x448_);
  mWorldColors[5][0].mOutline = CColor4f::ScaleRGB(outline5, gpTweakAutoMapper->x44c_);
  mWorldColors[5][0].mSurface = CColor4f::ScaleRGB(surface5, gpTweakAutoMapper->x44c_);
  mWorldColors[0][1].mOutline = outline0;
  mWorldColors[0][1].mSurface = surface0;
  mWorldColors[1][1].mOutline = outline1;
  mWorldColors[1][1].mSurface = surface1;
  mWorldColors[2][1].mOutline = outline2;
  mWorldColors[2][1].mSurface = surface2;
  mWorldColors[3][1].mOutline = outline3;
  mWorldColors[3][1].mSurface = surface3;
  mWorldColors[4][1].mOutline = outline4;
  mWorldColors[4][1].mSurface = surface4;
  mWorldColors[5][1].mOutline = outline5;
  mWorldColors[5][1].mSurface = surface5;
}

CAutoMapControllerMP1::~CAutoMapControllerMP1() {}

void CAutoMapControllerMP1::Update(const CStateManager& mgr) {
  mFocusWorldAssetId = mUniverse.GetLast()->GetMapWorldData(mFocusWorldIndex).GetWorldAssetId();
  const CObjectId lastArea = mPlayerAreaAssetId;
  mPlayerAreaAssetId = mgr.AreaManager()->GetCurrentAreaAssetId();
  if (mPlayerAreaAssetId != lastArea) {
    RecalculateWorldSphere(mgr);
  }
}

void CAutoMapControllerMP1::RecalculateWorldSphere(const CStateManager& mgr) const {
  const IWorldMP1* const world = mFocusWorld;
  if (world != nullptr) {
    const CMapWorldMP1& mapWorld = *world->IGetMapWorld();
    mapWorld.RecalculateWorldSphere(mgr, map_world_info(world->IGetWorldAssetId()), *world);
  }
}

// The one closest to the line of sight.
static inline CObjectId find_closest_visible_area(const CStateManager& mgr, const IWorldMP1& world,
                                                  const CMapWorldInfoMP1& info, const CVector3f& offset,
                                                  CMapRenderState& state) {
  const CMapWorldMP1& mapWorld = *world.IGetMapWorld();
  const rstl::vector< CObjectId > areas = mapWorld.GetVisibleAreas(mgr, world, info);
  if (areas.empty()) {
    return CObjectId::Invalid();
  }
  const CTransform4f camera = state.mCameraOrientation.BuildTransform4f();
  const CVector3f point = CTransform4f::Translate(offset).GetQuickInverse() * state.mAreaPoint;
  const CVector3f forward(camera.Get(0, 2), camera.Get(1, 2), camera.Get(2, 2));
  CObjectId closest = CObjectId::Invalid();
  float closestDistance = 3.4028235e+38f;
  for (rstl::vector< CObjectId >::const_iterator it = areas.begin(); it != areas.end(); ++it) {
    const CMapAreaMP1& area = *mapWorld.GetMapArea(*it);
    const CVector3f center = area.GetBoundingBox().GetCenterPoint();
    const CVector3f toCenter = center - point;
    CVector3f onLine = point;
    if (toCenter.IsNormalizable()) {
      onLine = point + forward * CVector3f::Dot(forward, toCenter);
    }
    const float distance = (onLine - center).MagSquared();
    if (distance < closestDistance) {
      state.xb8_[0] = area.GetAreaIndex();
      closest = *it;
      closestDistance = distance;
    }
  }
  return closest;
}

void CAutoMapControllerMP1::UpdateSelectedWorldData(const CStateManager& mgr, CMapRenderState& state) {
  const IWorldMP1& world = *mFocusWorld;
  const CVector3f& offset = GetUniverseOffsetForWorld(mFocusWorldIndex);
  const CMapWorldInfoMP1& info = map_world_info(world.IGetWorldAssetId());
  bool select;
  if (mSelectedAreaAssetId == CObjectId::Invalid()) {
    mSelectedAreaAssetId = find_closest_visible_area(mgr, world, info, offset, state);
    select = true;
  } else {
    select = (x26c_ | 4) == 5;
  }
  CObjectId hit;
  {
    const CMapWorldMP1& mapWorld = *world.IGetMapWorld();
    const rstl::vector< CObjectId > areas = mapWorld.GetVisibleAreas(mgr, world, info);
    if (areas.empty()) {
      state.xb8_[0] = -1;
      hit = CObjectId::Invalid();
    } else {
      const CTransform4f camera = state.mCameraOrientation.BuildTransform4f();
      const CVector3f point = CTransform4f::Translate(offset).GetQuickInverse() * state.mAreaPoint;
      const CVector3f forward(camera.Get(0, 2), camera.Get(1, 2), camera.Get(2, 2));
      const CFixedLengthRay ray(point - forward * 30000.f * 0.5f, CUnitVector3f(forward), 30000.f);
      CVector3f hitPoint(0.f, 0.f, 0.f);
      CUnitVector3f normal(CVector3f::skUpVector);
      CAABox bounds = CAABox::skInvertedBox;
      float distance = 3.4028235e+38f;
      float closestDistance = 3.4028235e+38f;
      hit = CObjectId::Invalid();
      for (rstl::vector< CObjectId >::const_iterator it = areas.begin(); it != areas.end(); ++it) {
        const CMapAreaMP1& area = *mapWorld.GetMapArea(*it);
        if (area.HasCollision()) {
          if (area.TestCollision(ray, *it == mSelectedAreaAssetId, hitPoint, normal, distance)) {
            if (distance < closestDistance) {
              if (select) {
                state.mAreaPoint = hitPoint + offset;
                state.xb8_[0] = area.GetAreaIndex();
              }
              hit = *it;
              closestDistance = distance;
            }
          } else if (hit == CObjectId::Invalid()) {
            const CAABox& areaBounds = area.GetBoundingBox();
            bounds.AccumulateBounds(areaBounds.GetMinPoint());
            bounds.AccumulateBounds(areaBounds.GetMaxPoint());
          }
        }
      }
      if (hit == CObjectId::Invalid() &&
          NCollisionRayCast::AABox(ray, bounds, hitPoint, normal, distance) == NCollisionRayCast::kRR_Hit) {
        hit = mSelectedAreaAssetId;
      }
    }
  }
  const bool isHit = hit != CObjectId::Invalid();
  if (select && isHit) {
    mSelectedAreaAssetId = hit;
  } else if (!isHit && x26c_ == 0) {
    x26c_ = 4;
  }
}

const CVector3f& CAutoMapControllerMP1::GetUniverseOffsetForWorld(int world) const {
  return world >= 0 && world < 6 ? mUniverseOffsets[world] : CVector3f::skZeroVector;
}

void CAutoMapControllerMP1::UpdateSelectedUniverseData(const CStateManager& mgr, CMapRenderState& state) {
  const bool select = x26c_ != 0 || state.xb8_[3] == -1;
  if (select) {
    state.xb8_[3] = -1;
    state.xb8_[4] = -1;
  }
  bool hit = false;
  const CMapUniverseMP1* const universe = mUniverse.GetLast();
  if (universe != nullptr) {
    float distance = 30000.f;
    CVector3f point(0.f, 0.f, 0.f);
    CUnitVector3f normal(CVector3f::skUpVector);
    const CTransform4f camera = state.mCameraOrientation.BuildTransform4f(state.mAreaPoint);
    const CVector3f forward(camera.Get(0, 2), camera.Get(1, 2), camera.Get(2, 2));
    const CFixedLengthRay ray(state.mAreaPoint - forward * 30000.f * 0.5f, CUnitVector3f(forward), 30000.f);
    float closestCenter = 3.4028235e+38f;
    float closestHit = 30000.f;
    for (int i = 0; i < universe->GetNumMapWorldDatas(); ++i) {
      const CMapWorldData& data = universe->GetMapWorldData(i);
      if (map_world_info(data.GetWorldAssetId()).IsWorldVisitedOrMapped()) {
        const bool inBounds = NCollisionRayCast::AABox(ray, data.GetBounds()) != NCollisionRayCast::kRR_Miss;
        if (inBounds) {
          hit = true;
        }
        if (select && inBounds) {
          for (int j = 0; j < data.GetNumMapAreaDatas(); ++j) {
            const CTransform4f& hexagon = data.GetMapAreaData(j).mTransform;
            const CVector3f from = hexagon.GetTranslation();
            const CVector3f to = from + CVector3f(0.f, hexagon.Get(2, 2) * 20.f, 0.f);
            if (NCollisionRayCast::Cylinder(ray, CCappedCylinder::FromEndPoints(from, to, 75.f), point, normal,
                                            distance) == NCollisionRayCast::kRR_Hit &&
                distance < closestHit) {
              mSelectedWorldAssetId = data.GetWorldAssetId();
              state.mAreaPoint = point;
              state.xb8_[3] = i;
              state.xb8_[4] = j;
              closestHit = distance;
            }
          }
        }
        if (state.xb8_[4] == -1 && select) {
          const CVector3f center = data.GetBounds().GetCenterPoint();
          const CVector3f toCenter = center - state.mAreaPoint;
          CVector3f onLine = state.mAreaPoint;
          if (toCenter.IsNormalizable()) {
            onLine = state.mAreaPoint + ray.GetDirection() * CVector3f::Dot(toCenter, ray.GetDirection());
          }
          const float centerDistance = (onLine - center).MagSquared();
          if (centerDistance < closestCenter) {
            mSelectedWorldAssetId = data.GetWorldAssetId();
            state.xb8_[3] = i;
            closestCenter = centerDistance;
          }
        }
      }
    }
  }
  if (!hit && x26c_ == 0) {
    x26c_ = 4;
  }
}

void CAutoMapControllerMP1::UpdateUniversePlayerIndices(CMapRenderState& state) const {
  state.xb8_[1] = -1;
  state.xb8_[2] = -1;
  const CMapUniverseMP1* const universe = mUniverse.GetLast();
  if (universe != nullptr && mPlayerWorld != nullptr) {
    const CMapAreaMP1* const area = mPlayerWorld->IGetMapWorld()->GetMapArea(mPlayerAreaAssetId).get();
    FindWorldIndex(mFocusWorld->IGetWorldAssetId(), state.xb8_[1]);
    if (area != nullptr) {
      const CVector3f center = area->GetBoundingBox().GetCenterPoint() + mUniverseOffsets[mFocusWorldIndex];
      const CMapWorldData& data = universe->GetMapWorldDataByWorldAssetId(mPlayerWorld->IGetWorldAssetId());
      float closest = 30000.f;
      for (int i = 0; i < data.GetNumMapAreaDatas(); ++i) {
        const CTransform4f& hexagon = data.GetMapAreaData(i).mTransform;
        const CVector3f toHexagon =
            hexagon.GetTranslation() + CVector3f(0.f, hexagon.Get(2, 2) * 20.f * 0.5f, 0.f) - center;
        const float distance = toHexagon.MagSquared();
        if (distance < closest) {
          state.xb8_[2] = i;
          closest = distance;
        }
      }
    }
  }
}

void CAutoMapControllerMP1::UpdateDummyWorldLoading(const CStateManager& mgr) {
  for (int i = 0; i < mDummyWorlds.size(); ++i) {
    if (mDummyWorlds[i].get() != nullptr) {
      mDummyWorlds[i]->ICheckWorldComplete(mgr);
    }
  }
}

void CAutoMapControllerMP1::UpdateByAutoPilotInstructions(
    const rstl::list< NMapUtilsMP1::CAutoPilotInstruction >& instructions) {
  if (instructions.size() > 0) {
    const NMapUtilsMP1::CAutoPilotInstruction& next = *instructions.begin();
    const NMapUtilsMP1::EInstruction instruction = next.GetInstruction();
    if (instruction == NMapUtilsMP1::kI_PanToWorld || instruction == NMapUtilsMP1::kI_SwitchToWorld) {
      const uint hint = next.GetParam();
      const uint beacon = next.GetParam2();
      mSelectedWorldAssetId =
          gpUniverseInfo->GetRedundantHintSet().GetHints()[int(hint)].GetBeacons()[int(beacon)].GetWorldAssetId();
    }
  }
  if (HasNewWorld()) {
    const CMapUniverseMP1& universe = *mUniverse.GetLast();
    FindWorldIndex(mSelectedWorldAssetId, mFocusWorldIndex);
    const CObjectId playerWorld = mPlayerWorld->IGetWorldAssetId();
    for (int i = 0; i < mDummyWorlds.size(); ++i) {
      const CObjectId world = universe.GetMapWorldData(i).GetWorldAssetId();
      if (i == mFocusWorldIndex && playerWorld != world && mDummyWorlds[i].get() == nullptr) {
        mDummyWorlds[i] = rstl::auto_ptr< IWorldMP1 >(NEW CDummyWorldMP1(*gpResourceStore, world, true));
      }
    }
    SetFocusWorld(playerWorld == universe.GetMapWorldData(mFocusWorldIndex).GetWorldAssetId() ? mPlayerWorld : nullptr,
                  false);
  }
}

bool CAutoMapControllerMP1::HasNewWorld() const {
  return mSelectedWorldAssetId != CObjectId::Invalid() && mSelectedWorldAssetId != mFocusWorldAssetId;
}

void CAutoMapControllerMP1::SetFocusWorld(const IWorldMP1* world, bool findIndex) {
  if (mFocusWorld != world) {
    mFocusWorld = world;
    mWorldChanged = true;
    mSelectedAreaAssetId = CObjectId::Invalid();
    x26c_ = 4;
    if (findIndex) {
      if (world != nullptr) {
        FindWorldIndex(world->IGetWorldAssetId(), mFocusWorldIndex);
      } else {
        mFocusWorldIndex = -1;
      }
    }
  }
}

void CAutoMapControllerMP1::UpdateMapVisibility(const CStateManager& mgr, CGuiMapContextSceneNodeProxy& proxy,
                                                bool neighborsOnly) {
  proxy.ClearVisibleAreas();
  const IWorldMP1* const world = mFocusWorld;
  if (world != nullptr) {
    if (!world->IHasMapWorld()) {
      return;
    }
    const CMapWorldMP1& mapWorld = *world->IGetMapWorld();
    const CMapWorldInfoMP1& info = map_world_info(world->IGetWorldAssetId());
    if (neighborsOnly) {
      const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetCurrentArea();
      UpdateAreaRenderState(area->GetAssetId(), mapWorld, info, proxy);
      const CVector3f place = mapWorld.GetMapArea(area->GetAssetId())->GetX60();
      const rstl::vector< CObjectId >& neighbors = area->GetNeighborRooms();
      for (rstl::vector< CObjectId >::const_iterator it = neighbors.begin(); it != neighbors.end(); ++it) {
        if (close_enough(place, mapWorld.GetMapArea(*it)->GetX60(), 0.0001f)) {
          UpdateAreaRenderState(*it, mapWorld, info, proxy);
        }
      }
    } else {
      const rstl::vector< CObjectId > areas = mapWorld.GetVisibleAreas(mgr, *world, info);
      for (rstl::vector< CObjectId >::const_iterator it = areas.begin(); it != areas.end(); ++it) {
        UpdateAreaRenderState(*it, mapWorld, info, proxy);
      }
    }
  }
  const CMapUniverseMP1& universe = *mUniverse.GetLast();
  const int worlds = universe.GetNumMapWorldDatas();
  proxy.ResetWorldCount(worlds);
  for (int i = 0; i < worlds; ++i) {
    const rstl::rc_ptr< CMapWorldInfoMP1 > info =
        gpGameState->StateForWorld(universe.GetMapWorldData(i).GetWorldAssetId()).GetMapWorldInfo();
    proxy.SetWorldVisited(i, info->IsWorldVisitedOrMapped());
  }
}

void CAutoMapControllerMP1::UpdateAreaRenderState(const CObjectId& area, const CMapWorldMP1& mapWorld,
                                                  const CMapWorldInfoMP1& info,
                                                  CGuiMapContextSceneNodeProxy& proxy) const {
  const CMapAreaMP1& mapArea = *mapWorld.GetMapArea(area);
  const bool mapped = info.IsWorldOrAreaMapped(area);
  proxy.SetAreaVisited(mapArea.GetAreaIndex(), info.IsAreaVisited(area));
  proxy.SetAreaVisible(mapArea.GetAreaIndex(),
                       mapArea.GetIsVisibleToAutoMapper(mapped, info.IsAreaVisitedOrRhsVisible(area)));
  const rstl::vector< CMappableObjectMP1 >& objects = mapArea.GetMappableObjects();
  for (int i = 0; i < objects.size(); ++i) {
    const CMappableObjectMP1& object = objects[i];
    const uint type = object.GetType();
    if (CMappableObjectMP1::IsDoorType(type)) {
      proxy.SetDoorVisible(object.GetDrawIndex(), object.GetIsVisibleToAutoMapper(mapped, info));
      proxy.SetDoorVisited(object.GetDrawIndex(), info.IsDoorVisited(object.GetId()));
      proxy.SetDoorMissile(object.GetDrawIndex(), type == 1);
    }
  }
}

void CAutoMapControllerMP1::SetCurrPlayerWorld(IWorldMP1* world) { mPlayerWorld = world; }

bool CAutoMapControllerMP1::HasValidWorld() const {
  return mFocusWorld != nullptr || mDummyWorlds[mFocusWorldIndex].get() != nullptr;
}

bool CAutoMapControllerMP1::HasNewArea() const {
  return mSelectedAreaAssetId != CObjectId::Invalid() && mSelectedAreaAssetId != mPlayerAreaAssetId;
}

bool CAutoMapControllerMP1::CanEnter() const {
  if (HasValidWorld()) {
    const CMapUniverseMP1& universe = *mUniverse.GetLast();
    const CObjectId& world = mFocusWorld->IGetWorldAssetId();
    for (int i = 0; i < universe.GetNumMapWorldDatas(); ++i) {
      if (universe.GetMapWorldData(i).GetWorldAssetId() == world) {
        return true;
      }
    }
  }
  return false;
}

bool CAutoMapControllerMP1::CheckLoadComplete() {
  if (!mUniverse.TryToCache()) {
    return false;
  }
  mDummyWorlds = rstl::vector< rstl::auto_ptr< IWorldMP1 > >(mUniverse.GetLast()->GetNumMapWorldDatas());
  FindWorldIndex(mFocusWorld->IGetWorldAssetId(), mFocusWorldIndex);
  return true;
}

bool CAutoMapControllerMP1::CheckAndConsumeWorldChangedFlag() {
  const bool changed = mWorldChanged;
  mWorldChanged = false;
  return changed;
}

IWorldMP1* CAutoMapControllerMP1::DummyWorld(int index) { return mDummyWorlds[index].get(); }

rstl::ncrc_ptr< CMapAreaMP1 > CAutoMapControllerMP1::GetSelectedMapArea() const {
  if (mFocusWorld != nullptr && mFocusWorld->IHasMapWorld()) {
    return mFocusWorld->IGetMapWorld()->GetMapArea(mSelectedAreaAssetId);
  }
  return rstl::make_ncrc_ptr< CMapAreaMP1 >();
}

int CAutoMapControllerMP1::GetPlayerAreaIndex() const {
  if (mFocusWorld != nullptr && mFocusWorld == mPlayerWorld && mFocusWorld->IHasMapWorld()) {
    const CMapAreaMP1* const area = mFocusWorld->IGetMapWorld()->GetMapArea(mPlayerAreaAssetId).get();
    if (area != nullptr) {
      return area->GetAreaIndex();
    }
  }
  return -1;
}

const CVector3f& CAutoMapControllerMP1::GetWorldCenter(const CObjectId& world) const {
  return mUniverse.GetLast()->GetMapWorldDataByWorldAssetId(world).GetWorldCenterPoint();
}

CVector3f CAutoMapControllerMP1::GetAreaHexPos(int area) const {
  const CMapUniverseMP1* const universe = mUniverse.GetLast();
  if (universe != nullptr && mFocusWorldIndex >= 0 && area >= 0) {
    return universe->GetMapWorldData(mFocusWorldIndex).GetMapAreaData(area).mTransform.GetTranslation();
  }
  return CVector3f(0.f, 0.f, 0.f);
}

const CVector3f& CAutoMapControllerMP1::GetCenter() const { return mUniverse.GetLast()->GetMapUniverseCenterPoint(); }

float CAutoMapControllerMP1::GetRadius() const { return mUniverse.GetLast()->GetMapUniverseRadius(); }

const CObjectId& CAutoMapControllerMP1::GetWorldAssetId(int index) const {
  return GetMapDataByIndex(index).GetWorldAssetId();
}

const CMapWorldData& CAutoMapControllerMP1::GetMapDataByIndex(int index) const {
  return mUniverse.GetLast()->GetMapWorldData(index);
}

void CAutoMapControllerMP1::InitializeUniverseRenderData(SGuiMapRenderData& data) const {
  const CMapUniverseMP1* const universe = mUniverse.GetLast();
  if (universe != nullptr) {
    const int worlds = universe->GetNumMapWorldDatas();
    data.mWorlds.reserve(worlds);
    data.mWorldsVisited.resize(worlds, false);
    TUniverseRenderColors colors(2);
    for (int i = 0; i < worlds; ++i) {
      colors[0] = mWorldColors[i][0];
      colors[1] = mWorldColors[i][1];
      const CMapWorldData& world = universe->GetMapWorldData(i);
      data.mWorlds.push_back(rstl::single_ptr< NGuiMapFormat::CUniverseWorldResourceData >(
          NEW NGuiMapFormat::CUniverseWorldResourceData(world.GetWorldAssetId(), world.GetAreaTransforms(), colors)));
      data.mWorldsVisited.set(i, map_world_info(world.GetWorldAssetId()).IsWorldVisitedOrMapped());
    }
    data.mChanged |= SGuiMapRenderData::kC_Universe;
  }
}
