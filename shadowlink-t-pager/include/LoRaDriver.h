#pragma once

#include "ShadowLink.h"

namespace shadowlink {

class LoRaDriver : public ILoRaDriver {
public:
    LoRaDriver();
    virtual ~LoRaDriver() = default;

    void setRegion(const std::string& region_code) override;
    bool setTxPower(float dbm) override;
    void initialize(uint64_t freq_hz) override;
    bool sendPacket(const std::string& nextHopId, const std::string& data) override;
    std::string receivePacket() override;
    void setTestMode(bool enabled) override;
    RegionRegulation currentRegulation() const override;
    float currentTxPowerDbm() const override;

private:
    float current_tx_power_dbm;
};

} // namespace shadowlink
