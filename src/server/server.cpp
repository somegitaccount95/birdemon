#include <ixwebsocket/IXWebSocketServer.h>
#include <ixwebsocket/IXWebSocket.h>
#include <iostream>

constexpr int PORT = 6969;
const std::string HOST = "0.0.0.0";

void onMessageRecv(const ix::WebSocketMessagePtr& msg) {
    if (msg->type == ix::WebSocketMessageType::Message)
    std::cout << "\"" << msg->str << "\"" << std::endl;

    if (msg->type == ix::WebSocketMessageType::Ping)
    std::cout << "Ping" << std::endl;

    if (msg->type == ix::WebSocketMessageType::Open)
    std::cout << "Open" << std::endl;

    if (msg->type == ix::WebSocketMessageType::Close)
    std::cout << "Close" << std::endl;
}

void onConnect(
    std::weak_ptr<ix::WebSocket> webSocket,
    std::shared_ptr<ix::ConnectionState>
) {
    auto ws = webSocket.lock();
    if (ws) {
        ws->setOnMessageCallback(&onMessageRecv);
    }
}

int main(void) {

    ix::WebSocketServer server(PORT, HOST);

    server.setOnConnectionCallback(&onConnect);

    auto [ok, err] = server.listen();
    if (!ok) {
        std::cout << "Failed to listen on port: " << PORT << " - " << err << std::endl;
        return 1;
    }

    std::cout << "Listening on " << HOST << ":" << PORT << "..." << std::endl;

    server.start();
    server.wait();
}   