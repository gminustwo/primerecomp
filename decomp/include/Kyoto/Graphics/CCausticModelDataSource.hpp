#pragma once

#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Materials/CCausticMaterialData.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/intrusive_list.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMaterialTextureData;

// Moving light in a part of a room, as if water was above. The names of the fields are guesses, except the hook's.
struct SCausticExternalData {
  SCausticExternalData();

  CVector3f mAxisX;
  CVector3f mAxisY;
  CVector2f mOffset; // of the texture
  CAABox mBounds;
  CColor4f mColor;
  CVector4f mFadeX; // how fast it fades in from each side of the box, and where
  CVector4f mFadeY;
  CVector4f mFadeZ;
  const CMaterialTextureData* mTexture;
  rstl::intrusive_list_hook< SCausticExternalData, 0, true > mListHook;
};
CHECK_SIZEOF(SCausticExternalData, 0x90);
CHECK_OFFSETOF(SCausticExternalData, mBounds, 0x20);
CHECK_OFFSETOF(SCausticExternalData, mTexture, 0x78);

// Has a model's materials take part in such light.
class CCausticModelDataSource : public CModelDataSource {
public:
  static constexpr uint skType = 'SUAC';

  explicit CCausticModelDataSource(const rstl::vector< uint >& materials);
  explicit CCausticModelDataSource(CInputStream& in);
  ~CCausticModelDataSource() override;
  void PutTo(COutputStream& out) const override;
  CModelDataSourceInstance* BuildInstance() const override;

  inline const rstl::vector< uint >& GetMaterials() const { return mMaterials; } // the name is a guess

private:
  rstl::vector< uint > mMaterials;
};
CHECK_SIZEOF(CCausticModelDataSource, 0x20);

class CCausticModelDataSourceInstance : public CModelDataSourceInstance {
public:
  typedef rstl::intrusive_list< rstl::intrusive_member_hook_accessor<
      SCausticExternalData, rstl::intrusive_list_hook< SCausticExternalData, 0, true >,
      &SCausticExternalData::mListHook > >
      TExternalDataList;

  CCausticModelDataSourceInstance();
  ~CCausticModelDataSourceInstance() override;
  TPasses GetUsedPasses() const override;
  void Build(CModelDataSourceManager& manager, const rstl::rc_ptr< CModelDataSource >& source,
             TMaterials& materials) override;
  void ResetToInitialState() override;
  void PreRenderForFirstVisible(const CScene& scene, IModelDataSourceOwner& owner) override;

  static void AddExternalData(SCausticExternalData* data);
  static void RemoveExternalData(SCausticExternalData* data);
  static const SCausticExternalData* GetMostOverlappingExternalData(const CAABox& bounds);
  static const SCausticExternalData* GetFirstOverlappingExternalData(const CAABox& bounds);

private:
  static TExternalDataList sExternalDataList;

  CCausticMaterialData mData;
};
CHECK_SIZEOF(CCausticModelDataSourceInstance, 0x88);
