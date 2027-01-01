#include "Kyoto/Graphics/NSimpleRenderJob.hpp"

#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Math/CColor4f.hpp"

void NSimpleRenderJob::clear_context_backbuffer(CRenderJobProxy& job, const CColor4f& color) {
  job.SendMsg(TRenderJobMsg1< 0, CColor4f, 'CLBB' >::Build(color));
}
