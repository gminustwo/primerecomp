#include "Kyoto/Graphics/CGraphicsCommand.hpp"

#include "Kyoto/Graphics/CGraphicsSyncToken.hpp"

CGraphicsProcessSyncToken::CGraphicsProcessSyncToken(const rstl::ncrc_ptr< CGraphicsSyncToken >& token)
: CGraphicsCommand(kGC_ProcessSyncToken), mToken(token) {}

CGraphicsProcessMaterialArchiveCommand::SInfo::SInfo(const rstl::string& path) : mPath(path), mSize(0) {}

CGraphicsProcessMaterialArchiveCommand::SInfo::SInfo(const rstl::rc_ptr< uchar >& data, uint size)
: mData(data), mSize(size) {}

CGraphicsProcessMaterialArchiveCommand::CGraphicsProcessMaterialArchiveCommand(const SInfo& info)
: CGraphicsCommand(kGC_ProcessMaterialArchive), mInfo(info) {}

CGraphicsCustomCommand::CGraphicsCustomCommand() : CGraphicsCommand(kGC_Custom) {}

CGraphicsCustomCommand::~CGraphicsCustomCommand() {}

CGraphicsProcessSyncToken::~CGraphicsProcessSyncToken() {}

CGraphicsProcessMaterialArchiveCommand::~CGraphicsProcessMaterialArchiveCommand() {}
