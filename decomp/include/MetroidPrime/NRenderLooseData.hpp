#pragma once

class IFactory;
class IObjectStore;
struct SLdrRenderLooseData;
struct SLdrRenderLooseDataMP1;

// The files with what the renderers need besides the materials.
namespace NRenderLooseData {
bool load_render_data(SLdrRenderLooseData& data, IFactory& factory, IObjectStore& store);
}

namespace NRenderLooseDataMP1 {
bool load_render_data(SLdrRenderLooseDataMP1& data, IFactory& factory, IObjectStore& store);
}
