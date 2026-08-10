#include <server.hpp>
#include <connection.hpp>
#include <iostream>
#include <thread>

using boost::asio::ip::tcp;

Server::Server(const std::string& host, uint16_t port) : acceptor_(io_, tcp::endpoint(boost::asio::ip::make_address(host), port)) {}

void Server::run() {
    accept();
}

void Server::accept() {
    for (;;) {
        tcp::socket socket(io_);
        try {
            acceptor_.accept(socket);
            std::thread(&Server::handle_accept, this, std::move(socket)).detach();
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
        }
    }
}

void Server::handle_accept(tcp::socket socket) {
    try {
        Connection connection(std::move(socket));
        connection.start();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

}