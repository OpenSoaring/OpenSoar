// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#include "Device/Config.hpp"
#include "Device/Driver/SteFly/RemoteStick.hpp"
#include "Device/Port/NullPort.hpp"
#include "NMEA/Checksum.hpp"
#include "NMEA/Info.hpp"
#include "Operation/Operation.hpp"

extern "C" {
#include "tap.h"
}

#include <chrono>
#include <cstdio>
#include <string>

using std::chrono::seconds;

class RecordingPort final : public NullPort {
public:
  std::string written;

  std::size_t Write(std::span<const std::byte> src) override {
    written.append(reinterpret_cast<const char *>(src.data()), src.size());
    return src.size();
  }
};

/** add the checksum the device sends */
static std::string
Sentence(const char *body)
{
  char buffer[160];
  std::snprintf(buffer, sizeof(buffer), "$%s*%02X", body,
                NMEAChecksum(body));
  return buffer;
}

static bool
Feed(SteFlyDevice &device, const char *body)
{
  NMEAInfo info{};
  return device.ParseNMEA(Sentence(body).c_str(), info);
}

static void
TestSilence()
{
  RecordingPort port;
  StickRemoteControl device{DeviceConfig{}, port};
  const auto t0 = std::chrono::steady_clock::now();

  /* without a heartbeat the device may stay silent: older firmware
     sends only when a key is pressed */
  ok1(Feed(device, "PSRCI,A,Version,4.4.1"));
  ok1(!device.IsSilentAt(t0 + seconds{600}));

  /* once a heartbeat arrived, a long silence is a lost link */
  ok1(Feed(device, "PSRCI,A,HB,t=42,k=0,stack=969"));
  const auto t1 = std::chrono::steady_clock::now();
  ok1(!device.IsSilentAt(t1 + seconds{10}));
  ok1(!device.IsSilentAt(t1 + seconds{19}));
  ok1(device.IsSilentAt(t1 + seconds{21}));

  /* any line restarts the wait */
  device.NoteReceived(t1 + seconds{20});
  ok1(!device.IsSilentAt(t1 + seconds{39}));
  ok1(device.IsSilentAt(t1 + seconds{41}));
}

static void
TestDiagnostics()
{
  RecordingPort port;
  StickRemoteControl device{DeviceConfig{}, port};

  ok1(Feed(device, "PSRCI,A,Diag,stack=969,reset=POR,n=83,reattach=0,key=ok"));
  ok1(Feed(device, "PSRCI,A,USB,ks=2,tl=17,last=82@763"));
  ok1(Feed(device, "PSRCI,A,Device,Remote Stick"));
  ok1(Feed(device, "PSRCI,A,Ready"));

  const auto info = device.GetInfo();
  ok1(info.starts == 83);
  ok1(info.usb.available);
  ok1(info.usb.slow_keys == 2);
  ok1(info.usb.lost_lines == 17);
  ok1(info.usb.stall_recorded);
  ok1(info.usb.stall_start == 82);
  ok1(info.usb.stall_seconds == 763);
  ok1(info.name == "Remote Stick");

  ok1(Feed(device, "PSRCI,A,USB,ks=0,tl=0,last=-"));
  ok1(!device.GetInfo().usb.stall_recorded);
}

static void
TestIncompleteInfo()
{
  RecordingPort port;
  StickRemoteControl device{DeviceConfig{}, port};
  NullOperationEnvironment env;

  /* a complete block is not asked for again */
  device.RequestInfo(env);
  ok1(Feed(device, "PSRCI,A,Device,Remote Stick"));
  ok1(Feed(device, "PSRCI,A,Ready"));
  port.written.clear();
  device.OnSysTicker();
  ok1(port.written.empty());

  /* a block without the device name is asked for once more, at most
     twice per opening */
  device.RequestInfo(env);
  ok1(Feed(device, "PSRCI,A,Layout,3,Gliding"));
  ok1(Feed(device, "PSRCI,A,Ready"));
  port.written.clear();
  device.OnSysTicker();
  ok1(port.written.find("PSRCI,R,Info") != std::string::npos);

  port.written.clear();
  device.OnSysTicker();
  ok1(port.written.empty());
}

int
main()
{
  plan_tests(8 + 14 + 7);

  TestSilence();
  TestDiagnostics();
  TestIncompleteInfo();

  return exit_status();
}
