#pragma once
//
//
//
#include "lwip/ip4_addr.h"
#include "lwip/apps/mdns.h"
#include "lwip/init.h"
#include "lwip/apps/httpd.h"

#include <cstdint>
#include <string>
#include <sstream>
#include <iomanip>
#include <iostream>

class cyw43_arch_lwip_guard
{
public:
    cyw43_arch_lwip_guard()
    {
        cyw43_arch_lwip_begin();
    }

    ~cyw43_arch_lwip_guard()
    {
        cyw43_arch_lwip_end();
    }
};

inline std::string IptoStr(const ip4_addr &addr)
{
//    char buffer[16];
//    strncpy(buffer,ip4addr_ntoa(&addr),sizeof buffer);
//    return buffer;
    return ip4addr_ntoa(&addr);
}

std::string MACtoString(const uint8_t MACbuffer[6], bool delim=true) // buffer should be [6] but we cant check :(
{
    // ASSUMES MACbuffer is uint8_t[6]
    std::stringstream ss;
    auto p=MACbuffer;
    for (auto i = 0; i<6; ++i,++p)
    {
        ss << std::setw(2) << std::hex << (uint32_t)*p;
        if (delim && i < 5) ss << ':';
    }
    return ss.str();
}

std::string MACtoString(const int idx, bool delim = true)
{
    uint8_t macbuffer[6];
    cyw43_hal_get_mac(0, macbuffer);
    return MACtoString(macbuffer, delim);
}
