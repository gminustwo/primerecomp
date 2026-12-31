#include "Kyoto/NProfiler.hpp"

static NProfiler::IProfilerImpl* spImpl;

namespace NProfiler {

void set_expect_profiler() {}

void set_profiler_impl(IProfilerImpl* impl) { spImpl = impl; }

void set_network_connection(INetworkMessenger* messenger) {
  if (spImpl != nullptr) {
    spImpl->set_network_connection(messenger);
  }
}

void update_main_thread() {
  if (spImpl != nullptr) {
    spImpl->update_main_thread();
  }
}

void begin_thread(const char* name) {
  if (spImpl != nullptr) {
    spImpl->begin_thread(name);
  }
}

void end_thread() {
  if (spImpl != nullptr) {
    spImpl->end_thread();
  }
}

void start_frame() {
  if (spImpl != nullptr) {
    spImpl->start_frame();
  }
}

void end_frame() {
  if (spImpl != nullptr) {
    spImpl->end_frame();
  }
}

uint get_invalidProfId() { return spImpl != nullptr ? spImpl->get_invalidProfId() : 0; }

uint register_profile_event(const char* group, const char* name) { return spImpl != nullptr ? spImpl->register_profile_event(group, name) : 0; }

uint find_or_register_profile_event(const char* group, const char* name) {
  if (spImpl == nullptr) {
    return 0;
  }
  const uint id = spImpl->find_profile_event(group);
  return id == spImpl->get_invalidProfId() ? spImpl->register_profile_event(group, name) : id;
}

void begin_profile_region(uint id) {
  if (spImpl != nullptr) {
    spImpl->begin_profile_region(id);
  }
}

void end_profile_region() {
  if (spImpl != nullptr) {
    spImpl->end_profile_region();
  }
}

} // namespace NProfiler
