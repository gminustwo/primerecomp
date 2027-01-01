#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CCollisionInfoList;
class CEdge;

// For the normals below when a vector has length one already: converted, it would be normalized again. A guess.
inline const CUnitVector3f& AsUnitVector(const CVector3f& v) { return static_cast< const CUnitVector3f& >(v); }

// Where an impact touches one of its two surfaces: a range of the list's points.
class CCollisionContact {
public:
  // What the points are, a face's in its middle; all the names here are guesses.
  enum EContactType { kCT_Face, kCT_Point, kCT_Edge };

  inline CCollisionContact(EContactType type, int firstPoint, int lastPoint, const CUnitVector3f& normal, float depth,
                           float x18, const CCollisionMaterial& material, const CCollidableObject& object)
  : mType(type)
  , mFirstPoint(firstPoint)
  , mLastPoint(lastPoint)
  , mNormal(normal)
  , mDepth(depth)
  , x18_(x18)
  , mMaterial(material)
  , mPhysicsObjectId(object.GetPhysicsObjectId())
  , mScriptObjectId(object.GetScriptObjectId())
  , x44_(false) {}
  inline CCollisionContact(EContactType type, int point, const CUnitVector3f& normal, float depth, float x18,
                           const CCollisionMaterial& material, const CCollidableObject& object)
  : CCollisionContact(type, point, point, normal, depth, x18, material, object) {}
  inline CCollisionContact(EContactType type, int firstPoint, int lastPoint, const CUnitVector3f& normal, float depth,
                           const CCollidableObject& object)
  : CCollisionContact(type, firstPoint, lastPoint, normal, depth, depth, object.GetMaterial(), object) {}
  inline CCollisionContact(EContactType type, int point, const CUnitVector3f& normal, float depth,
                           const CCollidableObject& object)
  : CCollisionContact(type, point, point, normal, depth, depth, object.GetMaterial(), object) {}
  // The other contact with points of another list, without its x38_.
  inline CCollisionContact(const CCollisionContact& other, int firstPoint, int lastPoint)
  : mType(other.mType)
  , mFirstPoint(firstPoint)
  , mLastPoint(lastPoint)
  , mNormal(other.mNormal)
  , mDepth(other.mDepth)
  , x18_(other.x18_)
  , mMaterial(other.mMaterial)
  , mPhysicsObjectId(other.mPhysicsObjectId)
  , mScriptObjectId(other.mScriptObjectId)
  , x44_(false) {}

  const CVector3f& GetCollisionPoint(const CCollisionInfoList& list) const;
  const CVector3f& GetContactPoint(const CCollisionInfoList& list, int i) const;
  CAABox GetCollisionArea(const CCollisionInfoList& list) const;
  CEdge GetCollisionEdge(const CCollisionInfoList& list) const;

  // The game inlines these; the names are guesses.
  inline EContactType GetType() const { return mType; }
  inline const CUnitVector3f& GetNormal() const { return mNormal; }
  inline float GetDepth() const { return mDepth; }
  inline int GetPointCount() const { return mLastPoint - mFirstPoint + 1; }
  inline const CCollisionMaterial& GetMaterial() const { return mMaterial; }
  inline TPhysicsObjectId GetPhysicsObjectId() const { return mPhysicsObjectId; }
  inline TUniqueId GetScriptObjectId() const { return mScriptObjectId; }
  inline bool HasX38() const { return x44_; }
  inline const CVector3f& GetX38() const { return x38_; }
  inline void SetX38(const CVector3f& v) {
    x38_ = v;
    x44_ = true;
  }

private:
  EContactType mType;
  short mFirstPoint;
  short mLastPoint;
  CUnitVector3f mNormal; // away from the other surface
  float mDepth;      // guess; both the same where two boxes meet
  float x18_;
  CCollisionMaterial mMaterial;
  TPhysicsObjectId mPhysicsObjectId;
  TUniqueId mScriptObjectId;
  // Not an optional_object: the game copies impacts byte for byte.
  CVector3f x38_;
  bool x44_; // guess: there is an x38_
};
CHECK_SIZEOF(CCollisionContact, 0x48);

class CCollisionImpact {
public:
  inline CCollisionImpact(const CCollisionContact& first, const CCollisionContact& second)
  : mFirst(first), mSecond(second) {}
  // Written only when there is one, here and not in the contact: the game leaves its place alone otherwise.
  inline CCollisionImpact(const CCollisionContact& first, const CCollisionContact& second,
                          const rstl::optional_object< CVector3f >& secondX38)
  : mFirst(first), mSecond(second) {
    if (secondX38.valid()) {
      mSecond.SetX38(*secondX38);
    }
  }

  // The game inlines these; the names are guesses.
  inline const CCollisionContact& GetFirst() const { return mFirst; }
  inline const CCollisionContact& GetSecond() const { return mSecond; }
  inline const CCollisionContact& GetContact(TUniqueId id) const {
    return mFirst.GetScriptObjectId() == id ? mFirst : mSecond;
  }
  inline const CCollisionContact& GetOtherContact(TUniqueId id) const {
    return mFirst.GetScriptObjectId() == id ? mSecond : mFirst;
  }
  inline const CCollisionContact& GetContact(TPhysicsObjectId id) const {
    return mFirst.GetPhysicsObjectId() == id ? mFirst : mSecond;
  }
  inline const CCollisionContact& GetOtherContact(TPhysicsObjectId id) const {
    return mFirst.GetPhysicsObjectId() == id ? mSecond : mFirst;
  }

private:
  CCollisionContact mFirst;
  CCollisionContact mSecond;
};
CHECK_SIZEOF(CCollisionImpact, 0x90);

// One collision: a range of the list's impacts, both -1 when there are none.
class CCollisionInfo {
public:
  CCollisionInfo();
  void AddImpact(int impact);
  const CCollisionImpact& GetImpact(const CCollisionInfoList& list, int i) const;
  void Clear();

  inline int GetImpactCount() const {
    return mFirstImpact == -1 ? 0 : mLastImpact - mFirstImpact + 1;
  }

private:
  int mFirstImpact;
  int mLastImpact;
};
CHECK_SIZEOF(CCollisionInfo, 0x8);

class CCollisionInfoList {
public:
  inline CCollisionInfoList() : mPhysicsObjectId(kInvalidPhysicsObjectId) {}
  CCollisionInfoList(const CCollisionInfoList& other);
  CCollisionInfoList& operator=(const CCollisionInfoList& other);

  int AddCollisionPointToPool(const CVector3f& point);
  int AddCollisionImpactToPool(const CCollisionImpact& impact);
  void AddCollisionInfo(const CCollisionInfo& info);

  typedef rstl::growable_reserved_vector< CCollisionInfo, 8 > infos;
  typedef rstl::growable_reserved_vector< CCollisionImpact, 20 > impacts;

  // The game inlines this; the name is a guess.
  inline void Clear() {
    mInfos.clear();
    mImpacts.clear();
    mPoints.clear();
  }

  inline int GetCount() const { return mInfos.size(); }
  inline const infos& GetInfos() const { return mInfos; }
  inline const impacts& GetImpacts() const { return mImpacts; }
  inline const CCollisionInfo& GetInfo(int i) const { return mInfos[i]; }
  inline const CCollisionImpact& GetImpact(int i) const { return mImpacts[i]; }
  inline const CVector3f& GetPoint(int i) const { return mPoints[i]; }
  inline int GetPointCount() const { return mPoints.size(); }
  inline TPhysicsObjectId GetPhysicsObjectId() const { return mPhysicsObjectId; }
  inline void SetPhysicsObjectId(const TPhysicsObjectId& id) { mPhysicsObjectId = id; }
  inline void MovePoints(const CVector3f& offset) {
    for (CVector3f& point : mPoints) {
      point += offset;
    }
  }

private:
  infos mInfos;
  impacts mImpacts;
  rstl::growable_reserved_vector< CVector3f, 64 > mPoints;
  TPhysicsObjectId mPhysicsObjectId;
};
CHECK_SIZEOF(CCollisionInfoList, 0xf00);
