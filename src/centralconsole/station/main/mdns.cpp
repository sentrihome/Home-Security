#include "mdns.h"

// Espressif's mDNS API. Our wrapper is ALSO named mdns.h, so a bare
// #include "mdns.h" here would resolve to *our* header, not the component's.
// Pull the component header by its (stable) managed_components path to
// disambiguate, so we use the real declarations and types (esp_err_t,
// mdns_txt_item_t, esp_ip4_addr_t) rather than redeclaring them.
#include "../managed_components/espressif__mdns/include/mdns.h"

#include "esp_log.h"
#include "esp_err.h"

static const char *TAG = "mdns";

mdns_s mdns;

void mdns_s::init(const std::string &hostname)
{
    if (_initialized)
        return;

    if (hostname.empty())
    {
        ESP_LOGE(TAG, "empty hostname, not initialised");
        return;
    }

    // With CONFIG_MDNS_PREDEF_NETIF_STA=y this attaches to the STA interface
    // automatically once it has an IP, so this is the canonical spot (inside the
    // IP_EVENT_STA_GOT_IP handler) to bring it up.
    esp_err_t err = mdns_init();
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "mdns_init failed: %s", esp_err_to_name(err));
        return;
    }

    // Hostname is required for any A/AAAA resolution (and for advertising).
    err = mdns_hostname_set(hostname.c_str());
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "mdns_hostname_set failed: %s", esp_err_to_name(err));
        return;
    }

    // Human-readable name for service browsers; optional but cheap.
    err = mdns_instance_name_set("Home Security Console");
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "mdns_instance_name_set failed: %s", esp_err_to_name(err));
        return;
    }

    _initialized = true;
    ESP_LOGI(TAG, "mDNS up as %s.local", hostname.c_str());
}

void mdns_s::add_service(const std::string &service_type, const std::string &proto, uint16_t port)
{
    if (!_initialized)
    {
        ESP_LOGE(TAG, "add_service before init");
        return;
    }

    // NULL instance name => use the global instance name / hostname.
    esp_err_t err = mdns_service_add(NULL, service_type.c_str(), proto.c_str(), port, NULL, 0);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "mdns_service_add failed: %s", esp_err_to_name(err));
    }
    else
    {
        ESP_LOGI(TAG, "service advertised: %s.%s port %u", service_type.c_str(), proto.c_str(), port);
    }
}

bool mdns_s::resolve(const std::string &hostname, esp_ip4_addr_t *out, uint32_t timeout_ms)
{
    if (!_initialized || out == NULL)
        return false;

    esp_err_t err = mdns_query_a(hostname.c_str(), timeout_ms, out);
    return err == ESP_OK;
}

void mdns_s::deinit()
{
    if (!_initialized)
        return;

    mdns_free();
    _initialized = false;
    ESP_LOGI(TAG, "mDNS stopped");
}
