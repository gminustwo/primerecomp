#include "Kyoto/Graphics/CColorAccessibilityManager.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/NRenderLooseData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderLooseData.hpp"

using namespace NColorAccessibilityProduction;

bool CColorAccessibilityManager::sDataInitialized;
EColorBlindType CColorAccessibilityManager::sQueuedType;

static CObjectId lut_for_type(const SLdrColorBlindLooseData& data, EColorBlindType type) {
  CObjectId id = CObjectId::Invalid();
  switch (int(type)) {
  case 0:
    id = data.x0_;
    break;
  case 1:
    id = data.x10_;
    break;
  case 2:
    id = data.x20_;
    break;
  case 3:
    id = data.x30_;
    break;
  case 4:
    id = data.x40_;
    break;
  case 5:
    id = data.x50_;
    break;
  case 6:
    id = data.x60_;
    break;
  case 7:
    id = data.x70_;
    break;
  case 8:
    id = data.x80_;
    break;
  case 9:
    id = data.x90_;
    break;
  default:
    break;
  }
  return id;
}

void CColorAccessibilityManager::RequestColorBlindMode(bool reset) {
  if (!sDataInitialized) {
    return;
  }
  if (reset) {
    sDataInitialized = false;
    sQueuedType = kCBT_NotSet;
  }
  const EColorBlindType type = sQueuedType;
  if (type == get_color_blind_type()) {
    return;
  }
  rstl::optional_object< TCachedToken< CGraphicsTextureToken > > lut;
  if (type != kCBT_NotSet && gpResourceFactoryImpl != nullptr && gpResourceStore != nullptr) {
    SLdrRenderLooseData data;
    if (NRenderLooseData::load_render_data(data, *gpResourceFactoryImpl, *gpResourceStore)) {
      const CObjectId id = lut_for_type(data.mColorBlindLooseData, type);
      if (id != CObjectId::Invalid()) {
        lut.assign(TCachedToken< CGraphicsTextureToken >(
            gpResourceStore->GetObj(NTextureFormat::build_texture_tag(id, CObjectId::Invalid()))));
      }
    }
  }
  send_color_blind_change_to_renderer(type, rstl::move(lut));
}

void CColorAccessibilityManager::ColorAccessibilityDataInitialized() { sDataInitialized = true; }

void CColorAccessibilityManager::QueueColorBlindMode(EColorBlindType type) { sQueuedType = type; }
