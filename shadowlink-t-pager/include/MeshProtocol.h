#pragma once
#include "ShadowLink.h"
#include <cstdint>
#include <vector>
#include <map>
#include <memory>

namespace shadowlink {

// Encryption and key management
struct KeyPair {
    std::vector<uint8_t> private_key;  // 32 bytes for Curve25519
    std::vector<uint8_t> public_key;   // 32 bytes for Curve25519
};

struct EncryptedHop {
    std::vector<uint8_t> next_hop_pubkey;  // Public key of next hop
    std::vector<uint8_t> encrypted_routing_info;  // Encrypted: next_hop_id + remaining_route
    std::vector<uint8_t> nonce;  // 24 bytes for NaCl
};

struct OnionPacket {
    std::vector<EncryptedHop> encrypted_hops;  // Layered encryption for each hop
    std::vector<uint8_t> encrypted_payload;    // Final payload encrypted for destination
    std::vector<uint8_t> payload_nonce;        // Nonce for payload encryption
};

// Meshtastic protocol definitions (simplified - based on public key routing)
namespace meshtastic {
    enum class PacketType : uint32_t {
        POSITION = 1,
        TEXT_MESSAGE = 3,
        NODEINFO = 4,
        ROUTING = 5,
        PRIVATE_APP = 256
    };

    struct PublicKey {
        std::vector<uint8_t> key_bytes; // 32-byte Curve25519 public key
        std::string to_hex() const;
        static PublicKey from_hex(const std::string& hex);
    };

    struct MeshtasticPacket {
        uint32_t id;
        PublicKey from_key;
        PublicKey to_key;
        PacketType type;
        std::vector<uint8_t> payload;
        uint8_t hop_limit;
        uint8_t hop_start;
        bool want_ack;
        uint32_t rx_time;
        std::vector<PublicKey> via_path; // Routing path using public keys

        std::string serialize() const;
        static MeshtasticPacket deserialize(const std::string& data);
    };
}

// Meshcore protocol definitions (fork of Meshtastic with extended features)
namespace meshcore {
    enum class CorePacketType : uint8_t {
        POSITION = 1,
        TEXT = 2,
        TELEMETRY = 3,
        ROUTING = 4,
        ADMIN = 5,
        ENCRYPTION_KEY_EXCHANGE = 10,
        PRIVATE = 255
    };

    using PublicKey = meshtastic::PublicKey; // Reuse Meshtastic key format

    struct MeshcorePacket {
        uint32_t packet_id;
        PublicKey sender_key;
        PublicKey dest_key;
        CorePacketType type;
        std::vector<uint8_t> encrypted_payload;
        std::vector<uint8_t> signature; // Ed25519 signature
        uint8_t ttl;
        uint8_t priority;
        std::vector<PublicKey> route_path;
        uint32_t timestamp;

        std::string serialize() const;
        static MeshcorePacket deserialize(const std::string& data);
    };
}

// Protocol translation and bridging
class MeshProtocolBridge {
public:
    MeshProtocolBridge();
    ~MeshProtocolBridge() = default;

    // Key management
    void register_public_key(const std::string& node_id, const std::vector<uint8_t>& public_key);
    void register_meshtastic_key(const std::string& node_id, const meshtastic::PublicKey& key);
    void register_meshcore_key(const std::string& node_id, const meshcore::PublicKey& key);
    
    std::vector<uint8_t> get_public_key(const std::string& node_id) const;
    std::string lookup_node_id(const std::vector<uint8_t>& public_key) const;

    // Protocol conversion
    meshtastic::MeshtasticPacket shadowlink_to_meshtastic(const ShadowlinkPacket& sl_packet);
    meshcore::MeshcorePacket shadowlink_to_meshcore(const ShadowlinkPacket& sl_packet);
    
    ShadowlinkPacket meshtastic_to_shadowlink(const meshtastic::MeshtasticPacket& mt_packet);
    ShadowlinkPacket meshcore_to_shadowlink(const meshcore::MeshcorePacket& mc_packet);

    // Routing across protocols
    bool should_bridge_to_meshtastic(const ShadowlinkPacket& packet) const;
    bool should_bridge_to_meshcore(const ShadowlinkPacket& packet) const;
    
    // Protocol detection
    enum class ProtocolType { SHADOWLINK, MESHTASTIC, MESHCORE, UNKNOWN };
    ProtocolType detect_protocol(const std::string& raw_data) const;

    // Multi-protocol routing
    struct RouteInfo {
        std::string dest_node_id;
        ProtocolType protocol;
        std::vector<std::string> path;
        float quality_score;
    };
    
    std::vector<RouteInfo> find_routes(const std::string& dest_id, const std::string& src_id);

    // Helper methods (public for use by MultiProtocolNode)
    std::string bytes_to_hex(const std::vector<uint8_t>& bytes) const;
    std::vector<uint8_t> hex_to_bytes(const std::string& hex) const;

    // Encryption and key management
    KeyPair generate_keypair();
    std::vector<uint8_t> compute_shared_secret(const std::vector<uint8_t>& my_private_key,
                                                const std::vector<uint8_t>& their_public_key);
    std::vector<uint8_t> encrypt_data(const std::vector<uint8_t>& plaintext,
                                       const std::vector<uint8_t>& shared_secret,
                                       const std::vector<uint8_t>& nonce);
    std::vector<uint8_t> decrypt_data(const std::vector<uint8_t>& ciphertext,
                                       const std::vector<uint8_t>& shared_secret,
                                       const std::vector<uint8_t>& nonce);
    std::vector<uint8_t> generate_nonce();

    // Onion routing (layered encryption)
    OnionPacket create_onion_packet(const std::string& payload,
                                     const std::vector<std::string>& route_node_ids,
                                     const std::string& dest_id,
                                     const std::vector<uint8_t>& sender_private_key);
    
    struct OnionPeelResult {
        bool success;
        std::string next_hop_id;
        std::vector<uint8_t> remaining_packet;  // Re-encrypted for next hop
        std::vector<uint8_t> decrypted_payload;  // Only populated at destination
        bool is_final_destination;
    };
    
    OnionPeelResult peel_onion_layer(const std::vector<uint8_t>& packet_data,
                                       const std::vector<uint8_t>& my_private_key);

private:
    // Key registry: node_id -> public_key
    std::map<std::string, std::vector<uint8_t>> node_keys_;
    
    // Reverse lookup: public_key_hex -> node_id
    std::map<std::string, std::string> key_to_node_;
    
    // Protocol registry: node_id -> protocol_type
    std::map<std::string, ProtocolType> node_protocols_;
    
    // Bridge routing table: maintain known routes across protocol boundaries
    std::map<std::string, std::vector<RouteInfo>> bridge_routes_;

    // Crypto helpers (stubs - would use libsodium or similar in production)
    std::vector<uint8_t> sign_packet(const std::vector<uint8_t>& data, const std::vector<uint8_t>& private_key);
    bool verify_signature(const std::vector<uint8_t>& data, const std::vector<uint8_t>& signature, const std::vector<uint8_t>& public_key);
};

// Bridge manager for multi-protocol node
class MultiProtocolNode {
public:
    MultiProtocolNode(const std::string& node_id, 
                      ILoRaDriver* radio, 
                      ITimeProvider* time_provider, 
                      ILogger* logger);
    ~MultiProtocolNode() = default;

    // Register node as supporting a protocol
    void enable_meshtastic(bool enabled);
    void enable_meshcore(bool enabled);
    void enable_shadowlink(bool enabled);

    // Process incoming packets from any protocol
    void handle_received_raw(const std::string& raw_data, const std::string& incoming_from_id);
    
    // Send with automatic protocol selection
    void send_to_node(const std::string& dest_id, const std::string& payload, const std::string& priority = "STANDARD");
    
    // Secure routing through intermediate nodes
    void send_secure_routed(const std::string& dest_id,
                           const std::string& payload,
                           const std::vector<std::string>& route_path);

    // Key management
    void import_public_key(const std::string& node_id, const std::string& key_hex, const std::string& protocol_hint = "");
    void set_node_keypair(const KeyPair& keypair);  // Set this node's private/public key
    KeyPair get_node_keypair() const { return node_keypair_; }
    std::vector<uint8_t> get_node_public_key() const { return node_keypair_.public_key; }
    void export_public_keys() const;
    
    // Routing across protocols
    void discover_cross_protocol_routes();
    void update_bridge_route(const std::string& dest, const std::vector<std::string>& path, MeshProtocolBridge::ProtocolType protocol);

    // Node access
    ShadowlinkNode* shadowlink_node() { return shadowlink_node_.get(); }
    MeshProtocolBridge& get_bridge() { return bridge_; }
    std::string get_node_id() const { return node_id_; }
    void log_bridge_stats() const;

private:
    std::string node_id_;
    ILoRaDriver* radio_;
    ITimeProvider* time_;
    ILogger* logger_;

    std::unique_ptr<ShadowlinkNode> shadowlink_node_;
    MeshProtocolBridge bridge_;
    KeyPair node_keypair_;  // This node's encryption keys
    
    bool meshtastic_enabled_ = false;
    bool meshcore_enabled_ = false;
    bool shadowlink_enabled_ = true;

    // Statistics
    uint32_t packets_bridged_meshtastic_ = 0;
    uint32_t packets_bridged_meshcore_ = 0;
    uint32_t packets_shadowlink_native_ = 0;
};

} // namespace shadowlink
