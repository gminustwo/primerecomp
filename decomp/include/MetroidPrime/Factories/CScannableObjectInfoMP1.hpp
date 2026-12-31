#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CInputStream;
class CObjectTag;
class IObj;
class IObjectStore;

// What scanning something shows: a text and up to four pictures that appear along the way.
class CScannableObjectInfoMP1 {
public:
  enum EPanelType {
    kPT_Invalid = -1,
    kPT_0,
    kPT_1,
    kPT_2,
    kPT_3,
    kPT_01,
    kPT_12,
    kPT_23,
    kPT_012,
    kPT_123,
    kPT_0123,
    kPT_4,
    kPT_5,
    kPT_6,
    kPT_7,
    kPT_45,
    kPT_56,
    kPT_67,
    kPT_456,
    kPT_567,
    kPT_4567
  };

  // What kind of entry it makes in the log book. The values' names are guesses.
  enum EDownloadType {
    kDT_None,
    kDT_SpacePirate,
    kDT_ChozoLore,
    kDT_Creatures,
    kDT_Gameplay,
    kDT_Artifacts
  };

  struct SBucket {
    SBucket();
    SBucket(CInputStream& in);

    inline const CObjectId& GetTextureId() const { return mTexture; }
    inline float GetAppearanceRange() const { return mAppearanceRange; }
    inline EPanelType GetImagePosition() const { return mImagePos; }
    inline const CVector2i& GetImageSize() const { return mSize; }
    inline float GetImageInterval() const { return mInterval; }
    inline float GetImageFadeDuration() const { return mFadeDuration; }

    CObjectId mTexture;
    float mAppearanceRange; // of the whole time in the file, seconds once loaded
    EPanelType mImagePos;
    CVector2i mSize;
    float mInterval;
    float mFadeDuration;
  };

  CScannableObjectInfoMP1(CInputStream& in, CObjectId id);

  static const char* GetPanelWidgetName(EPanelType type);
  void LoadVersionGreaterThan0(CInputStream& in);

  inline const CObjectId& GetScannableObjectId() const { return mScannableObjectId; }
  inline uint GetStringTableId() const { return mStringId; }
  inline float GetTotalDownloadTime() const { return mTotalDownloadTime; }
  inline int GetCategory() const { return mCategory; }
  inline bool IsImportant() const { return mImportant; }
  inline const SBucket& GetBucket(int bucket) const { return mBuckets[bucket]; }

private:
  friend struct CScannableObjectInfoMP1Layout;

  CObjectId mScannableObjectId;
  uint mStringId; // the old game's number for it
  float mTotalDownloadTime;
  uint mCategory;
  bool mImportant;
  rstl::reserved_vector< SBucket, 4 > mBuckets;
};
CHECK_SIZEOF(CScannableObjectInfoMP1::SBucket, 0x28);
CHECK_SIZEOF(CScannableObjectInfoMP1, 0xc4);

struct CScannableObjectInfoMP1Layout {
  CHECK_OFFSETOF(CScannableObjectInfoMP1, mStringId, 0x10);
  CHECK_OFFSETOF(CScannableObjectInfoMP1, mTotalDownloadTime, 0x14);
  CHECK_OFFSETOF(CScannableObjectInfoMP1, mImportant, 0x1c);
  CHECK_OFFSETOF(CScannableObjectInfoMP1, mBuckets, 0x20);
};

const CFactoryFnReturn FLegacyScanVisorFactoryMP1(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                  IObjectStore* store);
