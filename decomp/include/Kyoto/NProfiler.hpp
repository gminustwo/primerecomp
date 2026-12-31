#pragma once

#include "types.h"

class INetworkMessenger;

// Measures where the time goes. This build has nothing that does it.
namespace NProfiler {

class IProfilerImpl {
public:
  virtual ~IProfilerImpl() {}
  // The names are those of the functions below.
  virtual void set_network_connection(INetworkMessenger* messenger) = 0;
  virtual void update_main_thread() = 0;
  virtual void begin_thread(const char* name) = 0;
  virtual void end_thread() = 0;
  virtual void start_frame() = 0;
  virtual void end_frame() = 0;
  virtual uint get_invalidProfId() const = 0;
  virtual uint register_profile_event(const char* group, const char* name) = 0;
  virtual uint find_profile_event(const char* group) const = 0; // one argument is known
  virtual void begin_profile_region(uint id) = 0;
  virtual void end_profile_region() = 0;
};

void set_expect_profiler();
void set_profiler_impl(IProfilerImpl* impl);
void set_network_connection(INetworkMessenger* messenger);
void update_main_thread();
void begin_thread(const char* name);
void end_thread();
void start_frame();
void end_frame();
uint get_invalidProfId();
uint register_profile_event(const char* group, const char* name);
uint find_or_register_profile_event(const char* group, const char* name);
void begin_profile_region(uint id);
void end_profile_region();

} // namespace NProfiler
