#include <boost/asio.hpp>
#include <string>
#include <cstdio>
#include <server.hpp>

using boost::asio::ip::tcp;

Server::Server(std::string host, uint16_t port) : acceptor_(io_, tcp::endpoint(tcp::v4(), port)) {}

void Server::run(size_t threads_size) {
    do_accept();
    threads_.reserve(threads_size);

    for (int i = 0; i < threads_size, ++i) {
        threads_.emplace_back([this]
        {
            io_.run();
        });
    }
}

void Server::accept() {

}