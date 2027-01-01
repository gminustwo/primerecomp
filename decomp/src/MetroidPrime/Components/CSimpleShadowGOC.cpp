#include "MetroidPrime/Components/CSimpleShadowGOC.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/COBBox.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CSimpleShadowSceneNodeProxy.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/Components/CActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSimpleShadow.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

// The names are guesses.
static const float skSamePlane = 0.001f;
static const float skParallel = 0.00001f;
static const float skFloorNormal = 0.5f; // of the normal's height

namespace {
// Of the objects, those with one of two behaviors.
class CShadowReceiverFilter : public ICollisionFilter {
public:
  bool Passes(const CCollidableObject&, const CCollisionMaterial& material) const override {
    return (material.GetFilters() & 0x12) != 0;
  }
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override {
    return Passes(object, material) && NCollisionUtils::is_floor(material, normal);
  }
  void PutTo(COutputStream&) const override {}
};

// Of the surfaces, the same.
class CShadowFloorFilter : public ICollisionFilter {
public:
  bool Passes(const CCollidableObject&, const CCollisionMaterial& material) const override {
    return (material.GetFilters() & 0x12) != 0;
  }
  bool SurfaceCollisionPasses(const CCollidableObject& object, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) const override {
    return Passes(object, material) && NCollisionUtils::is_floor(material, normal);
  }
  void PutTo(COutputStream&) const override {}
};

inline SLightDistanceAttenuation AttenuationOf(const SLdrLightDistanceAttenuation& data) {
  return SLightDistanceAttenuation::FromValues(ELightDistanceAttn(data.mLightDistanceAttenuationType), data.x4_,
                                               data.x8_);
}

inline float Lerp(float a, float b, float t) { return a + t * (b - a); }

inline bool AnyActive(const rstl::vector< CRenderGOC* >& components) {
  for (const CRenderGOC* const component : components) {
    if (component->IsReallyActive()) {
      return true;
    }
  }
  return false;
}
} // namespace

COMPONENT_CASTS_SOURCE(CSimpleShadowGOC, 0x212bcdf5)

COMPONENT_TYPE_SOURCE(CSimpleShadowGOC, 0x212bcdf5)

COMPONENT_INTERFACE_SOURCE(CSimpleShadowGOC, 0x212bcdf5)

void CSimpleShadowGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CSimpleShadowGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  DisconnectFunctors();
  mSceneNodes.clear();
}

CSimpleShadowGOC::CGetAllRenderMethodsVisitor::CGetAllRenderMethodsVisitor(rstl::vector< IRenderMethod* >& methods)
: mMethods(methods) {}

void CSimpleShadowGOC::CGetAllRenderMethodsVisitor::Visit(CStateManager& mgr, IRenderMethod& method) {
  rstl::reserve_more(mMethods, 1);
  mMethods.push_back(&method);
}

template < typename T >
void CSimpleShadowGOC::CGetAllComponentsByInterfaceTypeVisitor< T >::Visit(CStateManager& mgr,
                                                                           CGameObjectComponent& component) {
  rstl::reserve_more(mComponents, 1);
  mComponents.push_back(T::CastToPtr(component));
}

template <>
void CSimpleShadowGOC::CGetAllComponentsByInterfaceTypeVisitor< ITouchableGOC >::Visit(CStateManager& mgr,
                                                                                       CGameObjectComponent& component) {
  rstl::reserve_more(mComponents, 1);
  mComponents.push_back(component.GetInterfaceType() == EComponentInterfaceType(0x3f069be4)
                            ? static_cast< ITouchableGOC* >(&component)
                            : nullptr);
}

CSimpleShadowGOC::SBoundedShadowPlane::SBoundedShadowPlane(const CPlane& plane, const CAABox& bounds,
                                                           float distanceSquared)
: mPlane(plane), mBounds(bounds), mDistanceSquared(distanceSquared) {}

CSimpleShadowGOC::SComparePlaneCloseEnough::SComparePlaneCloseEnough(const CPlane& plane, float epsilon)
: mPlane(plane), mEpsilon(epsilon) {}

bool CSimpleShadowGOC::SComparePlaneCloseEnough::operator()(const SBoundedShadowPlane& other) const {
  return close_enough(mPlane, other.mPlane, mEpsilon);
}

bool CSimpleShadowGOC::SComparePlaneDistanceSquared::operator()(const SBoundedShadowPlane& a,
                                                                const SBoundedShadowPlane& b) const {
  return a.mDistanceSquared < b.mDistanceSquared;
}

CSimpleShadowGOC::CSimpleShadowGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mPostMovePhysicsSlot(*this, &CSimpleShadowGOC::PostMovePhysics)
, mCharacter(nullptr)
, mCenterNode(-1)
, mOpacityAttenuation(SLightDistanceAttenuation::None())
, mSizeScaleAttenuation(SLightDistanceAttenuation::None())
, mCollisionIgnoreId(kInvalidPhysicsObjectId)
, mBaseBounds(CAABox::skInvertedBox)
, mCastBounds(CAABox::skInvertedBox)
, mDrawBounds(CAABox::skInvertedBox)
, mShownByAnimation(true) {}

void CSimpleShadowGOC::PostMovePhysics(CStateManager& mgr, float dt) {
  for (const rstl::ncrc_ptr< CSimpleShadowSceneNodeProxy >& node : mSceneNodes) {
    node->SetActive(false);
  }
  if (!ShouldRender() || mPlanes.capacity() == 0) {
    return;
  }
  const CAABox base = CalculateShadowBaseBounds(mgr);
  mBaseBounds = base;
  if (base.Invalid()) {
    return;
  }
  const CAABox cast = CalculateShadowCastBounds(base);
  mCastBounds = cast;
  const SLdrSimpleShadow& properties = Properties< SLdrSimpleShadow >();
  mDrawBounds = mCastBounds.MakePaddedAABox(
      CVector3f((properties.x5c_ - properties.x54_) * 0.5f, 0.f, (properties.x58_ - properties.x50_) * 0.5f));
  if (Properties< SLdrSimpleShadow >().x74_ || !NEntityUtils::IsBoxOnScreen(mgr, mDrawBounds)) {
    return;
  }

  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(world, cast, mCollisionIgnoreId, CShadowReceiverFilter(), nearList);
  if (nearList.empty()) {
    return;
  }

  // From the middle and from both sides of it the first floor below is looked for.
  const float width = cast.GetMaxPoint().GetX() - cast.GetMinPoint().GetX();
  const float height = cast.GetMaxPoint().GetY() - cast.GetMinPoint().GetY();
  const CVector3f offsets[3] = {CVector3f::skZeroVector, CVector3f(width * 0.5f, 0.f, 0.f),
                                CVector3f(width * -0.5f, 0.f, 0.f)};
  const CUnitVector3f down(0.f, -1.f, 0.f);
  const CVector3f top(width * 0.5f + cast.GetMinPoint().GetX(), cast.GetMaxPoint().GetY(),
                      cast.GetMinPoint().GetZ() + (cast.GetMaxPoint().GetZ() - cast.GetMinPoint().GetZ()) * 0.5f);
  NPhysicsCollision::SRayResult result;
  CVector3f position = CVector3f::skZeroVector;
  CTransform4f xf = CTransform4f::skIdentity;
  int hit = 0;
  for (; hit < 3; ++hit) {
    const CFixedLengthRay ray(top + offsets[hit], down, height);
    if (NPhysicsCollision::RayIntersection(world, nearList, ray, CPassAllCollisionFilter(), result) ==
        NCollisionRayCast::kRR_Miss) {
      continue;
    }
    world.GetPhysicsObjectById(result.mObjectId); // the game does nothing with it
    if (!(__builtin_fabsf(result.mNormal.GetY()) >= skFloorNormal)) {
      continue;
    }
    const CPlane plane(AsUnitVector(result.mNormal),
                       CVector3f::Dot(ray.GetDirection() * result.mDistance + ray.GetStart(), result.mNormal));
    CTransform4f hitXf = CTransform4f::skIdentity;
    if (CalculateShadowDrawTransform(mDrawBounds, plane, hitXf)) {
      xf = hitXf;
      position = xf.GetTranslation();
      break;
    }
  }
  if (hit == 3) {
    return;
  }

  const CUnitVector3f normal(xf.GetColumn(2));
  const float below = result.mDistance - (base.GetMaxPoint().GetY() - base.GetMinPoint().GetY());
  const float distance = below >= 0.f ? below : 0.f;
  const float opacityFactor = SLightDistanceAttenuation::ComputeAttenuationForDistance(mOpacityAttenuation, distance);
  if (opacityFactor <= 0.f) {
    return;
  }
  const float opacity = Lerp(0.f, Properties< SLdrSimpleShadow >().x48_, opacityFactor);
  if (opacity <= 0.f) {
    return;
  }
  const float scaleFactor = SLightDistanceAttenuation::ComputeAttenuationForDistance(mSizeScaleAttenuation, distance);
  const float scale = Lerp(Properties< SLdrSimpleShadow >().x64_, 1.f, scaleFactor);
  if (scale <= 0.f) {
    return;
  }

  CAABox search = COBBox(xf, CVector3f(scale, scale, 0.f))
                      .CalculateAABox()
                      .MakePaddedAABox(CVector3f(0.f, Properties< SLdrSimpleShadow >().x60_, 0.f));
  const float side = offsets[hit].GetX();
  const float front = offsets[hit].GetZ();
  if (side > 0.f || front > 0.f) {
    const CAABox part(CVector3f(side > 0.f ? position.GetX() : search.GetMinPoint().GetX(), search.GetMinPoint().GetY(),
                                front > 0.f ? position.GetZ() : search.GetMinPoint().GetZ()),
                      CVector3f(side < 0.f ? position.GetX() : search.GetMaxPoint().GetX(), search.GetMaxPoint().GetY(),
                                front < 0.f ? position.GetZ() : search.GetMaxPoint().GetZ()));
    search = search.GetBooleanIntersection(part);
  }

  CCollisionInfoList list;
  if (!NPhysicsCollision::GetCollision(world, search, nearList, CShadowFloorFilter(), list)) {
    return;
  }
  mPlanes.clear();
  if (Properties< SLdrSimpleShadow >().x6c_ <= 1) {
    const CPlane plane(normal, CVector3f::Dot(normal, position));
    CAABox bounds = CAABox::skInvertedBox;
    for (int i = 0; i < list.GetPointCount(); ++i) {
      const CVector3f& point = list.GetPoint(i);
      if (!(__builtin_fabsf(plane.GetHeight(point)) > Properties< SLdrSimpleShadow >().x60_)) {
        bounds.AccumulateBounds(point);
      }
    }
    mPlanes.push_back(SBoundedShadowPlane(plane, bounds, 0.f));
  } else {
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      const CCollisionContact& contact = impact.GetOtherContact(kInvalidUniqueId);
      const int count = contact.GetPointCount();
      if (contact.GetType() != CCollisionContact::kCT_Face || count < 1 ||
          __builtin_fabsf(contact.GetNormal().GetY()) < skFloorNormal) {
        continue;
      }
      CAABox bounds = CAABox::skInvertedBox;
      for (int i = 0; i < count; ++i) {
        bounds.AccumulateBounds(contact.GetContactPoint(list, i));
      }
      if (bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX() <= 0.f ||
          bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ() <= 0.f) {
        continue;
      }
      const CPlane plane(contact.GetNormal(),
                         CVector3f::Dot(contact.GetCollisionPoint(list), contact.GetNormal()));
      rstl::vector< SBoundedShadowPlane >::iterator same =
          rstl::find_if(mPlanes.begin(), mPlanes.end(), SComparePlaneCloseEnough(plane, skSamePlane));
      if (same == mPlanes.end()) {
        const SBoundedShadowPlane item(plane, bounds, bounds.DistanceSquaredToPoint(position));
        rstl::reserve_more(mPlanes, 1);
        mPlanes.push_back(item);
      } else {
        same->mBounds.AccumulateBounds(bounds.GetMinPoint());
        same->mBounds.AccumulateBounds(bounds.GetMaxPoint());
        same->mDistanceSquared = same->mBounds.DistanceSquaredToPoint(position);
      }
    }
    if (mPlanes.size() > mSceneNodes.size()) {
      rstl::sort(mPlanes.begin(), mPlanes.end(), SComparePlaneDistanceSquared());
    }
  }

  if (scale != 1.f) {
    const CVector3f center = mDrawBounds.GetCenterPoint();
    const CVector3f size = mDrawBounds.GetMaxPoint() - mDrawBounds.GetMinPoint();
    const CVector3f half(scale * size.GetX() * 0.5f, 0.f, scale * size.GetZ() * 0.5f);
    mDrawBounds = CAABox(center - half, center + half);
  }
  const int count = mPlanes.size() < mSceneNodes.size() ? mPlanes.size() : mSceneNodes.size();
  for (int i = 0; i < count; ++i) {
    const SBoundedShadowPlane& plane = mPlanes[i];
    const rstl::ncrc_ptr< CSimpleShadowSceneNodeProxy >& node = mSceneNodes[i];
    CTransform4f nodeXf = CTransform4f::skIdentity;
    if (!CalculateShadowDrawTransform(mDrawBounds, plane.mPlane, nodeXf)) {
      continue;
    }
    nodeXf.Set(1, 3, Properties< SLdrSimpleShadow >().x70_ + nodeXf.Get(1, 3));
    node->SetActive(true);
    node->SetOpacity(opacity);
    node->SetVertexClipBounds(CalculateShadowDrawClipData(mDrawBounds, plane.mBounds));
    node->SetTransform(nodeXf);
  }
}

CSimpleShadowGOC::~CSimpleShadowGOC() {}

void CSimpleShadowGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  OnLoad(mgr);
}

void CSimpleShadowGOC::OnLoad(CStateManager& mgr) {
  FindCollisionIgnoreId(mgr);
  FindHelpfulGOC(mgr);
  LoadShadowAttenuation();
  RebuildRenderNode(mgr);
}

void CSimpleShadowGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterPhysics().Connect(mPostMovePhysicsSlot);
  mPostMovePhysicsSlot.SetActive(IsReallyActive());
}

void CSimpleShadowGOC::SetFunctorsActive(CStateManager& mgr, bool active) {
  EntityGOC()->GetArea()->AfterPhysics().Connect(mPostMovePhysicsSlot);
  mPostMovePhysicsSlot.SetActive(active);
}

void CSimpleShadowGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  SetFunctorsActive(mgr, active);
  if (!active) {
    for (const rstl::ncrc_ptr< CSimpleShadowSceneNodeProxy >& node : mSceneNodes) {
      node->SetActive(false);
    }
  }
}

void CSimpleShadowGOC::DisconnectFunctors() { mPostMovePhysicsSlot.Disconnect(); }

const rstl::ncrc_ptr< CSimpleShadowSceneNodeProxy > CSimpleShadowGOC::GetSimpleShadowNodeProxy() const {
  return mSceneNodes.empty() ? rstl::ncrc_ptr< CSimpleShadowSceneNodeProxy >() : mSceneNodes.front();
}

const CAABox& CSimpleShadowGOC::GetShadowBaseBounds() const { return mBaseBounds; }

const CAABox& CSimpleShadowGOC::GetShadowCastBounds() const { return mCastBounds; }

const CAABox& CSimpleShadowGOC::GetShadowDrawBounds() const { return mDrawBounds; }

float CSimpleShadowGOC::GetOpacityMax() const { return Properties< SLdrSimpleShadow >().x48_; }

const SLightDistanceAttenuation& CSimpleShadowGOC::GetOpacityAttenuation() const { return mOpacityAttenuation; }

float CSimpleShadowGOC::GetSizeScaleMin() const { return Properties< SLdrSimpleShadow >().x64_; }

const SLightDistanceAttenuation& CSimpleShadowGOC::GetSizeScaleAttenuation() const { return mSizeScaleAttenuation; }

float CSimpleShadowGOC::GetDepthBias() const { return AsReal(Properties< SLdrSimpleShadow >().x68_); }

bool CSimpleShadowGOC::ShouldRender() const {
  if (!IsReallyActive()) {
    return false;
  }
  if (!mRenderComponents.empty() && !AnyActive(mRenderComponents)) {
    return false;
  }
  return mShownByAnimation;
}

CAABox CSimpleShadowGOC::CalculateShadowBaseBounds(const CStateManager& mgr) {
  const CAABox touch = CalculateTouchBounds(mgr);
  CVector3f center = touch.GetCenterPoint();
  const float width = touch.GetMaxPoint().GetX() - touch.GetMinPoint().GetX();
  const float depth = touch.GetMaxPoint().GetZ() - touch.GetMinPoint().GetZ();
  center.SetY(touch.GetMinPoint().GetY());
  if (mCharacter != nullptr && mCenterNode != -1) {
    mCharacter->BuildPose();
    center = mCharacter->GetOffset(mCenterNode);
  }
  const float halfWidth = width * 0.5f;
  const float halfDepth = depth * 0.5f;
  return CAABox(CVector3f(center.GetX() - halfWidth, center.GetY(), center.GetZ() - halfDepth),
                CVector3f(center.GetX() + halfWidth, center.GetY() + Properties< SLdrSimpleShadow >().x4c_,
                          center.GetZ() + halfDepth));
}

CAABox CSimpleShadowGOC::CalculateShadowCastBounds(const CAABox& base) const {
  const CVector3f center = base.GetCenterPoint();
  const SLdrSimpleShadow& properties = Properties< SLdrSimpleShadow >();
  const float halfWidth = (base.GetMaxPoint().GetX() - base.GetMinPoint().GetX()) * 0.5f * properties.x54_;
  const float halfDepth = (base.GetMaxPoint().GetZ() - base.GetMinPoint().GetZ()) * 0.5f * properties.x50_;
  const float distance = CMath::FastMin(properties.x30_.x8_, properties.x3c_.x8_);
  return CAABox(
      CVector3f(center.GetX() - halfWidth, base.GetMinPoint().GetY() - distance, center.GetZ() - halfDepth),
      CVector3f(center.GetX() + halfWidth, base.GetMaxPoint().GetY(), center.GetZ() + halfDepth));
}

bool CSimpleShadowGOC::CalculateShadowDrawTransform(const CAABox& draw, const CPlane& plane, CTransform4f& xf) const {
  const CUnitVector3f down(0.f, -1.f, 0.f);
  if (__builtin_fabsf(CVector3f::Dot(plane.GetNormal(), down)) < skParallel) {
    return false;
  }
  const CVector3f& min = draw.GetMinPoint();
  const CVector3f& max = draw.GetMaxPoint();
  const float middleX = min.GetX() + (max.GetX() - min.GetX()) * 0.5f;
  const float middleZ = min.GetZ() + (max.GetZ() - min.GetZ()) * 0.5f;
  const CVector3f middle(middleX, max.GetY(), middleZ);
  const CVector3f front(middleX, max.GetY(), max.GetZ());
  const CVector3f side(max.GetX(), max.GetY(), middleZ);
  const float middleDistance = plane.ClipLine(middle, down);
  const float frontDistance = plane.ClipLine(front, down);
  const float sideDistance = plane.ClipLine(side, down);
  const CVector3f origin = down * middleDistance + middle;
  xf = CTransform4f::FromColumns((down * frontDistance + front) - origin, (down * sideDistance + side) - origin,
                                 plane.GetNormal(), origin);
  return true;
}

CVector4f CSimpleShadowGOC::CalculateShadowDrawClipData(const CAABox& draw, const CAABox& bounds) {
  const float halfWidth = (draw.GetMaxPoint().GetX() - draw.GetMinPoint().GetX()) * 0.5f;
  const float halfDepth = (draw.GetMaxPoint().GetZ() - draw.GetMinPoint().GetZ()) * 0.5f;
  const float middleX = draw.GetMinPoint().GetX() + halfWidth;
  const float middleZ = draw.GetMinPoint().GetZ() + halfDepth;
  return CVector4f((bounds.GetMinPoint().GetZ() - middleZ) / halfDepth, (bounds.GetMinPoint().GetX() - middleX) / halfWidth,
                   (bounds.GetMaxPoint().GetZ() - middleZ) / halfDepth, (bounds.GetMaxPoint().GetX() - middleX) / halfWidth);
}

void CSimpleShadowGOC::FindCollisionIgnoreId(CStateManager& mgr) {
  mCollisionIgnoreId = kInvalidPhysicsObjectId;
  const TUniqueId id =
      EntityGOC()->GetFirstComponentByInterfaceType(mgr.ObjectManager(), EComponentInterfaceType(0xfbbdacd));
  const CActorCollisionGOC* const collision =
      CActorCollisionGOC::CastToConstPtr(mgr.ObjectManager().ComponentById(id));
  if (collision == nullptr) {
    return;
  }
  const CPhysicsObject* const object = collision->CActorCollisionGOC::GetPhysicsObject(mgr);
  if (object != nullptr) {
    mCollisionIgnoreId = object->GetId();
  }
}

void CSimpleShadowGOC::FindHelpfulGOC(CStateManager& mgr) {
  mRenderComponents.clear();
  mRenderMethods.clear();
  mTouchables.clear();
  mCharacter = nullptr;
  mCenterNode = -1;
  CEntityGOC& entity = *EntityGOC();
  CGetAllComponentsByInterfaceTypeVisitor< CRenderGOC > renderVisitor(mRenderComponents);
  entity.VisitComponentsByInterfaceType(mgr, EComponentInterfaceType(0xdf31ec16), renderVisitor);
  if (entity.HasRenderMethod()) {
    CGetAllRenderMethodsVisitor methodVisitor(mRenderMethods);
    entity.VisitRenderMethodsNc(mgr, methodVisitor);
  }
  CGetAllComponentsByInterfaceTypeVisitor< ITouchableGOC > touchableVisitor(mTouchables);
  entity.VisitComponentsByInterfaceType(mgr, EComponentInterfaceType(0x3f069be4), touchableVisitor);
  if (mCharacter == nullptr) {
    for (IRenderMethod* const method : mRenderMethods) {
      CChar* const character = method->Character();
      if (character != nullptr) {
        mCharacter = character;
        break;
      }
    }
  }
  if (mCharacter == nullptr) {
    for (CRenderGOC* const component : mRenderComponents) {
      CChar* const character = component->Character();
      if (character != nullptr) {
        mCharacter = character;
        break;
      }
    }
  }
  if (mCharacter != nullptr) {
    mCenterNode = mCharacter->GetNodeId(Properties< SLdrSimpleShadow >().x18_, NAnim::kAS_Any);
  }
}

void CSimpleShadowGOC::LoadShadowAttenuation() {
  mOpacityAttenuation = AttenuationOf(Properties< SLdrSimpleShadow >().x30_);
  mSizeScaleAttenuation = AttenuationOf(Properties< SLdrSimpleShadow >().x3c_);
}

void CSimpleShadowGOC::RebuildRenderNode(const CStateManager& mgr) {
  mPlanes.clear();
  mPlanes.reserve(ulong(Properties< SLdrSimpleShadow >().x6c_));
  mSceneNodes.clear();
  mSceneNodes.reserve(ulong(Properties< SLdrSimpleShadow >().x6c_));
  if (Properties< SLdrSimpleShadow >().x8_ == CObjectId::Invalid()) {
    return;
  }
  const CSimpleShadowSceneNodeCreateData data(CRenderSceneNodeCreateData(""), *gpResourceStore,
                                              Properties< SLdrSimpleShadow >().x8_, EntityGOC()->GetAreaAssetId(),
                                              GetDepthBias());
  for (int i = 0; i < Properties< SLdrSimpleShadow >().x6c_; ++i) {
    mSceneNodes.push_back(NSceneNodeProxy::make_scene_node_proxy_ptr(CSimpleShadowSceneNodeProxy::Build(
        NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::kRTS_World), data, CTransform4f::skIdentity, false)));
  }
}

CAABox CSimpleShadowGOC::CalculateTouchBounds(const CStateManager& mgr) const {
  if (!mTouchables.empty()) {
    CAABox bounds = CAABox::skInvertedBox;
    for (const ITouchableGOC* const touchable : mTouchables) {
      if (mgr.TouchManager()->GetSimpleShadowTags().AnyMatchingSetBits(touchable->GetSelfTouchTags())) {
        const CAABox touch = touchable->GetTouchBounds(mgr);
        bounds.AccumulateBounds(touch.GetMinPoint());
        bounds.AccumulateBounds(touch.GetMaxPoint());
      }
    }
    if (bounds.GetVolume() > 0.f) {
      return bounds;
    }
  }
  const CVector3f& position = EntityGOC()->Placement().mTranslation;
  return CAABox(CVector3f(position.GetX() - 0.5f, position.GetY(), position.GetZ() - 0.5f),
                CVector3f(position.GetX() + 0.5f, position.GetY() + 1.f, position.GetZ() + 0.5f));
}

void CSimpleShadowGOC::DoUserAnimEvent(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (notify.GetType() == 10) {
    mShownByAnimation = notify.GetValue() == 2;
  }
}

COMPONENT_CONSTRUCT(CSimpleShadowGOC)
COMPONENT_SIZE(CSimpleShadowGOC)
