/**
 * File              : ITransport.hpp
 * Author            : Pullak Mohapatra <pullak404@gmail.com>
 * Date              : 08.08.2026
 * Last Modified Date: 08.08.2026
 * Last Modified By  : Pullak Mohapatra <pullak404@gmail.com>
 */

#pragma once
#include <vector>
#include <functional>
#include <cstdint>

namespace hive {

using PeerHandle = uint64_t;

class ITransport {
public:
    virtual ~ITransport() = default;

    virtual void startAdvertising() = 0;
    virtual void startScanning() = 0;
    virtual void stop() = 0;

    virtual void sendTo(PeerHandle peer, const std::vector<uint8_t>& data) = 0;
    virtual void broadcast(const std::vector<uint8_t>& data) = 0;

    // Callbacks the mesh layer registers
    using OnDataReceived = std::function<void(PeerHandle, const std::vector<uint8_t>&)>;
    using OnPeerConnected = std::function<void(PeerHandle)>;
    using OnPeerDisconnected = std::function<void(PeerHandle)>;

    virtual void setOnDataReceived(OnDataReceived cb) = 0;
    virtual void setOnPeerConnected(OnPeerConnected cb) = 0;
    virtual void setOnPeerDisconnected(OnPeerDisconnected cb) = 0;
};

} // namespace hive
