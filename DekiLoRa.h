#pragma once

#include <string>

#include "ILoRaRadio.h"

namespace DekiLora
{

/// Whether the game has a radio, and why not.
enum class LoRaStatus
{
    /// No radio: the board has none, it did not answer, or the project does
    /// not start one.
    NoRadio,
    /// GetCurrent() is the radio.
    Ready,
    /// The device has a radio, but something else holds it: on Tactility,
    /// its mesh (Meshtastic or MeshCore) while it is on. GetBusyOwner() names
    /// the holder. The radio becomes the game's, and the status Ready, once it
    /// is let go, as when the user turns the mesh off.
    Busy,
};

/// Holds the active LoRa radio.
///
/// A SetupComponent in the boot scene (SX1262LoRaComponent, or on Tactility
/// TactilityLoRaSetup from deki-tactility-integration) registers it during
/// Setup(). Game code reaches it through GetCurrent(), which is nullptr on a
/// board without one; GetStatus() says why.
class DekiLoRa
{
public:
    /// Makes `radio` the current one: the status is Ready, or NoRadio for
    /// nullptr.
    static void SetCurrent(ILoRaRadio* radio);
    static ILoRaRadio* GetCurrent();

    /// No current radio, because `owner` holds the device's.
    static void SetBusy(const char* owner);

    static LoRaStatus GetStatus();

    /// Who holds the radio when the status is Busy, as the system names it
    /// ("mesh" for Tactility's mesh). Empty otherwise.
    static const char* GetBusyOwner();

private:
    static ILoRaRadio* s_Current;
    static LoRaStatus s_Status;
    static std::string s_BusyOwner;
};

}  // namespace DekiLora
