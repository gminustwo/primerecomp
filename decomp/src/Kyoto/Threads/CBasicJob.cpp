#include "Kyoto/Threads/CJobSubgraph.hpp"

namespace NJobSystem {

CBasicJob::CBasicJob(EJobClass jobClass, const EJobResult (*function)(void*), void* user)
: CJob(jobClass, 0, 0), mFunction(function), mUser(user) {}

CBasicJob::~CBasicJob() {}

EJobResult CBasicJob::PerformJob() { return mFunction(mUser); }

} // namespace NJobSystem
