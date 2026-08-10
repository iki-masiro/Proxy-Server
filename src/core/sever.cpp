#include <boost/asio.hpp>
#include <string>
#include <cstdio>
#include <server.hpp>
#include <connection.hpp>
#include <iostream>
using boost::asio::ip::tcp;

Server::Server(std::string host, uint16_t port) : acceptor_(io_, tcp::endpoint(boost::asio::ip::make_address(host), port)) {}

void Server::run(size_t threads_size) {
    accept();
    threads_.reserve(threads_size);

    for (size_t i = 0; i < threads_size; ++i) {
        threads_.emplace_back([this]
        {
            io_.run();
        });
    }

    for (auto& t : threads_) {
        t.join();
    }
}

void Server::accept() {
    acceptor_.async_accept([this](boost::system::error_code e, tcp::socket socket) {
            if (!e) {
                auto new_connection = connection::create(std::move(socket));
                new_connection->start();
            } else {
                std::cerr << "Accept error: " << e.message() << std::endl;
            }
        accept();
        });
}