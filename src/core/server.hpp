#pragma once

#include <boost/asio.hpp>
#include <vector>
#include <string>
#include <cstdint>

class Server {
public:
    Server(const std::string& host, uint16_t port);

    void run();

private:
    void accept();
	void handle_accept(boost::asio::ip::tcp::socket);

    boost::asio::io_context io_;
    boost::asio::ip::tcp::acceptor acceptor_;
};