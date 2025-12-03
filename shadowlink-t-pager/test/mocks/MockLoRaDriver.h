#pragma once
#include "ShadowLink.h"
#include <vector>
#include <string>

namespace shadowlink {

class MockLoRaDriver : public ILoRaDriver {
public:
    MockLoRaDriver() : last_freq_hz(0), send_return(true) {}
    void setRegion(const std::string& region_code) override { region = region_code; }
    bool setTxPower(float dbm) override { tx_power_dbm = dbm; return true; }
    void initialize(uint64_t freq_hz) override { last_freq_hz = freq_hz; }
    bool sendPacket(const std::string& nextHopId, const std::string& data) override {
        send_calls.push_back({nextHopId, data});
        return send_return;
    }
    std::string receivePacket() override { if (!received_queue.empty()) { auto v = received_queue.front(); received_queue.erase(received_queue.begin()); return v; } return std::string(); }
    void setTestMode(bool enabled) override { test_mode = enabled; }
    RegionRegulation currentRegulation() const override { return RegionRegulation(); }
    float currentTxPowerDbm() const override { return tx_power_dbm; }

    // Test helpers
    void queueReceive(const std::string& s) { received_queue.push_back(s); }
    const std::vector<std::pair<std::string, std::string>>& calls() const { return send_calls; }
    void clearCalls() { send_calls.clear(); }
    void setSendReturn(bool r) { send_return = r; }

    uint64_t last_freq_hz;
private:
    std::string region;
    float tx_power_dbm = 0.0f;
    std::vector<std::pair<std::string, std::string>> send_calls;
    std::vector<std::string> received_queue;
    bool test_mode = false;
    bool send_return = true;
};

} // namespace shadowlink
