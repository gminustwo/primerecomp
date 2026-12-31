#include "Kyoto/Graphics/NBakedLighting.hpp"

#include "Kyoto/CResourceLoaderManager.hpp"
#include "Kyoto/Graphics/CBakedLightingFrameDataCache.hpp"
#include "Kyoto/Graphics/CBakedLightingManager.hpp"
#include "Kyoto/Graphics/CBakedLightingProbeResourceLoader.hpp"
#include "Kyoto/Graphics/CBakedLightingProbeTexture.hpp"
#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CMeshMaterialInstanceData.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CReflectionProbeData.hpp"
#include "Kyoto/Graphics/CScene.hpp"
#include "Kyoto/Graphics/CScopedRasterizerDiscard.hpp"
#include "Kyoto/Graphics/NReflectionProbeFormat.hpp"
#include "Kyoto/Graphics/NRenderDebugDefaults.hpp"
#include "Kyoto/Materials/CMaterial.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstance.hpp"
#include "Kyoto/Materials/CMaterialIntData.hpp"
#include "Kyoto/Materials/CMaterialStorageBufferData.hpp"
#include "Kyoto/Materials/NMaterialBakedLightingProbeTexture.hpp"
#include "Kyoto/Materials/SMaterialDrawInfo.hpp"
#include "Kyoto/Materials/TMaterialInstanceData_TypedSingle.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

namespace NBakedLighting {
namespace {

// The places whose light is asked for. The name is a guess.
class CPositionsMaterialData : public CPODMaterialData {
public:
  inline CPositionsMaterialData(EMaterialDataId id, const rstl::memory_array< const CVector4f >& positions)
  : CPODMaterialData(id), mPositions(positions) {}

  const void* GetData() const override { return mPositions.begin(); }
  uint GetDataLength() const override { return uint(mPositions.size()) * uint(sizeof(CVector4f)); }

private:
  rstl::memory_array< const CVector4f > mPositions;
};

// The name is a guess.
rstl::ncrc_ptr< IResourceLoader > make_probe_loader() { return rstl::make_ncrc_ptr< CBakedLightingProbeResourceLoader >(); }

} // namespace

void register_resource_loaders(CResourceLoaderManager* manager) {
  manager->AddResourceLoaderProvider('LTPB', TFunctorR< rstl::ncrc_ptr< IResourceLoader > >(&make_probe_loader));
  manager->AddFactory(NReflectionProbeFormat::reflection_probe_factory_def());
}

SAtlasLookup::SAtlasLookup(float offsetX, float offsetY, float scaleX, float scaleY)
: mOffsetX(offsetX), mOffsetY(offsetY), mScaleX(scaleX), mScaleY(scaleY) {}

SAtlasLookup::SAtlasLookup(CInputStream& in)
: mOffsetX(in.Get< float >()), mOffsetY(in.Get< float >()), mScaleX(in.Get< float >()), mScaleY(in.Get< float >()) {}

void SAtlasLookup::PutTo(COutputStream& out) const {
  out.WriteReal32(mOffsetX);
  out.WriteReal32(mOffsetY);
  out.WriteReal32(mScaleX);
  out.WriteReal32(mScaleY);
}

bool SAtlasLookup::IsValid() const { return mScaleX >= 0.f; }

// Both by the x scale, as the game does.
CVector2f SAtlasLookup::Transform(const CVector2f& uv) const {
  return CVector2f(uv.GetX() * mScaleX + mOffsetX, uv.GetY() * mScaleX + mOffsetY);
}

CReflectionProbeData::CReflectionProbeData(const CObjectId& texture, float intensity)
: mTexture(texture), mIntensity(intensity) {}

CReflectionProbeData::~CReflectionProbeData() {}

const CObjectId& CReflectionProbeData::GetTextureId() const { return mTexture; }

float CReflectionProbeData::GetIntensity() const { return mIntensity; }

CObjectTag build_light_probe_tag(const CObjectId& id, const CObjectId& owner) { return CObjectTag('LTPB', id, owner, nullptr); }

CObjectTag build_reflection_probe_tag(const CObjectId& id, const CObjectId& owner) {
  return CObjectTag('REFL', id, owner, nullptr);
}

CBakedLightingFrameDataCache::CBakedLightingFrameDataCache(CGraphicsDeviceContext& context, CScene& scene,
                                                           const CTransform4f& camera,
                                                           const rstl::optional_object< uchar >& group)
: mManager(nullptr) {
  if (NRenderDebugDefaults::skEnableBakedLighting) {
    CBakedLightingManager* const manager = scene.GetBakedLightingManager();
    manager->Update(context, camera, group);
    mManager = manager;
  }
}

void register_baked_lighting_texture_instancing_components(NRenderInstanced::CInstancingRegistration& registration,
                                                           NRenderInstanced::SInstancingSlot& slot,
                                                           NRenderInstanced::FSerialize function,
                                                           const void* context) {
  registration.AddComponentRegistration(
      NRenderInstanced::EInstanceBufferType(0),
      {NRenderInstanced::SInstancingComponent(kVC_24, NRenderInstanced::TComponentMask(0xf),
                                              NRenderInstanced::EComponentFormat(0))},
      &slot);
  registration.AddSerializationFunction(function, context);
}

void register_baked_lighting_probes_instancing_components(NRenderInstanced::CInstancingRegistration& registration,
                                                          NRenderInstanced::SInstancingSlot& slot,
                                                          NRenderInstanced::FSerialize function,
                                                          const void* context) {
  registration.AddComponentRegistration(
      NRenderInstanced::EInstanceBufferType(0),
      {NRenderInstanced::SInstancingComponent(kVC_24, NRenderInstanced::TComponentMask(0x1),
                                              NRenderInstanced::EComponentFormat(0))},
      &slot);
  registration.AddSerializationFunction(function, context);
}

void write_probe_storage_buffer_from_probe_texture(CGraphicsDeviceContext& context,
                                                   const rstl::ncrc_ptr< CGraphicsStorageBufferToken >& buffer,
                                                   const rstl::memory_array< const CVector4f >& positions,
                                                   const CBakedLightingProbeTexture& probes) {
  if (positions.size() == 0) {
    return;
  }
  const CScopedRasterizerDiscard discard(context);
  context.ClearBoundVertexBuffer();
  const TMaterialInstanceData_TypedSingle< CMaterialIntData > function(
      NMaterialBakedLightingProbeTexture::get_function_desc().mTypeId, TMaterialFlags(), kMDI_SHID, 0);
  const TMaterialInstanceData_TypedSingle< CPositionsMaterialData > places(skUnknownMaterialId, TMaterialFlags(),
                                                                           kMDI_XCH0, positions);
  const TMaterialInstanceData_TypedSingle< CMaterialStorageBufferData > result(skUnknownMaterialId, TMaterialFlags(),
                                                                               kMDI_BLPD, buffer);
  CMaterialInstance material;
  material.Append(&function);
  material.Append(&places);
  material.Append(&result);
  material.Append(probes.GetBakedProbeTexMaterial());
  SMaterialDrawInfo info(EMaterialTechnique(-1), EMaterialPass(-1), nullptr, 0, 0);
  // A vertex for each place: the shader writes its light.
  if (const CMaterial* const applied = CMaterialExec::ApplyMaterial(context, material, info)) {
    context.DrawPrimitives(EPrimitive(0), 0, uint(positions.size()));
    applied->DetachMaterial(context, info);
  }
}

} // namespace NBakedLighting
