#pragma once

#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "rstl/ncrc_ptr.hpp"

class CColor4f;
class CGraphicsDeviceContext;
class CToken;
struct SBlendModeState;

// Small things to draw between the game's passes.
namespace NGameAuxRenderJob {

class ITask {
public:
  virtual ~ITask();
  virtual void Draw(CGraphicsDeviceContext& context) = 0; // the name is a guess
};

rstl::ncrc_ptr< ITask > build_clear_screen_task(const CColor4f& color);
rstl::ncrc_ptr< ITask > build_blend_screen_task(const CColor4f& color);
rstl::ncrc_ptr< ITask > build_color_screen_task(const CColor4f& color, const SBlendModeState& blend);
rstl::ncrc_ptr< ITask > build_splashscreen_task(CToken& texture, float alpha);
rstl::ncrc_ptr< ITask > build_ticker_task(CToken& texture);
rstl::ncrc_ptr< ITask > build_copy_content_to_main_task();

CRenderJobMsg build_clear_tasks_msg();
CRenderJobMsg build_add_task_msg(const rstl::ncrc_ptr< ITask >& task);  // drawn each time the job runs
CRenderJobMsg build_exec_task_msg(const rstl::ncrc_ptr< ITask >& task); // drawn at once

} // namespace NGameAuxRenderJob
