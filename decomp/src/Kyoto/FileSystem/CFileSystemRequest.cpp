#include "Kyoto/FileSystem/CFileSystemRequest.hpp"

CFileSystemRequest::~CFileSystemRequest() {}

CDummyFileSystemRequest::CDummyFileSystemRequest() {}

CDummyFileSystemRequest::~CDummyFileSystemRequest() {}

void CDummyFileSystemRequest::WaitUntilComplete() {}

bool CDummyFileSystemRequest::IsComplete() const { return true; }

bool CDummyFileSystemRequest::IsSuccessful() const { return true; }

bool CDummyFileSystemRequest::PostCancelRequest() { return true; }

NGameFile::EResult CDummyFileSystemRequest::GetResult() const { return NGameFile::kR_Success; }
