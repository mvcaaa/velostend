#pragma once

// Control points of the Cycling Power (0x2A66) and Speed and Cadence (0x2A55) services.
// Not part of upstream TrainerBridge. A Fenix 7 reportedly ignores the wheel data of a power
// sensor without 0x2A66. Only "Set Cumulative Value" is supported: it moves the wheel
// revolution counter sent to the watch, one shared offset for both services.

#include <atomic>
#include <stddef.h>
#include <stdint.h>

class WheelControlPoint {
public:
  static constexpr uint8_t CPS_RESPONSE = 0x20;
  static constexpr uint8_t CSC_RESPONSE = 0x10;
  static constexpr uint8_t OP_SET_CUMULATIVE = 0x01;
  static constexpr uint8_t RES_SUCCESS = 0x01;
  static constexpr uint8_t RES_NOT_SUPPORTED = 0x02;
  static constexpr uint8_t RES_INVALID_PARAMETER = 0x03;

  // Handles one write; fills the 3-byte indication to send back. False: nothing to answer.
  bool handle(const uint8_t *req, size_t len, uint32_t rawRevs, uint8_t responseCode, uint8_t (&resp)[3])
  {
    if (req == nullptr || len == 0) return false;
    resp[0] = responseCode;
    resp[1] = req[0];
    if (req[0] != OP_SET_CUMULATIVE) resp[2] = RES_NOT_SUPPORTED;
    else if (len != 5) resp[2] = RES_INVALID_PARAMETER;
    else
    {
      const uint32_t wanted = (uint32_t)req[1] | ((uint32_t)req[2] << 8) |
                              ((uint32_t)req[3] << 16) | ((uint32_t)req[4] << 24);
      _offset.store(wanted - rawRevs); // modulo 2^32, like the counter itself
      resp[2] = RES_SUCCESS;
    }
    return true;
  }

  uint32_t apply(uint32_t rawRevs) const { return rawRevs + _offset.load(); }

private:
  std::atomic<uint32_t> _offset{0};
};
