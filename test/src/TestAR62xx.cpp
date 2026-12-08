// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#include "Device/Config.hpp"
#include "Device/Driver.hpp"
#include "Device/Driver/AR62xx.hpp"
#include "Device/Port/NullPort.hpp"
#include "NMEA/Info.hpp"
#include "Operation/Operation.hpp"
#include "Radio/RadioFrequency.hpp"

extern "C" {
#include "tap.h"
}

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <stdexcept>
#include <vector>

class RecordingPort final : public NullPort {
public:
  std::vector<std::byte> written;
  std::size_t max_write_size = 10;
  bool fail_write = false;

  std::size_t Write(std::span<const std::byte> src) override {
    if (fail_write)
      throw std::runtime_error{"Injected write failure"};

    const auto chunk = src.first(std::min(src.size(), max_write_size));
    written.insert(written.end(), chunk.begin(), chunk.end());
    return chunk.size();
  }
};

int main()
{
  plan_tests(16);

  RecordingPort port;
  NullOperationEnvironment env;
  const DeviceConfig config{};
  const std::unique_ptr<Device> device{
    ar62xx_driver.CreateOnPort(config, port)};

  // Synthetic CRC-valid status for active 123.000 and standby 123.500 MHz.
  constexpr std::array<std::uint8_t, 10> status{
    0xa5, 0x14, 0x05, 0x96, 0x03, 0x20, 0x03, 0x70, 0x51, 0x97,
  };
  NMEAInfo info{};
  info.clock = TimeStamp{FloatDuration{1}};
  ok1(device->DataReceived(std::as_bytes(std::span{status}), info));

  constexpr struct {
    const char *description;
    bool active;
    unsigned frequency_khz;
    std::size_t max_write_size;
    std::array<std::uint8_t, 10> expected;
  } cases[] = {
    {"Active 118.000 MHz", true, 118000, 10,
     {0xa5, 0x14, 0x05, 0x16, 0x00, 0x00, 0x03, 0x70, 0x53, 0x17}},
    {"Standby 118.000 MHz with short writes", false, 118000, 3,
     {0xa5, 0x14, 0x05, 0x16, 0x03, 0x20, 0x00, 0x00, 0x66, 0xb7}},
    {"Standby 124.000 MHz", false, 124000, 10,
     {0xa5, 0x14, 0x05, 0x16, 0x03, 0x20, 0x03, 0xc0, 0x6e, 0x37}},
    {"Standby 119.935 MHz with a zero CRC byte", false, 119935, 10,
     {0xa5, 0x14, 0x05, 0x16, 0x03, 0x20, 0x01, 0x36, 0xe0, 0x00}},
    {"Standby 123.830 MHz with short writes", false, 123830, 3,
     {0xa5, 0x14, 0x05, 0x16, 0x03, 0x20, 0x03, 0xa5, 0x6f, 0x69}},
  };

  for (const auto &test : cases) {
    port.written.clear();
    port.max_write_size = test.max_write_size;
    const auto frequency = RadioFrequency::FromKiloHertz(test.frequency_khz);
    const bool sent = test.active
      ? device->PutActiveFrequency(frequency, "", env)
      : device->PutStandbyFrequency(frequency, "", env);
    ok1(sent);
    const auto expected = std::as_bytes(std::span{test.expected});
    const bool matches = std::ranges::equal(port.written, expected);
    ok(matches, test.description);
    if (!matches)
      diag("Wrote %zu of %zu expected bytes",
           port.written.size(), expected.size());
  }

  port.written.clear();
  port.fail_write = true;
  bool write_threw = false;
  try {
    device->PutStandbyFrequency(RadioFrequency::FromKiloHertz(124000),
                                "", env);
  } catch (const std::runtime_error &) {
    write_threw = true;
  }

  ok1(write_threw);
  ok1(port.written.empty());

  // A failed send must not leave the driver ignoring the radio.
  // Synthetic CRC-valid status for active 125.000 and standby 126.500 MHz.
  constexpr std::array<std::uint8_t, 10> new_status{
    0xa5, 0x14, 0x05, 0x96, 0x04, 0x60, 0x05, 0x50, 0xac, 0x54,
  };
  port.fail_write = false;
  ok1(device->DataReceived(std::as_bytes(std::span{new_status}), info));
  ok1(device->PutStandbyFrequency(RadioFrequency::FromKiloHertz(124000),
                                  "", env));
  constexpr std::array<std::uint8_t, 10> expected_after_failure{
    0xa5, 0x14, 0x05, 0x16, 0x04, 0x60, 0x03, 0xc0, 0x07, 0x37,
  };
  ok(std::ranges::equal(port.written,
                        std::as_bytes(std::span{expected_after_failure})),
     "Status received after a failed send");
  return exit_status();
}
