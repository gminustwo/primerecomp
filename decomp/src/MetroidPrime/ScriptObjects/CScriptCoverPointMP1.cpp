#include "MetroidPrime/ScriptObjects/CScriptCoverPointMP1.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CActorParametersMP1.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"

CScriptCoverPointMP1::CScriptCoverPointMP1(const CEntityInfoMP1& info, const CTransform4f& xf,
                                           uint flags, bool crouch, float horizontalAngle,
                                           float verticalAngle, float coverTime)
: CActorMP1(info, xf, CModelDataMP1(), CMaterialListMP1(kMT_NoStepLogic), CActorParametersMP1(),
            kInvalidUniqueId)
, mFlags(flags)
, mCosHorizontalAngle(__builtin_cosf(horizontalAngle * 0.008726646f))
, mSinVerticalAngle(__builtin_sinf(verticalAngle * 0.008726646f))
, mCoverTime(coverTime)
, mCrouch(crouch)
, mInUse(false)
, mOccupant(kInvalidUniqueId)
, mRetreating(kInvalidUniqueId)
, mTouchBounds(CAABox(xf.GetColumn(3), xf.GetColumn(3)))
, mTimeLeft(0.f) {}

void* CScriptCoverPointMP1::TypesMatch(int type) const {
  if (type == kTI_CScriptCoverPointMP1) {
    return const_cast< CScriptCoverPointMP1* >(this);
  }
  return CActorMP1::TypesMatch(type);
}

void CScriptCoverPointMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender,
                                           CStateManager& mgr) {
  CActorMP1::AcceptScriptMsg(msg, sender, mgr);
  if (msg == kSM_InitializedInArea) {
    for (auto it = GetConnectionList().begin(); it != GetConnectionList().end(); ++it) {
      if (IsMP1State(*it, kSS_Retreat, true)) {
        mRetreating = GameLogicMP1(mgr).GetIdForScript(it->GetTarget());
        break;
      }
    }
  }
}

uint CScriptCoverPointMP1::GetAttackDirection() const { return mFlags; }

bool CScriptCoverPointMP1::ShouldCrouch() const { return mCrouch; }

bool CScriptCoverPointMP1::ShouldStay() const { return (mFlags & 8) != 0; }

bool CScriptCoverPointMP1::ShouldWallHang() const { return (mFlags & 0x10) != 0; }

bool CScriptCoverPointMP1::ShouldLandHere() const { return (mFlags & 0x20) != 0; }

float CScriptCoverPointMP1::GetCosHorizontalAngle() const { return mCosHorizontalAngle; }

float CScriptCoverPointMP1::GetSinSqVerticalAngle() const {
  return mSinVerticalAngle * mSinVerticalAngle;
}

// Not a constant: the game fills the table below at the first call.
static inline CVector3f MakeSide(float x, float y, float z) { return CVector3f(x, y, z); }

// The pairs of a box's sides that meet in an edge, as places in skNormals below.
static const int skEdges[12][2] = {
    {0, 1}, {0, 2}, {0, 3}, {0, 4}, {2, 1}, {3, 2}, {4, 3}, {1, 4}, {5, 1}, {5, 2}, {5, 3}, {5, 4},
};

// Whether the box of the point behind this one is no cover: from `from`, looking at `to`, one of its outline's edges is
// inside the angle.
bool CScriptCoverPointMP1::Blown(const CVector3f& from, const CVector3f& to, float cosine, CStateManager& mgr) const {
  static const CVector3f skNormals[6] = {
      MakeSide(0.f, 1.f, 0.f),  MakeSide(1.f, 0.f, 0.f), MakeSide(0.f, 0.f, -1.f),
      MakeSide(-1.f, 0.f, 0.f), MakeSide(0.f, 0.f, 1.f), MakeSide(0.f, -1.f, 0.f),
  };
  const CEntityMP1* const entity = GameLogicMP1(mgr).GetObjectById(mRetreating);
  if (entity == nullptr) {
    return true;
  }
  const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(entity);
  if (actor == nullptr) {
    return true;
  }
  const CModelDataMP1* const model = actor->GetModelData();
  const CTransform4f& xf = actor->GetTransform();
  const CVector3f pos = xf.TransposeRotate(from - xf.GetTranslation());
  const CVector3f dir = actor->GetTransform().TransposeRotate(to - from);
  const CVector3f& extent = model->GetScale();
  bool facing[6];
  for (int i = 0; i < 6; ++i) {
    facing[i] = CVector3f::Dot(skNormals[i], CVector3f::ByElementMultiply(extent, skNormals[i]) - pos) > 0.f;
  }
  for (int i = 0; i < 12; ++i) {
    const int a = skEdges[i][0];
    const int b = skEdges[i][1];
    if (facing[a] != facing[b]) {
      const CVector3f edge = skNormals[a] + skNormals[b];
      const CVector3f toEdge = CVector3f::ByElementMultiply(edge, model->GetScale()) - pos;
      const CVector3f away = CVector3f::Cross(toEdge, CVector3f::Cross(toEdge, edge)).AsNormalized();
      if (CVector3f::Dot(dir, away) > -cosine) {
        return true;
      }
    }
  }
  return false;
}

bool CScriptCoverPointMP1::Blown(const CVector3f& pos) const {
  if (GetActive()) {
    if (ShouldWallHang()) {
      return false;
    }
    CVector3f dir = pos - GetTransform().GetTranslation();
    const float distance = dir.Magnitude();
    dir *= 1.f / distance;
    if (distance > 8.f) {
      CVector3f flat(dir.GetX(), 0.f, dir.GetZ());
      flat.Normalize();
      const CTransform4f& xf = GetTransform();
      CVector3f front(xf.GetColumn(2).GetX(), 0.f, xf.GetColumn(2).GetZ());
      front.Normalize();
      if (CVector3f::Dot(flat, front) > mCosHorizontalAngle &&
          dir.GetY() * dir.GetY() < mSinVerticalAngle * mSinVerticalAngle) {
        return false;
      }
    }
  }
  return true;
}

bool CScriptCoverPointMP1::GetInUse(TUniqueId id) const {
  if (mInUse || mTimeLeft > 0.f) {
    return true;
  }
  return mOccupant != kInvalidUniqueId && kInvalidUniqueId != id && mOccupant != id;
}

void CScriptCoverPointMP1::SetInUse(bool inUse) {
  mInUse = inUse;
  if (!inUse) {
    mTimeLeft = mCoverTime;
  }
}

void CScriptCoverPointMP1::Think(float dt, CStateManager&) {
  if (mTimeLeft > 0.f) {
    mTimeLeft -= dt;
  }
}

void CScriptCoverPointMP1::AddToRenderer(const CFrustumPlanes&, const CStateManager&) const {}

void CScriptCoverPointMP1::Render(const CStateManager&) const {}

rstl::optional_object< CAABox > CScriptCoverPointMP1::GetTouchBounds() const {
  return mTouchBounds;
}
