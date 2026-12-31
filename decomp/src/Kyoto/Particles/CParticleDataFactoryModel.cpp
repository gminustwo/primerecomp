#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Particles/CModelElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"

using namespace NParticleDataFactoryUtils;

namespace {

inline rstl::optional_object< CToken > ReadModelToken(CBuildContext& ctx, CInputStream& in) {
  const CObjectId id(in);
  if (id == gkInvalidAssetId) {
    return {};
  }
  return ctx.GetToken(NModelFormat::build_model_tag(id, ctx.mTag.GetRequester()));
}

} // namespace

CElementTypeModel CParticleDataFactory::GetModelElement(CBuildContext& ctx, CInputStream& in) {
  IElement* element = nullptr;
  switch (in.ReadUint32()) {
  case 'CNST': {
    const rstl::optional_object< CToken > model = ReadModelToken(ctx, in);
    if (model.valid()) {
      element = new ("NA", nullptr) CModelElementConstant(*model);
    }
    break;
  }
  case 'MMSI': {
    CElementTypeInt mesh = ReadIntElement(ctx, in);
    rstl::optional_object< CToken > model = ReadModelToken(ctx, in);
    if (mesh.get() == nullptr || !model.valid()) {
      return CElementTypeModel(nullptr);
    }
    element = new ("NA", nullptr) CModelMeshElementSelection(*model, mesh);
    break;
  }
  case 'MSLT': {
    CElementTypeInt index = ReadIntElement(ctx, in);
    const int count = in.ReadInt32();
    if (count > 0 && index.get() != nullptr) {
      rstl::vector< CToken > models;
      models.reserve(count);
      for (int i = 0; i < count; ++i) {
        const rstl::optional_object< CToken > model = ReadModelToken(ctx, in);
        if (!model.valid()) {
          return CElementTypeModel(nullptr);
        }
        models.push_back(*model);
      }
      element = new ("NA", nullptr) CModelElementSelection(rstl::move(models), index);
    }
    break;
  }
  case 'SLCT': {
    CElementTypeInt index = ReadIntElement(ctx, in);
    const int count = GetArraySize(in);
    CModelElementSelection2* const selection =
        new ("NA", nullptr) CModelElementSelection2(index, count);
    for (int i = 0; i < count; ++i) {
      const CElementTypeModel one = GetModelElement(ctx, in);
      if (one.get() != nullptr) {
        selection->Add(one);
      }
    }
    selection->Init();
    element = new ("NA", nullptr) CModelElementSelection2Wrapper(selection);
    break;
  }
  case 'NONE':
  default:
    break;
  }
  return CElementTypeModel(element);
}
