#include <catch2/catch_all.hpp>
#include "ShadowLink.h"
#include "mocks/MockLoRaDriver.h"
#include "mocks/MockTimeProvider.h"
#include "mocks/MockLogger.h"
#include <memory>

using namespace shadowlink;

struct TestFixture {
    std::unique_ptr<MockLoRaDriver> mock_radio;
    std::unique_ptr<MockTimeProvider> mock_time;
    std::unique_ptr<MockLogger> mock_logger;
    std::unique_ptr<ShadowlinkNode> node;
    TestFixture() {
        mock_radio = std::make_unique<MockLoRaDriver>();
        mock_time = std::make_unique<MockTimeProvider>();
        mock_logger = std::make_unique<MockLogger>();
        node = std::make_unique<ShadowlinkNode>("test_node", mock_radio.get(), mock_time.get(), mock_logger.get());
    }
    ~TestFixture() {
        // unique_ptr automatically release resources
    }
};

TEST_CASE("AddNeighbor", "[node]") {
    TestFixture f;
    f.node->add_neighbor("neighbor_1", "pub_key_1", 0.9f);
    REQUIRE(f.node->has_neighbor("neighbor_1"));
}

TEST_CASE("RemoveNeighbor", "[node]") {
    TestFixture f;
    f.node->add_neighbor("neighbor_1", "pub_key_1", 0.9f);
    f.node->remove_neighbor("neighbor_1");
    REQUIRE_FALSE(f.node->has_neighbor("neighbor_1"));
}

TEST_CASE("EnqueuePacket", "[node]") {
    TestFixture f;
    ShadowlinkPacket packet;
    packet.packet_id = "packet_1";
    f.node->enqueue_packet(packet, "neighbor_1");
    f.mock_radio->clearCalls();
    f.node->process_queue();
    REQUIRE(f.mock_radio->calls().size() == 1);
    CHECK(f.mock_radio->calls().front().first == "neighbor_1");
}

TEST_CASE("ProcessQueue", "[node]") {
    TestFixture f;
    ShadowlinkPacket packet;
    packet.packet_id = "packet_1";
    f.node->enqueue_packet(packet, "neighbor_1");
    f.mock_radio->clearCalls();
    f.node->process_queue();
    REQUIRE(f.mock_radio->calls().size() == 1);
    CHECK(f.mock_radio->calls().front().first == "neighbor_1");
}

TEST_CASE("SendHeartbeat", "[node]") {
    TestFixture f;
    f.mock_time->setNow(HEARTBEAT_INTERVAL_MS + 1);
    f.mock_radio->clearCalls();
    f.node->send_heartbeat();
    REQUIRE(f.mock_radio->calls().size() == 1);
    CHECK(f.mock_radio->calls().front().first == "BROADCAST");
}

TEST_CASE("HandleReceivedPacket", "[node]") {
    TestFixture f;
    ShadowlinkPacket incoming;
    incoming.packet_id = "p1";
    incoming.sender_id = "neighbor_1";
    incoming.packet_type = "FLOOD";
    std::string serialized = incoming.serialize();
    f.mock_radio->clearCalls();
    f.node->handle_received_packet(serialized, "neighbor_1");
    f.node->process_queue();
    REQUIRE(f.mock_radio->calls().size() == 1);
    CHECK(f.mock_radio->calls().front().second.find("p1") != std::string::npos);
}

TEST_CASE("LearnPathAndCalculateScore", "[node]") {
    TestFixture f;
    f.node->add_neighbor("n1", "pk1", 0.5f);
    f.node->add_neighbor("n2", "pk2", 0.9f);
    std::vector<std::string> path = {"n1", "n2"};
    f.node->learn_path("destA", path);
    auto cache = f.node->path_cache();
    REQUIRE(cache.find("destA") != cache.end());
    float score = f.node->calculate_path_score(path);
    CHECK(score == Catch::Approx((0.5f + 0.9f) / 2.0f));
}

TEST_CASE("ProcessQueueSendFailure", "[node][radio]") {
    TestFixture f;
    ShadowlinkPacket packet;
    packet.packet_id = "p_fail";
    f.node->enqueue_packet(packet, "neighbor_1");
    f.mock_radio->setSendReturn(false); // simulate failure
    f.node->process_queue();
    // Because send failed, queue should still have the item (no calls registered)
    // Mock records the attempted send call even if it returns false; verify a send was attempted
    REQUIRE(f.mock_radio->calls().size() == 1);
    // Now allow successful send and ensure it gets removed and call is registered
    f.mock_radio->setSendReturn(true);
    f.node->process_queue();
    REQUIRE(f.mock_radio->calls().size() == 2);
}

TEST_CASE("SerializationRoundTrip", "[packet][serialization]") {
    ShadowlinkPacket p;
    p.packet_id = "s1";
    p.sender_id = "s";
    p.dest_id = "d";
    p.encrypted_data = "hello";
    p.signature = "sig";
    p.packet_type = "DIRECT";
    p.priority = "EMERGENCY";
    p.ttl = 3;
    p.seq_num = 42;
    p.path_history = {"a","b","c"};
    std::string serialized = p.serialize();
    ShadowlinkPacket p2 = ShadowlinkPacket::deserialize(serialized);
    REQUIRE(p2.packet_id == p.packet_id);
    REQUIRE(p2.sender_id == p.sender_id);
    REQUIRE(p2.dest_id == p.dest_id);
    REQUIRE(p2.encrypted_data == p.encrypted_data);
    REQUIRE(p2.signature == p.signature);
    REQUIRE(p2.packet_type == p.packet_type);
    REQUIRE(p2.priority == p.priority);
    REQUIRE(p2.ttl == p.ttl);
    REQUIRE(p2.seq_num == p.seq_num);
    REQUIRE(p2.path_history == p.path_history);
}

TEST_CASE("NeighborTimeouts", "[node][neighbor]") {
    TestFixture f;
    f.node->add_neighbor("n1", "pk1", 0.5f);
    // Advance time beyond neighbor timeout
    f.mock_time->setNow(NEIGHBOR_TIMEOUT_MS + 1);
    f.node->check_neighbor_timeouts();
    REQUIRE(!f.node->has_neighbor("n1"));
}

// Catch2 provides main; no need for custom main.