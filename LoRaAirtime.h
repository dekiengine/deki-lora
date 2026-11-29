#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace DekiLora
{

/// Whether LoRa's low data rate optimisation is on: Semtech asks for it when a
/// symbol takes 16 ms or more (SF11 and SF12 at 125 kHz). The SX1262 driver
/// and Tactility's (RadioLib) both decide it this way.
inline bool LowDataRateOptimize(int spreadingFactor, uint32_t bandwidthHz)
{
    const double symbolMs = std::ldexp(1.0, spreadingFactor) * 1000.0 / bandwidthHz;
    return symbolMs >= 16.0;
}

/// How long `size` bytes take on air: Semtech's formula (SX1262 datasheet
/// 6.1.4), explicit header and CRC on, as every Deki radio sends.
inline uint32_t LoRaTimeOnAirMs(int spreadingFactor, uint32_t bandwidthHz, int codingRate, int preambleLength,
                                size_t size)
{
    const int sf = spreadingFactor;
    const double symbolMs = std::ldexp(1.0, sf) * 1000.0 / bandwidthHz;
    const int de = LowDataRateOptimize(sf, bandwidthHz) ? 1 : 0;
    const double bits = 8.0 * static_cast<double>(size) - 4.0 * sf + 28.0 + 16.0;
    const double perBlock = 4.0 * (sf - 2 * de);
    const double payloadSymbols = 8.0 + std::max(std::ceil(bits / perBlock) * codingRate, 0.0);
    const double preambleSymbols = preambleLength + 4.25;
    return static_cast<uint32_t>(std::ceil((preambleSymbols + payloadSymbols) * symbolMs));
}

/// The duty cycle, counted from the start of a send: a packet of T on air at
/// d% is followed by T * (100 / d - 1) of silence, T * 100 / d in all.
class LoRaDutyCycle
{
public:
    /// A send of `airtimeMs` started at `nowMs`.
    void Started(uint32_t nowMs, uint32_t airtimeMs, float dutyCyclePercent)
    {
        const float duty = std::clamp(dutyCyclePercent, 0.01f, 100.0f);
        m_NextAllowedMs = nowMs + static_cast<uint32_t>(std::ceil(airtimeMs * 100.0f / duty));
        m_HaveSent = true;
    }

    /// 0 when the duty cycle allows the next send at `nowMs`.
    uint32_t MillisecondsLeft(uint32_t nowMs) const
    {
        if (!m_HaveSent)
        {
            return 0;
        }
        const int32_t left = static_cast<int32_t>(m_NextAllowedMs - nowMs);
        return left > 0 ? static_cast<uint32_t>(left) : 0;
    }

private:
    uint32_t m_NextAllowedMs = 0;
    bool m_HaveSent = false;
};

}  // namespace DekiLora
