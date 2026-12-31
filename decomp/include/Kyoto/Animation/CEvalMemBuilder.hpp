#pragma once

#include "Kyoto/Animation/CEvalId.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEvalDataContext;
class CEvalDataHandle;
class CInputStream;
class COutputStream;
class CQuaternion;
class CVector3f;

namespace NEval {
class CEvalMemBuilder;

// Where the parts of a character's shapes are in the data, in words. mScale is a function that
// scales the shape. The names of the members are guesses.
struct CEvalSpherePrimData {
  int mNode;
  int mRadius;
  int mCenter;
  int mScale;
};
struct CEvalAABoxPrimData {
  int mNode;
  int mCenter;
  int mMin;
  int mMax;
  int mScale;
};
struct CEvalOBBoxTransformData {
  int mNode;
  int mTranslation;
  int mRotation; // -1: none
};
struct CEvalOBBoxData {
  CEvalId mTransform;
  int mExtents;
  int mScale;
};
struct CEvalCapsuleTransformData {
  int mNode;
  int mTranslation; // -1: none
  int mRotation;    // -1: none
};
struct CEvalCapsulePrimData {
  CEvalId mTransform;
  int mStart;
  int mEnd;
  int mRadius;
  int mScale;
};
struct CEvalCylinderTransformData {
  int mNode;
  int mTranslation; // -1: none
  int mRotation;    // -1: none
};
struct CEvalCylinderPrimData {
  CEvalId mTransform;
  int mStart;
  int mEnd;
  int mRadius;
  int mScale;
};

// The time of something that repeats, as frames.
struct CEvalTimeContext {
  int PutTo(CEvalMemBuilder& to) const;

  double mTime;
  double mRate;
  double mDuration;
  double mDurationInv;
  float mPhaseTime; // the time since the last repeat
  int mLoops;
};
CHECK_SIZEOF(CEvalTimeContext, 0x28);

// A number out of a list, chosen by a time.
struct CEvalSampleReal {
  int PutTo(CEvalMemBuilder& to) const;

  int mOut;
  CEvalId mTime; // the place of a CEvalTimeContext
  int x8_;
  CEvalId mHandle;
};

// The parts of a CTransform4f::TextureTransform2x4.
struct CEvalAnimUv {
  int PutTo(CEvalMemBuilder& to) const;

  CEvalId mOffsetU;
  CEvalId mOffsetV;
  CEvalId mScaleU;
  CEvalId mScaleV;
  CEvalId mRotation;
};

// Puts the data of evaluated values together. Behind the data comes a map with the size of each
// part, from the back to the front, so that other machines can turn the bytes around.
class CEvalMemBuilder {
public:
  enum ESize { kS_8, kS_4, kS_2, kS_1 }; // guess

  CEvalMemBuilder();
  ~CEvalMemBuilder();

  // These give the place of what was added, in words.
  int Add(float value);
  int Add(double value);
  int Add(int value);
  int Add(const CEvalId& value);
  int Add(const CVector3f& value);
  int Add(const CQuaternion& value);
  int Add(const CEvalSpherePrimData& value);
  int Add(const CEvalAABoxPrimData& value);
  int Add(const CEvalOBBoxTransformData& value);
  int Add(const CEvalOBBoxData& value);
  int Add(const CEvalCapsuleTransformData& value);
  int Add(const CEvalCapsulePrimData& value);
  int Add(const CEvalCylinderTransformData& value);
  int Add(const CEvalCylinderPrimData& value);
  int AddHandle(CEvalDataHandle* handle);

  int GetIdx() const;
  void ReserveBack(int count); // for so many words
  CEvalDataContext* Build() const;
  int GetCompleteDataSize() const;
  void CompleteData(uchar* to, int size) const;

  static int SerializeMapSize(int count);
  static void SerializeInData(CInputStream& in, uchar* to, int size);
  static void SerializeOutData(COutputStream& out, const uchar* data, int size);

private:
  void GenSerializeMap(uchar* to, int size) const;
  template < typename T >
  inline void AddBytes(const T& value, ESize size);

  rstl::vector< uchar > mData;
  rstl::vector< uchar > mSizes;
  rstl::vector< CEvalDataHandle* > mHandles;
  int x30_;
};
CHECK_SIZEOF(CEvalMemBuilder, 0x38);

} // namespace NEval
