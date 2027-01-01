#define MPR_GUID_TEXT
#include "MetroidPrime/CMapUniverseMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
static const CColor4f skBlack(0.f, 0.f, 0.f, 1.f);

CMapUniverseMP1::CMapObjectSortInfo::CMapObjectSortInfo(float zDistance, int worldIndex, int areaIndex,
                                                        int objectIndex, CColor4f surfaceColor,
                                                        CColor4f outlineColor)
: mZDistance(zDistance)
, mWorldIndex(worldIndex)
, mAreaIndex(areaIndex)
, mObjectIndex(objectIndex)
, mSurfaceColor(surfaceColor)
, mOutlineColor(outlineColor) {}

CMapUniverseMP1::CMapUniverseMP1(CInputStream& in)
: mWorldDatas(in), mUniverseCenter(0.f, 0.f, 0.f), mUniverseRadius(1600.f) {}

CMapUniverseMP1::~CMapUniverseMP1() {}

uint CMapUniverseMP1::CurrentVersion() { return NAssetTypesList::query_asset_type_info_by_type('LMPU')->mVersion; }

void CMapUniverseMP1::Draw(const CMapUniverseDrawParms& parms, const CVector3f& pos, float depth1,
                           float depth2) const {}

// The file has the GameCube game's ids.
static inline const CObjectId& world_asset_id(uint legacyId) {
  struct SWorld {
    uint mLegacyId;
    CObjectId mAssetId;
  };
  static const SWorld skWorlds[] = {
      {0x83f6ff6f, CObjectId::FromString(rstl::string_l("914061a2-c17a-4826-94f5-be4faf90cae7"))},
      {0xa8be6291, CObjectId::FromString(rstl::string_l("81b62adb-88f3-46f0-a43c-b8ccdfc354df"))},
      {0x39f2de28, CObjectId::FromString(rstl::string_l("73f2640c-cfb2-407b-a786-47a263ef0001"))},
      {0xb1ac4d65, CObjectId::FromString(rstl::string_l("d3e02263-def7-4a66-bef4-26a45e8c59a8"))},
      {0x3ef8237c, CObjectId::FromString(rstl::string_l("f5712eed-dde1-47bf-8670-d0664954861a"))},
      {0xc13b09d1, CObjectId::FromString(rstl::string_l("73318837-09ac-4dbb-bc66-d26950259b27"))},
  };
  for (const SWorld& world : skWorlds) {
    if (world.mLegacyId == legacyId) {
      return world.mAssetId;
    }
  }
  return CObjectId::Invalid();
}

// The file has the GameCube game's axes.
static inline void convert_translation(CTransform4f& xf) {
  xf.SetTranslation(CVector3f(-xf.Get(0, 3), xf.Get(2, 3), xf.Get(1, 3)));
}

CMapAreaData::CMapAreaData(CInputStream& in) : mTransform(in) { convert_translation(mTransform); }

CMapWorldData::CMapWorldData(CInputStream& in)
: mLabel(in, rstl::string::kSF_NullTerminated)
, mWorldAssetId(world_asset_id(in.Get< uint >()))
, mTransform(in)
, mAreaDatas(in)
, mSurfaceColorSelected(in)
, mOutlineColorSelected(CColor4f::Lerp(skWhite, mSurfaceColorSelected, 0.5f))
, mSurfaceColorUnselected(CColor4f::Lerp(skBlack, mSurfaceColorSelected, 0.5f))
, mOutlineColorUnselected(CColor4f::Lerp(skWhite, mSurfaceColorUnselected, 0.5f))
, mCenterPoint(0.f, 0.f, 0.f)
, mBounds(CAABox::skInvertedBox) {
  CAABox bounds = CAABox::skInvertedBox;
  for (int i = 0; i < mAreaDatas.size(); ++i) {
    bounds.AccumulateBounds(mAreaDatas[i].mTransform.GetTranslation());
  }
  mCenterPoint = bounds.GetCenterPoint();
  const float border = CMath::FastSinR(CMath::skPi / 4.f) * 75.f;
  convert_translation(mTransform);
  mBounds = CAABox(CVector3f(bounds.GetMinPoint().GetX() - border, bounds.GetMinPoint().GetY() + -20.f,
                             bounds.GetMinPoint().GetZ() - border),
                   CVector3f(border + bounds.GetMaxPoint().GetX(), bounds.GetMaxPoint().GetY() + 20.f,
                             border + bounds.GetMaxPoint().GetZ()));
  mAreaTransforms.reserve(mAreaDatas.size());
  for (rstl::vector< CMapAreaData >::const_iterator it = mAreaDatas.begin(); it != mAreaDatas.end(); ++it) {
    mAreaTransforms.push_back(rstl::single_ptr< CTransform4f >(NEW CTransform4f(it->mTransform)));
  }
}

const CMapWorldData& CMapUniverseMP1::GetMapWorldDataByWorldAssetId(CObjectId world) const {
  for (int i = 0; i < mWorldDatas.size(); ++i) {
    if (mWorldDatas[i].GetWorldAssetId() == world) {
      return mWorldDatas[i];
    }
  }
  return mWorldDatas[0];
}

CMapUniverseDrawParms::CMapUniverseDrawParms(float alpha, int focusWorldIndex, CObjectId focusWorldRes,
                                             int focusAreaIndex, float flashPulse,
                                             const CTransform4f& paneProjectionTransform,
                                             const CTransform4f& cameraTransform)
: mAlpha(alpha)
, mFocusWorldIndex(focusWorldIndex)
, mFocusWorldRes(focusWorldRes)
, mFocusAreaIndex(focusAreaIndex)
, mFlashPulse(flashPulse)
, mPaneProjectionTransform(paneProjectionTransform)
, mCameraTransform(cameraTransform) {}

const CFactoryFnReturn FMapUniverseFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                             IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  in.SetEndian(CInputStream::kFEM_Big);
  in.Get< uint >(); // what these three are isn't known
  in.Get< uint >();
  in.Get< uint >();
  CMapUniverseMP1* const object = NEW CMapUniverseMP1(in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CMapUniverseMP1 >(object));
}

extern const SFactoryDefinition FMapUniverseFactoryDef;
const SFactoryDefinition FMapUniverseFactoryDef = {&FMapUniverseFactory, 0, 'LMPU'};
