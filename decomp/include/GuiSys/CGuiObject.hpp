#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "types.h"

// One with a place in the frame. O is the object, P its parent and W the world.
class CGuiObject {
public:
  CGuiObject();
  virtual ~CGuiObject();
  virtual void Update(float dt);

  void MoveInFrame(const CVector3f& offset);
  CVector3f RotateTranslateO2P(const CVector3f& vec) const;
  void RecalculateTransforms();
  CVector3f GetWorldPosition() const;
  CVector3f GetLocalPosition() const;
  void SetLocalPosition(const CVector3f& pos);
  void RotateReset();
  CVector3f RotateO2P(const CVector3f& vec) const;
  CVector3f RotateTranslateW2O(const CVector3f& vec) const;
  void MultiplyO2P(const CTransform4f& xf);
  void SetO2WTransform(const CTransform4f& xf);
  void AddChildObject(CGuiObject* child, bool makeWorldLocal, bool atEnd);
  // Null when it isn't a child of this one.
  CGuiObject* RemoveChildObject(CGuiObject* child, bool makeLocalWorld);
  bool IsTransformValid() const;

  inline const CTransform4f& GetWorldTransform() const { return mWorldXf; }
  inline const CTransform4f& GetO2PTransform() const { return mLocalXf; }
  inline void SetO2PTransform(const CTransform4f& xf) {
    mLocalXf = xf;
    RecalculateTransforms();
  }

  inline CGuiObject* GetParent() const { return mParent; }
  inline CGuiObject* ChildObject() const { return mChild; }
  inline CGuiObject* NextSibling() const { return mNextSibling; }

private:
  CTransform4f mLocalXf;
  CTransform4f mWorldXf;
  CGuiObject* mParent;
  CGuiObject* mChild;
  CGuiObject* mNextSibling;
  bool mTransformValid : 1; // false when it is flattened to nothing
};
CHECK_SIZEOF(CGuiObject, 0x88);
