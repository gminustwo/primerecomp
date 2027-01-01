#include "Kyoto/Graphics/CGraphicsClient.hpp"

#include "Kyoto/Graphics/CGraphicsCommand.hpp"
#include "Kyoto/Graphics/CGraphicsFrameToken.hpp"
#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"
#include "Kyoto/Graphics/CGraphicsTokenFactory.hpp"
#include "rstl/new.hpp"

typedef rstl::single_ptr< CGraphicsCommand > TCommand;

// The names are guesses.
struct SGraphicsClientState {
  inline SGraphicsClientState() : mCurrent(0) {}

  rstl::ncrc_ptr< CGraphicsFrameToken > mFrames[2];
  uint mCurrent;
};
static SGraphicsClientState* spState;

bool CGraphicsClient::Initialize() {
  if (spState == nullptr) {
    spState = NEW SGraphicsClientState();
    spState->mFrames[0] = CGraphicsTokenFactory::BuildFrameToken();
    spState->mFrames[1] = CGraphicsTokenFactory::BuildFrameToken();
  }
  return true;
}

bool CGraphicsClient::Shutdown() {
  if (spState != nullptr) {
    delete spState;
    spState = nullptr;
  }
  return true;
}

void CGraphicsClient::InitializeFrame() {
  CGraphicsThreadProxy::AddGraphicsCommand(TCommand(NEW CGraphicsCommand(kGC_InitializeFrame)));
}

void CGraphicsClient::FinalizeFrame() {
  CGraphicsThreadProxy::AddGraphicsCommand(TCommand(NEW CGraphicsCommand(kGC_FinalizeFrame)));
}

void CGraphicsClient::BeginTargetFrame() {
  rstl::ncrc_ptr< CGraphicsFrameToken >& frame = spState->mFrames[spState->mCurrent];
  frame->WaitUntilFinished();
  frame->SetRunning();
  CGraphicsThreadProxy::AddGraphicsCommand(TCommand(NEW CGraphicsBeginFrameCommand(frame)));
  spState->mCurrent = 1 - spState->mCurrent;
}

void CGraphicsClient::EndTargetFrame() {
  CGraphicsThreadProxy::AddGraphicsCommand(TCommand(NEW CGraphicsCommand(kGC_EndFrame)));
}

void CGraphicsClient::CaptureTargetFrame(const CScreenShotCaptureParams&) {}

void CGraphicsClient::PresentTargetFrame() {
  CGraphicsThreadProxy::AddGraphicsCommand(TCommand(NEW CGraphicsCommand(kGC_PresentFrame)));
}

void CGraphicsClient::LoadMaterialArchive(const rstl::string& path) {
  const CGraphicsProcessMaterialArchiveCommand::SInfo info(path);
  CGraphicsThreadProxy::AddGraphicsCommand(TCommand(NEW CGraphicsProcessMaterialArchiveCommand(info)));
}

void CGraphicsClient::LoadMaterialArchive(const rstl::rc_ptr< uchar >& data, uint size) {
  const CGraphicsProcessMaterialArchiveCommand::SInfo info(data, size);
  CGraphicsThreadProxy::AddGraphicsCommand(TCommand(NEW CGraphicsProcessMaterialArchiveCommand(info)));
}

void CGraphicsClient::FlushUnusedMaterialPermutations() {
  CGraphicsThreadProxy::AddGraphicsCommand(TCommand(NEW CGraphicsCommand(kGC_FlushUnusedMaterialPermutations)));
}

void CGraphicsClient::QueryLoadedShaders(rstl::vector< NMaterialFormat::SMaterialIdentifier >&) {}

CGraphicsBeginFrameCommand::~CGraphicsBeginFrameCommand() {}
