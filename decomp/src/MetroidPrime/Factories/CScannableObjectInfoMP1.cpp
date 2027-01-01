#include "MetroidPrime/Factories/CScannableObjectInfoMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "MetroidPrime/CTrilogyUtilMPT.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"

CHECK_SIZEOF(TObjOwnerDerivedFromIObj< CScannableObjectInfoMP1 >, 0x10);

static const char kBasePaneName[] = "imagepane_pane";
static const char* const kPaneSuffixes[] = {
    "0", "1", "2", "3", "01", "12", "23", "012", "123", "0123",
    "4", "5", "6", "7", "45", "56", "67", "456", "567", "4567",
};

const CFactoryFnReturn FLegacyScanVisorFactoryMP1(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                  IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(static_cast< IAllocator::EHint >(
      CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  CFormDescriptor form(in);
  in.SetEndian(CInputStream::kFEM_Big);
  CScannableObjectInfoMP1* info = NEW CScannableObjectInfoMP1(in, tag.GetId());
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CScannableObjectInfoMP1 >(info));
}

const char* CScannableObjectInfoMP1::GetPanelWidgetName(EPanelType type) {
  return CBasics::Stringize("%s%s", kBasePaneName, kPaneSuffixes[type]);
}

CScannableObjectInfoMP1::SBucket::SBucket(CInputStream& in)
: mTexture(CTrilogyUtilMPT::BuildObjectIdFromLegacyId(CTrilogyUtilMPT::kPG_MP1, in.ReadUint32(), 0))
, mAppearanceRange(in.Get< float >())
, mImagePos(static_cast< EPanelType >(in.ReadInt32()))
, mSize(in)
, mInterval(in.Get< float >())
, mFadeDuration(in.Get< float >()) {}

CScannableObjectInfoMP1::SBucket::SBucket()
: mTexture(gkInvalidAssetId)
, mAppearanceRange(0.f)
, mImagePos(kPT_0)
, mSize(0, 0)
, mInterval(0.f)
, mFadeDuration(0.f) {}

CScannableObjectInfoMP1::CScannableObjectInfoMP1(CInputStream& in, CObjectId id)
: mScannableObjectId(id), mStringId(0), mTotalDownloadTime(0.f), mCategory(0), mImportant(false) {
  in.ReadUint32();
  LoadVersionGreaterThan0(in);

  for (int i = 0; i < mBuckets.size(); ++i) {
    mBuckets[i].mAppearanceRange *= mTotalDownloadTime;
  }

  const float appearanceOffset = gpTweakGui->GetScanAppearanceDuration();
  for (int i = 0; i < mBuckets.size(); ++i) {
    if (mBuckets[i].GetImagePosition() == kPT_Invalid) {
      continue;
    }
    mTotalDownloadTime += appearanceOffset;
    for (int j = i; j < mBuckets.size(); ++j) {
      mBuckets[j].mAppearanceRange += appearanceOffset;
    }
  }

  // A pane shows one picture only.
  for (int i = 0; i < mBuckets.size() - 1; ++i) {
    const EPanelType& pos = mBuckets[i].mImagePos;
    for (int j = i + 1; j < mBuckets.size(); ++j) {
      SBucket& bucket = mBuckets[j];
      if (pos != kPT_Invalid && pos == bucket.mImagePos) {
        bucket.mImagePos = kPT_Invalid;
      }
    }
  }
}

void CScannableObjectInfoMP1::LoadVersionGreaterThan0(CInputStream& in) {
  in.ReadUint32();
  in.ReadUint32();
  mStringId = in.ReadUint32();
  mTotalDownloadTime = gpTweakGui->GetScanSpeed(in.ReadInt32());
  mCategory = in.ReadUint32();
  mImportant = in.ReadBool();
  for (int i = 0; i < mBuckets.capacity(); ++i) {
    mBuckets.push_back(SBucket(in));
  }
}

extern const SFactoryDefinition FLegacyScanVisorFactoryMP1Def;
const SFactoryDefinition FLegacyScanVisorFactoryMP1Def = {&FLegacyScanVisorFactoryMP1, 0, 'LSCN'};
