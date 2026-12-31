#include "Kyoto/Graphics/NColorAccessibilityProduction.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsCommand.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"
#include "rstl/single_ptr.hpp"

namespace NColorAccessibilityProduction {
typedef rstl::optional_object< TCachedToken< CGraphicsTextureToken > > TOptLUT;

EColorBlindType sColorBlindType = kCBT_NotSet;
TOptLUT sOptColorBlindLUT;

// Takes the change to the thread that draws.
class CUpdateColorBlindLUTGraphicsCommand : public CGraphicsCustomCommand {
public:
  CUpdateColorBlindLUTGraphicsCommand(EColorBlindType type, TOptLUT&& lut);
  ~CUpdateColorBlindLUTGraphicsCommand() override;
  void Execute() const override;

private:
  EColorBlindType mType;
  TOptLUT mLUT;
};
CHECK_SIZEOF(CUpdateColorBlindLUTGraphicsCommand, 0x30);

CUpdateColorBlindLUTGraphicsCommand::CUpdateColorBlindLUTGraphicsCommand(EColorBlindType type, TOptLUT&& lut)
: mType(type), mLUT(rstl::move(lut)) {}

CUpdateColorBlindLUTGraphicsCommand::~CUpdateColorBlindLUTGraphicsCommand() {}

void CUpdateColorBlindLUTGraphicsCommand::Execute() const {
  sColorBlindType = mType;
  sOptColorBlindLUT = mLUT;
  if (sOptColorBlindLUT.valid()) {
    (*sOptColorBlindLUT).Lock();
  }
}

EColorBlindType get_color_blind_type() { return sColorBlindType; }

TCachedToken< CGraphicsTextureToken >& get_color_blind_LUT() { return (*sOptColorBlindLUT); }

void send_color_blind_change_to_renderer(EColorBlindType type, TOptLUT&& lut) {
  CGraphicsThreadProxy::AddGraphicsCommand(rstl::single_ptr< CGraphicsCommand >(
      new ("NA", nullptr) CUpdateColorBlindLUTGraphicsCommand(type, rstl::move(lut))));
}

bool is_color_blind_lut_valid() { return sOptColorBlindLUT.valid() && (*sOptColorBlindLUT).TryToCache(); }
} // namespace NColorAccessibilityProduction
