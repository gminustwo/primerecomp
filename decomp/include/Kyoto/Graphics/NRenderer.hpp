#pragma once

class CResourceLoaderManager;

namespace NRenderer {

void register_loaders(CResourceLoaderManager* manager);
void register_default_proxy_builders();

} // namespace NRenderer
