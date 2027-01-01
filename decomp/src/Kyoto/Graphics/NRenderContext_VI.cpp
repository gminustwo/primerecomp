#include "Kyoto/Graphics/NRenderContext_VI.hpp"

#include "Kyoto/Graphics/NVNUtil.hpp"

static const char* const skResultNames[] = {
    "ResultOperationFailed", "ResultInvalidPixelFormat", "ResultInvalidDimensions",
    "ResultInvalidRange",    "ResultDenied",             "ResultNotSupported",
    "ResultNotFound",
};

static inline const char* ResultName(const nn::Result& result) {
  const uint index = result.GetDescription() - 1;
  return index < 7 ? skResultNames[index] : "N/A";
}

bool NRenderContext_VI::create_context(SContextInfo& info) {
  nn::vi::Initialize();
  nn::Result result = nn::vi::OpenDefaultDisplay(&info.mDisplay);
  if (result.IsFailure()) {
    rs_nvn_error("nn::vi::OpenDefaultDisplay failed - %s\n", ResultName(result));
    return false;
  }
  result = nn::vi::CreateLayer(&info.mLayer, info.mDisplay);
  if (result.IsFailure()) {
    rs_nvn_error("nn::vi::CreateLayer failed - %s\n", ResultName(result));
    return false;
  }
  result = nn::vi::GetNativeWindow(&info.mWindow, info.mLayer);
  if (result.IsFailure()) {
    rs_nvn_error("nn::vi::GetNativeWindow failed - %s\n", ResultName(result));
    return false;
  }
  return true;
}

bool NRenderContext_VI::context_attach(SContextInfo& info) { return true; }

bool NRenderContext_VI::context_detach(SContextInfo& info) { return true; }

bool NRenderContext_VI::context_destroy(SContextInfo& info) {
  if (info.mLayer != nullptr) {
    nn::vi::DestroyLayer(info.mLayer);
    info.mLayer = nullptr;
  }
  if (info.mDisplay != nullptr) {
    nn::vi::CloseDisplay(info.mDisplay);
    info.mDisplay = nullptr;
  }
  nn::vi::Finalize();
  return true;
}
