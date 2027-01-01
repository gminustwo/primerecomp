#include "GuiSys/CGuiObject.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"

CGuiObject::CGuiObject()
: mLocalXf(CTransform4f::skIdentity)
, mWorldXf(CTransform4f::skIdentity)
, mParent(nullptr)
, mChild(nullptr)
, mNextSibling(nullptr)
, mTransformValid(true) {}

CGuiObject::~CGuiObject() {
  delete mChild;
  mChild = nullptr;
  delete mNextSibling;
  mNextSibling = nullptr;
}

void CGuiObject::Update(float dt) {
  if (mChild != nullptr) {
    mChild->Update(dt);
  }
  if (mNextSibling != nullptr) {
    mNextSibling->Update(dt);
  }
}

void CGuiObject::MoveInFrame(const CVector3f& offset) {
  mLocalXf.SetTranslation(RotateTranslateO2P(offset));
  RecalculateTransforms();
}

CVector3f CGuiObject::RotateTranslateO2P(const CVector3f& vec) const { return mLocalXf * vec; }

void CGuiObject::RecalculateTransforms() {
  if (mParent != nullptr) {
    mWorldXf = mParent->mWorldXf * mLocalXf;
  } else {
    mWorldXf = mLocalXf;
  }
  if (mNextSibling != nullptr) {
    mNextSibling->RecalculateTransforms();
  }
  if (mChild != nullptr) {
    mChild->RecalculateTransforms();
  }
  mTransformValid = mWorldXf.IsInvertible();
}

CVector3f CGuiObject::GetWorldPosition() const { return mWorldXf.GetColumn(3); }

CVector3f CGuiObject::GetLocalPosition() const { return mLocalXf.GetColumn(3); }

void CGuiObject::SetLocalPosition(const CVector3f& pos) {
  mLocalXf.SetTranslation(pos);
  RecalculateTransforms();
}

void CGuiObject::RotateReset() {
  const CVector3f pos = mLocalXf.GetColumn(3);
  mLocalXf = CTransform4f::skIdentity;
  mLocalXf.SetTranslation(pos);
  RecalculateTransforms();
}

CVector3f CGuiObject::RotateO2P(const CVector3f& vec) const { return mLocalXf.Rotate(vec); }

CVector3f CGuiObject::RotateTranslateW2O(const CVector3f& vec) const {
  return mWorldXf.TransposeRotate(vec - mWorldXf.GetColumn(3));
}

void CGuiObject::MultiplyO2P(const CTransform4f& xf) {
  mLocalXf = xf * mLocalXf;
  RecalculateTransforms();
}

void CGuiObject::SetO2WTransform(const CTransform4f& xf) {
  mLocalXf = mParent->mWorldXf.GetQuickInverse() * xf;
  RecalculateTransforms();
}

void CGuiObject::AddChildObject(CGuiObject* child, bool makeWorldLocal, bool atEnd) {
  child->mParent = this;
  if (mChild == nullptr) {
    mChild = child;
  } else if (atEnd) {
    CGuiObject* cur = mChild;
    while (cur->mNextSibling != nullptr) {
      cur = cur->mNextSibling;
    }
    cur->mNextSibling = child;
  } else {
    child->mNextSibling = mChild;
    mChild = child;
  }

  if (makeWorldLocal) {
    const CVector3f pos = -mWorldXf.GetColumn(3);
    const float scaleX = mWorldXf.GetColumn(0).Magnitude();
    const float scaleY = mWorldXf.GetColumn(1).Magnitude();
    const float scaleZ = mWorldXf.GetColumn(2).Magnitude();
    const CMatrix3f toLocal(mWorldXf.GetColumn(0) * (1.f / scaleX),
                            mWorldXf.GetColumn(1) * (1.f / scaleY),
                            mWorldXf.GetColumn(2) * (1.f / scaleZ));
    const CVector3f localPos = toLocal * pos;
    const CTransform4f worldLocalXf(
        toLocal.Get(0, 0), toLocal.Get(0, 1), toLocal.Get(0, 2), localPos.GetX(),
        toLocal.Get(1, 0), toLocal.Get(1, 1), toLocal.Get(1, 2), localPos.GetY(),
        toLocal.Get(2, 0), toLocal.Get(2, 1), toLocal.Get(2, 2), localPos.GetZ());
    child->mLocalXf = worldLocalXf * child->mWorldXf;
  }

  RecalculateTransforms();
}

CGuiObject* CGuiObject::RemoveChildObject(CGuiObject* child, bool makeLocalWorld) {
  CGuiObject* previous = nullptr;
  for (CGuiObject* cur = mChild; cur != nullptr; cur = cur->mNextSibling) {
    if (cur == child) {
      if (previous == nullptr) {
        mChild = child->mNextSibling;
      } else {
        previous->mNextSibling = child->mNextSibling;
      }
      child->mNextSibling = nullptr;
      child->mParent = nullptr;
      if (makeLocalWorld) {
        child->mLocalXf = child->mWorldXf;
      }
      child->RecalculateTransforms();
      return child;
    }
    previous = cur;
  }
  return nullptr;
}

bool CGuiObject::IsTransformValid() const { return mTransformValid; }
