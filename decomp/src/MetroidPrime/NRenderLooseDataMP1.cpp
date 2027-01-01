#include "MetroidPrime/NRenderLooseData.hpp"

#include "Kyoto/CLooseDataObject.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/ScriptLoader/CScriptLoadContext.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"
#include "rstl/optional_object.hpp"

namespace NRenderLooseDataMP1 {

static inline rstl::optional_object< TToken< CLooseDataObject > >
GetFile(const CObjectTag& tag, IObjectStore& store) {
  if (tag.GetId() == gkInvalidAssetId) {
    return rstl::optional_object< TToken< CLooseDataObject > >();
  }
  return TToken< CLooseDataObject >(store.GetObj(tag));
}

bool load_render_data(SLdrRenderLooseDataMP1& data, IFactory& factory, IObjectStore& store) {
  const CObjectTag* const tag = factory.GetResourceIdByName("RenderLooseDataMP1");
  if (tag == nullptr) {
    return false;
  }
  rstl::optional_object< TToken< CLooseDataObject > > file = GetFile(*tag, store);
  if (!file.valid()) {
    return false;
  }
  file->Lock();
  const rstl::auto_ptr< CInputStream > in = file->GetT()->GetInputStream();
  CScriptLoadContext context(nullptr, nullptr);
  SLdrRenderLooseDataMP1::Load(data, *in, context);
  return true;
}

} // namespace NRenderLooseDataMP1
