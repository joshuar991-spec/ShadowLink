#pragma once
#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include <algorithm>
#include <sstream>

namespace shadowlink {

using ms_t = uint64_t;

// --- CONFIG ---
inline constexpr uint64_t LORA_FREQUENCY = 915000000ULL;
inline constexpr size_t MAX_PACKET_SIZE = 250;
inline constexpr unsigned long RETRY_TIMEOUT_MS = 2000;
inline constexpr int RETRY_LIMIT = 3;
inline constexpr ms_t HEARTBEAT_INTERVAL_MS = 10000;
inline constexpr ms_t NEIGHBOR_TIMEOUT_MS = 30000;
inline constexpr ms_t IDLE_TIMEOUT_MS = 60000;

// --- REGULATORY STRUCT ---
struct RegionRegulation {
    std::string code;
    uint64_t min_freq_hz;
    uint64_t max_freq_hz;
    float max_tx_power_dbm;
    float duty_cycle_percent;
    bool lbt_required;
};

// --- LOG / TIME / RADIO INTERFACES ---
class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const std::string& msg) = 0;
};

class ITimeProvider {
public:
    virtual ~ITimeProvider() = default;
    virtual ms_t now_ms() const = 0;
};

class ILoRaDriver {
public:
    virtual ~ILoRaDriver() = default;
    virtual void setRegion(const std::string& region_code) = 0;
    virtual bool setTxPower(float dbm) = 0;
    virtual void initialize(uint64_t freq_hz) = 0;
    virtual bool sendPacket(const std::string& nextHopId, const std::string& data) = 0;
    virtual std::string receivePacket() = 0;
    virtual void setTestMode(bool enabled) = 0;
    virtual RegionRegulation currentRegulation() const = 0;
    virtual float currentTxPowerDbm() const = 0;
};

// --- PACKET STRUCTS ---
struct ShadowlinkPacket {
    std::string packet_id;
    std::string sender_id;
    std::string dest_id;
    std::string encrypted_data;
    std::string signature;
    std::string packet_type; // FLOOD, DIRECT, ACK, HEARTBEAT
    std::vector<std::string> path_history;
    std::string public_payload;
    std::string priority = "STANDARD";
    int ttl = 1;
    int seq_num = 0;

    std::string serialize() const {
        std::ostringstream os;
        std::string path_str;
        for (const auto& hop : path_history) {
            if (!path_str.empty()) path_str += ",";
            path_str += hop;
        }
        os << packet_id << "|" << sender_id << "|" << dest_id << "|"
           << encrypted_data << "|" << signature << "|" << packet_type << "|"
           << priority << "|" << ttl << "|" << seq_num << "|" << path_str;
        return os.str();
    }

    static ShadowlinkPacket deserialize(const std::string& data) {
        ShadowlinkPacket p;
        if (data.empty()) return p;
        std::vector<std::string> parts;
        size_t pos = 0;
        while (true) {
            size_t next = data.find('|', pos);
            if (next == std::string::npos) {
                parts.push_back(data.substr(pos));
                break;
            }
            parts.push_back(data.substr(pos, next - pos));
            pos = next + 1;
        }
        if (parts.size() > 0) p.packet_id = parts[0];
        if (parts.size() > 1) p.sender_id = parts[1];
        if (parts.size() > 2) p.dest_id = parts[2];
        if (parts.size() > 3) p.encrypted_data = parts[3];
        if (parts.size() > 4) p.signature = parts[4];
        if (parts.size() > 5) p.packet_type = parts[5];
        if (parts.size() > 6) p.priority = parts[6];
        if (parts.size() > 7) {
            try { p.ttl = std::stoi(parts[7]); } catch (...) { p.ttl = 1; }
        } else p.ttl = 1;
        if (parts.size() > 8) {
            try { p.seq_num = std::stoi(parts[8]); } catch (...) { p.seq_num = 0; }
        } else p.seq_num = 0;
        if (parts.size() > 9) {
            const std::string path_str = parts[9];
            size_t pp = 0;
            while (pp < path_str.size()) {
                size_t comma = path_str.find(',', pp);
                if (comma == std::string::npos) {
                    std::string hop = path_str.substr(pp);
                    if (!hop.empty()) p.path_history.push_back(hop);
                    break;
                } else {
                    std::string hop = path_str.substr(pp, comma - pp);
                    if (!hop.empty()) p.path_history.push_back(hop);
                    pp = comma + 1;
                }
            }
        }
        return p;
    }
};

struct OuterPacket {
    std::string next_hop_id;
    std::string sender_id;
    std::string encoded_sl_payload;
    std::string outer_type;
};

struct PendingAck {
    ShadowlinkPacket packet;
    ms_t sent_time = 0;
    int retries = 0;
};

struct QueueItem {
    int priority_value = 2;
    ShadowlinkPacket sl_packet;
    std::string incoming_from_id;
};

// --- PRIORITIES ---
inline const std::map<std::string, int> PRIORITIES = {
    {"EMERGENCY", 1},
    {"ACK", 1},
    {"STANDARD", 2},
    {"BACKGROUND", 3}
};

// --- UTILS ---
inline std::string mock_key_gen(const std::string& id) { return "KEY_" + id; }

// --- SHADOWLINK NODE INTERFACE & DECLARATION ---
class ShadowlinkNode {
public:
    ShadowlinkNode(const std::string& id, ILoRaDriver* radio, ITimeProvider* time_provider, ILogger* logger);
    ~ShadowlinkNode() = default;

    // Node control
    void add_neighbor(const std::string& neighbor_id, const std::string& neighbor_pub_key, float quality);
    void remove_neighbor(const std::string& neighbor_id);
    void check_neighbor_timeouts();

    // Routing & queue
    void enqueue_packet(const ShadowlinkPacket& sl_packet, const std::string& incoming_from_id);
    void process_queue();
    void learn_path(const std::string& dest_id, const std::vector<std::string>& path_to_dest);
    float calculate_path_score(const std::vector<std::string>& path);

    // Reliability & ACK
    void check_timeouts();
    void send_ack(const ShadowlinkPacket& original_packet);

    // Incoming packets
    void handle_received_packet(const std::string& raw_data, const std::string& incoming_from_id);

    // Heartbeat
    void send_heartbeat();

    // Inspectors for tests
    bool has_neighbor(const std::string& id) const;
    const std::vector<std::string>& neighbors() const { return neighbors_; }
    const std::map<std::string, std::pair<std::vector<std::string>, ms_t>>& path_cache() const { return path_cache_; }

    void setLogger(ILogger* logger) { logger_ = logger; }

private:
    std::string node_id_;
    std::string public_key_;
    std::string private_key_;

    ILoRaDriver* radio_;
    ITimeProvider* time_;
    ILogger* logger_;

    std::map<std::string, std::string> peer_public_keys_;
    std::map<std::string, std::pair<std::vector<std::string>, ms_t>> path_cache_;
    std::map<std::string, float> link_scores_;
    std::vector<std::string> neighbors_;
    std::map<std::string, ms_t> last_heard_from_;

    std::vector<QueueItem> transmission_queue_;
    std::map<std::string, PendingAck> pending_acks_;
    std::vector<std::string> seen_packets_;
    ms_t last_heartbeat_sent_ms_ = 0;
};

} // namespace shadowlink