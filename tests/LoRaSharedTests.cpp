// What every radio shares: the status game code reads (DekiLoRa), and the
// airtime and duty cycle both drivers count with (LoRaAirtime.h).

#include <gtest/gtest.h>

#include "DekiLoRa.h"
#include "LoRaAirtime.h"

using namespace DekiLora;

namespace
{

// A radio that is only there to be registered.
class StubRadio : public ILoRaRadio
{
public:
    bool Send(const uint8_t*, size_t) override { return false; }
    bool IsSending() const override { return false; }
    uint32_t MillisecondsUntilCanSend() const override { return 0; }
    uint32_t TimeOnAirMs(size_t) const override { return 0; }
    bool Receive(LoRaPacket&) override { return false; }
    LoRaSettings Settings() const override { return {}; }
    uint32_t PacketsSent() const override { return 0; }
    uint32_t PacketsReceived() const override { return 0; }
    uint32_t PacketsCorrupt() const override { return 0; }
};

class LoRaStatusTest : public ::testing::Test
{
protected:
    void TearDown() override { DekiLoRa::SetCurrent(nullptr); }
};

}  // namespace

TEST_F(LoRaStatusTest, WithoutARadioTheStatusIsNoRadio)
{
    DekiLoRa::SetCurrent(nullptr);
    EXPECT_EQ(DekiLoRa::GetStatus(), LoRaStatus::NoRadio);
    EXPECT_STREQ(DekiLoRa::GetBusyOwner(), "");
}

TEST_F(LoRaStatusTest, ARegisteredRadioIsReady)
{
    StubRadio radio;
    DekiLoRa::SetCurrent(&radio);
    EXPECT_EQ(DekiLoRa::GetStatus(), LoRaStatus::Ready);
    EXPECT_EQ(DekiLoRa::GetCurrent(), &radio);
}

TEST_F(LoRaStatusTest, ARadioHeldElsewhereIsBusyWithItsHolder)
{
    StubRadio radio;
    DekiLoRa::SetCurrent(&radio);
    DekiLoRa::SetBusy("mesh");
    EXPECT_EQ(DekiLoRa::GetStatus(), LoRaStatus::Busy);
    EXPECT_EQ(DekiLoRa::GetCurrent(), nullptr);
    EXPECT_STREQ(DekiLoRa::GetBusyOwner(), "mesh");
}

TEST_F(LoRaStatusTest, GettingTheRadioBackClearsTheHolder)
{
    StubRadio radio;
    DekiLoRa::SetBusy("mesh");
    DekiLoRa::SetCurrent(&radio);
    EXPECT_EQ(DekiLoRa::GetStatus(), LoRaStatus::Ready);
    EXPECT_STREQ(DekiLoRa::GetBusyOwner(), "");
}

TEST(LoRaAirtime, TimeOnAirMatchesSemtechsCalculator)
{
    // Semtech's LoRa calculator: SF7, 125 kHz, 4/5, preamble 8, explicit
    // header, CRC on, 16 bytes: 51.5 ms.
    EXPECT_EQ(LoRaTimeOnAirMs(7, 125000, 5, 8, 16), 52u);
}

TEST(LoRaAirtime, LowDataRateOptimisationStartsAtSixteenMillisecondSymbols)
{
    EXPECT_FALSE(LowDataRateOptimize(10, 125000));  // 8.2 ms
    EXPECT_TRUE(LowDataRateOptimize(11, 125000));   // 16.4 ms
    EXPECT_FALSE(LowDataRateOptimize(11, 250000));  // 8.2 ms
}

TEST(LoRaDutyCycle, NothingSentMeansNoWait)
{
    LoRaDutyCycle duty;
    EXPECT_EQ(duty.MillisecondsLeft(1000), 0u);
}

TEST(LoRaDutyCycle, OnePercentWaitsAHundredTimesTheAirtimeFromTheStart)
{
    LoRaDutyCycle duty;
    duty.Started(1000, 50, 1.0f);
    EXPECT_EQ(duty.MillisecondsLeft(1000), 5000u);
    EXPECT_EQ(duty.MillisecondsLeft(3000), 3000u);
    EXPECT_EQ(duty.MillisecondsLeft(6000), 0u);
}

TEST(LoRaDutyCycle, TheWaitSurvivesTheClockWrapping)
{
    LoRaDutyCycle duty;
    duty.Started(0xFFFFFF00u, 50, 1.0f);
    EXPECT_EQ(duty.MillisecondsLeft(0x00000100u), 5000u - 0x200u);
}
