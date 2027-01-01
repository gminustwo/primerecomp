#include "MetroidPrime/NRenderSilhouette.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsUtilCache.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp" // skUnknownMaterialId
#include "Kyoto/Graphics/CSceneRenderContext.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/NMaterialFormat.hpp"
#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"

namespace NRenderSilhouette {
class CShellData final : public IShellData {
public:
  typedef TCachedToken< NMaterialInstance::CMaterialInstanceResource > TMaterial;

  CShellData(TMaterial&& material1, TMaterial&& material2, TMaterial&& material3);
  ~CShellData() override;

  TMaterial mMaterials[3]; // by ESilhouetteType
  rstl::ncrc_ptr< CGraphicsTextureToken > mOverlayTexture;
  NSceneRenderContext::TFlags mFlags; // what the picture needs for them
  EMaterialDataId mOverlayId;
};
CHECK_SIZEOF(CShellData, 0x68);

static inline CToken GetMaterial(const CObjectId& id) {
  return gpResourceStore->GetObj(NMaterialInstanceFormat::build_tag(id, CObjectId::Invalid()));
}

rstl::single_ptr< IShellData > create_shell_render_data() {
  SLdrRenderLooseDataMP1 data;
  if (NRenderLooseDataMP1::load_render_data(data, *gpResourceFactoryImpl, *gpResourceStore)) {
    const SLdrSilhouetteShellMaterialLooseData& materials = data.mSilhouetteShellMaterialLooseData;
    if (materials.x0_ != CObjectId::Invalid() && materials.x10_ != CObjectId::Invalid() &&
        materials.x20_ != CObjectId::Invalid()) {
      CShellData::TMaterial material1(GetMaterial(materials.x0_));
      CShellData::TMaterial material2(GetMaterial(materials.x10_));
      CShellData::TMaterial material3(GetMaterial(materials.x20_));
      return rstl::single_ptr< IShellData >(
          NEW CShellData(rstl::move(material1), rstl::move(material2), rstl::move(material3)));
    }
  }
  return rstl::single_ptr< IShellData >();
}

CShellData::CShellData(TMaterial&& material1, TMaterial&& material2, TMaterial&& material3)
: mMaterials{rstl::move(material1), rstl::move(material2), rstl::move(material3)}
, mOverlayTexture(CGraphicsUtilCache::Get()->GetBlackTexture())
, mOverlayId(EMaterialDataId(0x1c)) {
  mMaterials[0].Lock();
  mMaterials[1].Lock();
  mMaterials[2].Lock();
  mMaterials[0].TryCache();
  mMaterials[1].TryCache();
  mMaterials[2].TryCache();
  mFlags.Set(NSceneRenderContext::EFlag(2), true);
}

void init_render_context(const IShellData& shell, CSceneRenderContext& renderContext) {
  NSceneRenderContext::TFlags& flags = renderContext.mBins.Flags();
  flags = NSceneRenderContext::TFlags(flags.GetBits() | static_cast< const CShellData& >(shell).mFlags.GetBits());
}

void append_shell_model_override_mtrl(CMaterialInstance& instance, SShellModelOverrideMtrlData& data,
                                      const IShellData& shell, ESilhouetteType type, float alpha) {
  if (type > 2) {
    return;
  }
  const CShellData& shellData = static_cast< const CShellData& >(shell);
  const NMaterialInstance::CMaterialInstanceResource* material = shellData.mMaterials[type].GetLast();
  if (material == nullptr) {
    return;
  }
  if (material->GetData()->GetTextureRawData(shellData.mOverlayId) != nullptr) {
    data.mOverlay.emplace(skUnknownMaterialId, TMaterialFlags(),
                          CMaterialTextureRawData(shellData.mOverlayId, shellData.mOverlayTexture));
    instance.Append(&*data.mOverlay);
  }
  instance.Append(material->GetData());
}

void set_indirect_overlay_texture(IShellData& shell, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture) {
  static_cast< CShellData& >(shell).mOverlayTexture = texture;
}

CShellData::~CShellData() {}
} // namespace NRenderSilhouette
