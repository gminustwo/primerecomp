#pragma once

class CColor4f;
class CRenderJobProxy;

// For a proxy with a CSimpleRenderJob.
namespace NSimpleRenderJob {
void clear_context_backbuffer(CRenderJobProxy& job, const CColor4f& color);
}
