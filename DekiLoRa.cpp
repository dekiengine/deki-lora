#include "DekiLoRa.h"

namespace DekiLora
{

ILoRaRadio* DekiLoRa::s_Current = nullptr;
LoRaStatus DekiLoRa::s_Status = LoRaStatus::NoRadio;
std::string DekiLoRa::s_BusyOwner;

void DekiLoRa::SetCurrent(ILoRaRadio* radio)
{
    s_Current = radio;
    s_Status = radio ? LoRaStatus::Ready : LoRaStatus::NoRadio;
    s_BusyOwner.clear();
}

ILoRaRadio* DekiLoRa::GetCurrent()
{
    return s_Current;
}

void DekiLoRa::SetBusy(const char* owner)
{
    s_Current = nullptr;
    s_Status = LoRaStatus::Busy;
    s_BusyOwner = owner ? owner : "";
}

LoRaStatus DekiLoRa::GetStatus()
{
    return s_Status;
}

const char* DekiLoRa::GetBusyOwner()
{
    return s_BusyOwner.c_str();
}

}  // namespace DekiLora
