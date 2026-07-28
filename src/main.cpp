#include <boost/asio.hpp>
#include <cstdint>
#include <exception>

int main() {
   try {
      Server server("0.0.0.0", 8080);
      server.run(5);
   } catch (std::exception& e) {
      std::cerr << e.what() << std::endl;
   }
   return 0;
}