#pragma once
#include "ShadowLink.h"

// --- APPLICATION CONFIG ---
// Application-specific constants; prefer to use types from ShadowLink.h
inline constexpr uint64_t APP_LORA_FREQUENCY = shadowlink::LORA_FREQUENCY;
inline constexpr size_t APP_MAX_PACKET_SIZE = shadowlink::MAX_PACKET_SIZE;
inline constexpr unsigned long APP_RETRY_TIMEOUT_MS = shadowlink::RETRY_TIMEOUT_MS;
inline constexpr int APP_RETRY_LIMIT = shadowlink::RETRY_LIMIT;
inline constexpr shadowlink::ms_t APP_HEARTBEAT_INTERVAL_MS = shadowlink::HEARTBEAT_INTERVAL_MS;
inline constexpr shadowlink::ms_t APP_NEIGHBOR_TIMEOUT_MS = shadowlink::NEIGHBOR_TIMEOUT_MS;
inline constexpr shadowlink::ms_t APP_IDLE_TIMEOUT_MS = shadowlink::IDLE_TIMEOUT_MS;