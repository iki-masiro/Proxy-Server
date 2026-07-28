#include <boost/asio.hpp>
#include <vector>
#include <threads>
#include <cstdio>

using boost::asio::ip::tcp;

class Server {
public:
    Server(std::string host, uint16_t port);

    void run(size_t threads_size);

private:
    void accept();
    boost::asio::io_context io_;
    tcp::acceptor acceptor_;
    std::vector<std::thread> threads;
};