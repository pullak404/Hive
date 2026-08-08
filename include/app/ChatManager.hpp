/**
 * File              : ChatManager.hpp
 * Author            : Pullak Mohapatra <pullak404@gmail.com>
 * Date              : 08.08.2026
 * Last Modified Date: 08.08.2026
 * Last Modified By  : Pullak Mohapatra <pullak404@gmail.com>
 */
#pragma once
#include "mesh/MeshRouter.hpp"
#include "crypto/Identity.hpp"
#include "crypto/Encryptor.hpp"
#include "storage/MessageStore.hpp"
#include <string>

namespace hive {

class ChatManager {
public:
    ChatManager(std::shared_ptr<ITransport> transport);

    void start();                                   // begin scan+advertise
    void sendMessage(const std::string& text, PeerId to);
    void sendBroadcast(const std::string& text);

    using OnMessageReceived = std::function<void(PeerId from, const std::string& text)>;
    void setOnMessageReceived(OnMessageReceived cb);

private:
    Identity identity_;
    Encryptor encryptor_;
    MeshRouter router_;
    MessageStore store_;
};

} // namespace hive
