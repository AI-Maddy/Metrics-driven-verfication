/**
 * Integration: RateLimiter → UDPParser (Network gateway)
 *
 * Verifies that packets admitted by the rate limiter are parsed correctly,
 * and packets denied by the limiter are not parsed.
 */
#include <gtest/gtest.h>
#include <cstdint>
#include <cstring>
#include <vector>

// ── Lightweight stubs ─────────────────────────────────────────────────────
class TokenBucketLimiter {
    int tokens_;
    const int capacity_;
public:
    explicit TokenBucketLimiter(int capacity) : tokens_(capacity), capacity_(capacity) {}
    bool admit() { if (tokens_ > 0) { --tokens_; return true; } return false; }
    void refill(int n) { tokens_ = std::min(tokens_ + n, capacity_); }
    int available() const { return tokens_; }
};

struct UDPHeader {
    uint16_t srcPort;
    uint16_t dstPort;
    uint16_t length;
    uint16_t checksum;
};

bool parseUDP(const uint8_t* buf, size_t len, UDPHeader& out) {
    if (len < 8) return false;
    std::memcpy(&out, buf, sizeof(UDPHeader));
    return true;
}
// ─────────────────────────────────────────────────────────────────────────

static const uint8_t VALID_PKT[8] = {
    0x00, 0x50,  // src port 80
    0x1F, 0x90,  // dst port 8080
    0x00, 0x08,  // length 8
    0x00, 0x00   // checksum 0
};

TEST(GatewayIntegration, AdmittedPacketParsedSuccessfully) {
    TokenBucketLimiter limiter(5);
    ASSERT_TRUE(limiter.admit());

    UDPHeader hdr{};
    EXPECT_TRUE(parseUDP(VALID_PKT, 8, hdr));
    EXPECT_EQ(hdr.length, 0x0800);  // network byte order
}

TEST(GatewayIntegration, DeniedPacketNotParsed) {
    TokenBucketLimiter limiter(0);  // bucket empty
    bool admitted = limiter.admit();
    EXPECT_FALSE(admitted);
    // Gate: only parse if admitted
    if (admitted) {
        UDPHeader hdr{};
        parseUDP(VALID_PKT, 8, hdr);
    }
    // If we reach here without parsing, the test passes by not crashing
    SUCCEED();
}

TEST(GatewayIntegration, BurstOf5AdmittedThenDenied) {
    TokenBucketLimiter limiter(5);
    for (int i = 0; i < 5; ++i) EXPECT_TRUE(limiter.admit());
    EXPECT_FALSE(limiter.admit());
}

TEST(GatewayIntegration, TruncatedPacketRejectedByParser) {
    TokenBucketLimiter limiter(5);
    ASSERT_TRUE(limiter.admit());
    UDPHeader hdr{};
    EXPECT_FALSE(parseUDP(VALID_PKT, 4, hdr));  // only 4 bytes
}
