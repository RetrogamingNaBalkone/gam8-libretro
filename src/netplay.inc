// SPDX-License-Identifier: GPL-2.0-or-later
// Both peers clock the same pair. The wire carries input, so the games'
// byte and interrupt timing stays independent of network latency.
enum { INPUT_DELAY = 6, INPUT_WINDOW = 16, NO_PEER = UINT16_MAX };
static struct {
    retro_netpacket_send_t send;
    uint16_t peer;
    unsigned side, hello_retry;
    uint32_t frame, sent, received;
    uint8_t input[2][INPUT_WINDOW];
    bool reset[2][INPUT_WINDOW];
    bool hello_sent, hello_received, started, mismatch, reset_requested;
} link_net;

static void reset_net_peer(uint16_t peer)
{
    link_net.peer = peer;
    link_net.frame = 0;
    link_net.hello_retry = 0;
    link_net.sent = link_net.received = INPUT_DELAY;
    memset(link_net.input, 255, sizeof(link_net.input));
    memset(link_net.reset, 0, sizeof(link_net.reset));
    link_net.hello_sent = link_net.hello_received = link_net.started = false;
    link_net.mismatch = link_net.reset_requested = false;
}

static void RETRO_CALLCONV net_start(uint16_t id, retro_netpacket_send_t send,
                                    retro_netpacket_poll_receive_t receive)
{
    (void)receive;
    link_net.send = send;
    link_net.side = id != 0;
    reset_net_peer(id ? 0 : NO_PEER);
}

static bool RETRO_CALLCONV net_connected(uint16_t id)
{
    if (link_net.peer != NO_PEER)
        return false;
    reset_net_peer(id);
    return true;
}

static void net_keep_local_machine(void)
{
    if (link_net.started && link_net.side) {
        machines[0] = machines[1];
        machine_rebuild_timing(&machine);
    }
    machine.link_clocks = machine.link_ready = machine.link_in = 0;
    machine.cpu.nmi_pending = 0;
}

static void RETRO_CALLCONV net_disconnected(uint16_t id)
{
    if (id == link_net.peer) {
        net_keep_local_machine();
        reset_net_peer(NO_PEER);
    }
}

static void RETRO_CALLCONV net_stop(void)
{
    if (link_net.send)
        net_keep_local_machine();
    reset_net_peer(NO_PEER);
    link_net.send = NULL;
}

static void net_word(uint8_t *bytes, uint32_t value)
{
    for (unsigned i = 0; i < 4; ++i)
        bytes[i] = (uint8_t)(value >> (8 * i));
}

static uint32_t net_read_word(const uint8_t *bytes)
{
    return bytes[0] | (uint32_t)bytes[1] << 8 |
           (uint32_t)bytes[2] << 16 | (uint32_t)bytes[3] << 24;
}

static void RETRO_CALLCONV net_poll(void)
{
    if (!cart || !link_net.send || link_net.peer == NO_PEER)
        return;
    // RetroArch calls poll after promoting the client from spectator to player.
    // A packet sent earlier from retro_run can reach the host before promotion.
    if (link_net.hello_sent && (link_net.hello_received || link_net.mismatch ||
                               ++link_net.hello_retry < INPUT_WINDOW))
        return;
    uint8_t hello[10] = {0};
    net_word(hello + 1, cart_id);
    net_word(hello + 5, bios_id);
    hello[9] = (uint8_t)state_version;
    link_net.hello_sent = true;
    link_net.hello_retry = 0;
    link_net.send(RETRO_NETPACKET_RELIABLE | RETRO_NETPACKET_FLUSH_HINT,
                  hello, sizeof(hello), link_net.peer);
}

static void RETRO_CALLCONV net_receive(const void *data, size_t size, uint16_t id)
{
    if (!cart || id != link_net.peer || link_net.mismatch)
        return;
    const uint8_t *bytes = (const uint8_t *)data;
    if (size == 10 && bytes[0] == 0) {
        if (net_read_word(bytes + 1) != cart_id || net_read_word(bytes + 5) != bios_id ||
            bytes[9] != state_version) {
            link_net.mismatch = true;
            error_message("Gam8 link requires matching cartridge, BIOS and cartridge board.");
            return;
        }
        link_net.hello_received = true;
    } else if (size == 7 && bytes[0] == 1 && link_net.hello_received && bytes[6] <= 1) {
        uint32_t frame = net_read_word(bytes + 1);
        if (frame == link_net.received && frame - link_net.frame < INPUT_WINDOW) {
            unsigned index = frame % INPUT_WINDOW;
            link_net.input[1 - link_net.side][index] = bytes[5];
            link_net.reset[1 - link_net.side][index] = bytes[6];
            ++link_net.received;
        }
    }
}

static const struct retro_netpacket_callback net_callbacks = {
    net_start, net_receive, net_stop, net_poll, net_connected, net_disconnected, "gam8-link-1"
};

static bool net_waiting_for_frame(uint8_t joy)
{
    const int flags = RETRO_NETPACKET_RELIABLE | RETRO_NETPACKET_FLUSH_HINT;
    if (!link_net.hello_sent || !link_net.hello_received)
        return true;
    if (!link_net.started) {
        machine_power(&machines[0], &cartridge);
        machine_power(&machines[1], &cartridge);
        reset_history = true;
        link_net.started = true;
        if (logger)
            logger(RETRO_LOG_INFO, "Gam8 link connected as player %u.\n", link_net.side + 1);
    }
    uint32_t extra = link_net.sent - link_net.frame;
    if (extra <= INPUT_DELAY) {
        uint8_t packet[7] = {1};
        net_word(packet + 1, link_net.sent);
        packet[5] = joy;
        packet[6] = link_net.reset_requested;
        unsigned index = link_net.sent % INPUT_WINDOW;
        link_net.input[link_net.side][index] = joy;
        link_net.reset[link_net.side][index] = link_net.reset_requested;
        link_net.reset_requested = false;
        ++link_net.sent;
        link_net.send(flags, packet, sizeof(packet), link_net.peer);
    }
    if (link_net.frame == link_net.received)
        return true;
    unsigned index = link_net.frame++ % INPUT_WINDOW;
    if (link_net.reset[0][index] || link_net.reset[1][index]) {
        machine_reset(&machines[0]);
        machine_reset(&machines[1]);
        reset_history = true;
    }
    machines[0].joy = link_net.input[0][index];
    machines[1].joy = link_net.input[1][index];
    return false;
}
