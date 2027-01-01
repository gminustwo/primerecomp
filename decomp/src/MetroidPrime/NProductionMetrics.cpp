#include "MetroidPrime/NProductionMetrics.hpp"

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/CGraphicsFrameBufferToken.hpp"
#include "Kyoto/Graphics/CGraphicsServerDevice.hpp"
#include "Kyoto/Graphics/CGraphicsStreamBuilder.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "Kyoto/Graphics/CRender2D.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderManager.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/NRenderTargets.hpp"
#include "Kyoto/Materials/CMaterialExec.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Materials/NMaterialSimpleColor.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/RProductionFlags.hpp"
#include "rstl/new.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"

namespace NProductionMetrics {

class CRenderJob final : public IRenderJob {
public:
  CRenderJob();
  ~CRenderJob() override;
  void Execute(CRenderManager& manager, CScene* scene) override;
  void HandleMsg(CRenderManager& manager, const CRenderJobMsg& msg) override;

  static CRenderJobMsg MakeTransferFrameTimesJobMsg(const rstl::ncrc_ptr< SFrameTimes >& times);
  static CRenderJobMsg MakeTransferOptionsJobMsg(const SOptions& options);

private:
  typedef rstl::reserved_circular_buffer< SFrameTimes, 60 > TFrames;

  [[gnu::always_inline]] inline void DrawRow(CGraphicsDeviceContext& context, int right, int y, uint firstColor,
                                             float SFrameTimes::*time) const; // the name is a guess

  TFrames mFrames; // the newest first
  SOptions mOptions;
  rstl::single_ptr< CMaterialInstanceData > mMaterial;
  rstl::ncrc_ptr< CGraphicsVertexBufferToken > mTriangles; // one for each color
};
CHECK_SIZEOF(CRenderJob, 0x310);

namespace {

enum EMsg {
  kMsg_TransferFrameTimes = 0,
  kMsg_TransferOptions = 1,
};

typedef TRenderJobMsg1< kMsg_TransferFrameTimes, rstl::ncrc_ptr< SFrameTimes >, 'TFTJ' > TFrameTimesMsg;
typedef TRenderJobMsg1< kMsg_TransferOptions, SOptions, 'TOPJ' > TOptionsMsg;

const int skFrameWidth = 3;
const int skRowHeight = 4;
const int skRowDistance = 8;

const CColor4f skCyan(0.0f, 1.0f, 1.0f, 1.0f);
const CColor4f skMagenta(1.0f, 0.0f, 1.0f, 1.0f);

// Short, long, too long, not measured; and the same with the option.
const CColor4f skColors[8] = {
    CColor4f(0.0f, 1.0f, 0.0f, 1.0f), CColor4f(1.0f, 1.0f, 0.0f, 1.0f),
    CColor4f(1.0f, 0.0f, 0.0f, 1.0f), CColor4f(0.0f, 0.0f, 0.0f, 1.0f),
    skCyan,                           CColor4f(1.0f, 1.0f, 1.0f, 1.0f),
    skMagenta,                        CColor4f(0.0f, 0.0f, 0.0f, 1.0f),
};

inline uint ColorOf(float time, uint first) {
  const bool measured = time >= 0.0f || close_enough(0.0f, time);
  if (!measured) {
    return 3;
  }
  const float most = CGameArchitectureSupport::GetTotalSimulationTimeStep() * 0.95f;
  if (RProductionFlags::gProductionMetricsMode == 2) {
    if (most * 0.75f > time) {
      return first;
    }
    return first | (most > time ? 1 : 2);
  }
  return most > time ? first : first | 2;
}

} // namespace

CContainer::CContainer()
: mRenderJob(new ("NA", nullptr) CRenderJobProxy(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CRenderJob > >())) {}

CContainer::~CContainer() {}

void CContainer::CommitFrameTimes() {
  const rstl::ncrc_ptr< SFrameTimes > times = rstl::make_ncrc_ptr< SFrameTimes >(mFrameTimes);
  mRenderJob->SendMsg(CRenderJob::MakeTransferFrameTimesJobMsg(times));
  mFrameTimes = SFrameTimes();
}

void CContainer::CommitOptions() { mRenderJob->SendMsg(CRenderJob::MakeTransferOptionsJobMsg(mOptions)); }

void CContainer::Render() { mRenderJob->Execute(rstl::ncrc_ptr< CSceneProxy >()); }

CRenderJob::CRenderJob()
: mFrames(rstl::kRV_DefaultConstructAll), mMaterial(NMaterialSimpleColor::build_vertex_color_sample_instance()) {
  // Each covers the whole viewport.
  const CVector3f positions[3] = {
      CVector3f(-3.0f, -1.0f, 0.0f), CVector3f(1.0f, -1.0f, 0.0f), CVector3f(1.0f, 3.0f, 0.0f)};
  CGraphicsStreamBuilder builder;
  for (int i = 0; i < 8; ++i) {
    for (int j = 0; j < 3; ++j) {
      builder.StreamPosition(positions[j]);
      builder.StreamColor(skColors[i]);
    }
  }
  mTriangles = builder.BuildVertexBuffer(EBufferType(0));
}

CRenderJob::~CRenderJob() {}

// Frames in a row with the same color are drawn as one.
inline void CRenderJob::DrawRow(CGraphicsDeviceContext& context, int right, int y, uint firstColor,
                                float SFrameTimes::*time) const {
  uint last = uint(-1);
  int start = -1;
  for (int i = 0; i < mFrames.size(); ++i) {
    const uint color = ColorOf(mFrames[i].*time, firstColor);
    if (color != last) {
      if (last != uint(-1)) {
        context.SetViewport(right - i * skFrameWidth, y, (i - start) * skFrameWidth, skRowHeight);
        context.DrawPrimitives(EPrimitive(4), last * 3, 3);
      }
      start = i;
      last = color;
    }
  }
  if (last != uint(-1)) {
    context.SetViewport(right - mFrames.size() * skFrameWidth, y, (mFrames.size() - start) * skFrameWidth, skRowHeight);
    context.DrawPrimitives(EPrimitive(4), last * 3, 3);
  }
}

void CRenderJob::Execute(CRenderManager&, CScene*) {
  CGraphicsDeviceContext& context = CGraphicsServerDevice::DefaultContext();
  context.BindFrameBuffer(*NRenderTargets::get_main_frame_buffer());
  const CAABox2i bounds = CGraphicsServerDevice::GetCurrentContextBounds();
  CRender2D::BindState(context, EBlendMode(0));
  CRender2D::SetupTransforms(context.TransformCache());
  const CScopedMaterialBind bind(context, *mMaterial, SMaterialDrawInfo());
  if (!bind.IsBound()) {
    return;
  }
  context.BindVertexBuffer(*mTriangles);
  const int right = bounds.GetWidth() - 4;
  const uint firstColor = uint(mOptions.mOtherColors) << 2;
  DrawRow(context, right, bounds.GetHeight() - skRowDistance, firstColor, &SFrameTimes::mGame);
  DrawRow(context, right, bounds.GetHeight() - skRowDistance * 2, firstColor, &SFrameTimes::mRender);
  DrawRow(context, right, bounds.GetHeight() - skRowDistance * 3, firstColor, &SFrameTimes::mGpu);
}

void CRenderJob::HandleMsg(CRenderManager&, const CRenderJobMsg& msg) {
  switch (msg.GetMsg()) {
  case kMsg_TransferFrameTimes:
    mFrames.push_front(*TFrameTimesMsg::Get(msg));
    break;
  case kMsg_TransferOptions:
    mOptions = TOptionsMsg::Get(msg);
    break;
  }
}

CRenderJobMsg CRenderJob::MakeTransferFrameTimesJobMsg(const rstl::ncrc_ptr< SFrameTimes >& times) {
  return TFrameTimesMsg::Build(times);
}

CRenderJobMsg CRenderJob::MakeTransferOptionsJobMsg(const SOptions& options) { return TOptionsMsg::Build(options); }

} // namespace NProductionMetrics
