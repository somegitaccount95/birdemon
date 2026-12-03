#include <ixwebsocket/IXWebSocketServer.h>
#include <ixwebsocket/IXWebSocket.h>
#include <iostream>

constexpr int PORT = 6969;

int main() {
    ix::WebSocketServer server(PORT, "0.0.0.0");

    server.setOnConnectionCallback(
        [](std::weak_ptr<ix::WebSocket> webSocket,
           std::shared_ptr<ix::ConnectionState>) {
            auto ws = webSocket.lock();
            if (ws) {
                ws->setOnMessageCallback(
                    [](const ix::WebSocketMessagePtr& msg) {
                        if (msg->type == ix::WebSocketMessageType::Message)
                            std::cerr << msg->str << std::endl;
                    });
            }
        });

    auto [ok, err] = server.listen();
    if (!ok) {
        std::cerr << "Failed to listen: " << err << std::endl;
        return 1;
    }

    std::cerr << "Listening on port 6969" << std::endl;
    server.start();
    server.wait();
}   