#include <functional>
#include <utility>
#include <ixwebsocket/IXWebSocketServer.h>

class WebSocketServer
{
public:
    explicit WebSocketServer(int port = 8080) : server(port, "0.0.0.0") {
        #if defined (_WIN32)
        ix::initNetSystem();
        #endif
        onMessage({});
    }

    #if defined (_WIN32)
    ~WebSocketServer() {
        server.stop();
        ix::uninitNetSystem();
    }
    #endif

    bool start() {
        auto result = server.listen();

        if (!result.first) return false;

        server.start();
        return true;
    }

    void stop() { server.stop(); }

    void onMessage(std::function<void(const std::string&)> handler) {
        server.setOnClientMessageCallback(
            [handler = std::move(handler)](auto, auto&, const auto& msg) {
                if (msg->type == ix::WebSocketMessageType::Message
                    && !msg->binary && handler) {
                    handler(msg->str);
                }
            }
        );
    }

    void broadcast(const std::string& message) {
        for (auto& client : server.getClients()) client->send(message);
    }

    bool hasClient() {
        for (auto& client : server.getClients()) {
            if (client->getReadyState() == ix::ReadyState::Open)
                return true;
        }
        return false;
    }

private:
    ix::WebSocketServer server;
};