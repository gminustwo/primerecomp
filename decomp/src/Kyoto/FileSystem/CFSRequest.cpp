#include "Kyoto/FileSystem/CFSRequest.hpp"

CFSId CFSRequest::Issue(IFSWorker& worker) {
  CFSCommand& command = Command();
  const CFSId id = command.GetId();
  worker.Issue(command);
  return id;
}

void CFSRequest::StaticCallback(const NGameFile::EResult& result, void* self) {
  static_cast< CFSRequest* >(self)->InstanceCallback(result);
}

void CFSRequest::InstanceCallback(const NGameFile::EResult& result) {
  if (result != NGameFile::kR_Success) {
    mError = true;
  }
  if (mCallback != nullptr) {
    (*mCallback)(result, mContext);
  }
  mComplete = true;
}

bool CFSRequest::HasError() const { return mError; }

bool CFSRequest::IsComplete() const { return mComplete; }

bool CFSRequest::Compare(const CFSId& id) const {
  const CFSId own = GetCommand().GetId();
  return own == id;
}

CFSRequest::~CFSRequest() {}
