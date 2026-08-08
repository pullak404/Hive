/**
 * File              : MeshMessage.hpp
 * Author            : Pullak Mohapatra <pullak404@gmail.com>
 * Date              : 08.08.2026
 * Last Modified Date: 08.08.2026
 * Last Modified By  : Pullak Mohapatra <pullak404@gmail.com>
 */

#pragma once
#include "transport/ITransport.hpp"
#include "mesh/MeshMessage.hpp"
#include "mesh/MessageCache.hpp"
#include <memory>

namespace hive {

class MeshRouter {
public:
    explicit MeshRouter(std::shared_ptr<ITransport> transport, PeerId selfId);

    void sendMessage(const std::vector<uint8_t>& plaintext, PeerId recipient);
    void sendBroadcast(const std::vector<uint8_t>& plaintext);

    using OnMessageDelivered = std::function<void(const MeshMessage&)>;
    void setOnMessageDelivered(OnMessageDelivered cb);

private:
    void handleIncoming(PeerHandle from, const std::vector<uint8_t>& raw);
    void relay(const MeshMessage& msg, PeerHandle excludeFrom);

    std::shared_ptr<ITransport> transport_;
    PeerId selfId_;
    MessageCache cache_;
    OnMessageDelivered onDelivered_;
};

} // namespace hive
