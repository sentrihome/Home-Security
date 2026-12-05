#pragma once
#include <string>
#include "esp_netif_ip_addr.h"   // esp_ip4_addr_t (resolve() out-param)

// Thin wrapper over Espressif's mDNS component (espressif/mdns) so the console
// can advertise itself as a `.local` host on the LAN and resolve other hosts by
// name.
//
// Intended use (architecture §16, "Pi<->S3 link"): once the STA interface has an
// IP, call mdns.init() so the Pi can resolve `<hostname>.local`; the reverse
// direction (this device looking up the Pi) is mdns.resolve().
//
// NOTE: this file shares its basename (mdns.h) with the component's own public
// header. The disambiguation lives in mdns.cpp.
class mdns_s
{
public:
    // Call once, after IP_EVENT_STA_GOT_IP. Safe to call repeatedly (e.g. on
    // reconnect): it no-ops if mDNS is already running. `hostname` is the
    // single-label .local name (no ".local", no dots).
    void init(const std::string &hostname);

    // Advertise a DNS-SD service instance in addition to the hostname, e.g.
    // add_service("_http", "_tcp", 80). Not called automatically — only
    // advertise a port that a server actually listens on.
    void add_service(const std::string &service_type, const std::string &proto, uint16_t port);

    // Resolve another host's IPv4 address by its .local name (no ".local" suffix).
    // Returns true and fills *out on success.
    bool resolve(const std::string &hostname, esp_ip4_addr_t *out, uint32_t timeout_ms = 2000);

    // Stop the responder and free everything.
    void deinit();

private:
    bool _initialized = false;
};

extern mdns_s mdns;
