#include "tcp_socket.hpp"
#include <thread>
#include <cctype>
#include <algorithm>

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        std::cout << "Usage: " << argv[0] << " <server_ip> <server_port>" << std::endl;
        std::cout << "Example: " << argv[0] << " 127.0.0.1 12345" << std::endl;
        return 1;
    }

    try
    {
        std::string server_ip = argv[1];
        int server_port = std::stoi(argv[2]);

        std::cout << "TCP Client (C++ version) starting..." << std::endl;
        std::cout << "Server IP: " << server_ip << ", Port: " << server_port << std::endl;
        std::cout << std::string(50, '=') << std::endl;

        int delay, iterations;
        std::cout << "Enter delay between messages (seconds): ";
        std::cin >> delay;
        std::cout << "Enter number of iterations: ";
        std::cin >> iterations;

        std::cout << "\nConnecting to server..." << std::endl;

        TCPSocket client_socket;
        client_socket.create();

        sockaddr_in server_addr{};
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(server_port);

        if (inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr) <= 0)
        {
            throw std::runtime_error("Invalid address");
        }

        if (connect(client_socket.get(),
                    reinterpret_cast<sockaddr *>(&server_addr),
                    sizeof(server_addr)) < 0)
        {
            throw std::runtime_error("Connect failed");
        }

        std::cout << "Connected to server successfully" << std::endl;
        std::cout << std::string(50, '-') << std::endl;

        for (int i = 1; i <= iterations; ++i)
        {
            std::string message = "Message " + std::to_string(i) + " of " +
                                  std::to_string(iterations) + " (delay: " +
                                  std::to_string(delay) + " sec)";

            std::cout << "[" << i << "] Sending: " << message << std::endl;

            try
            {
                int sent = client_socket.sendData(message);
                std::cout << "[" << i << "] Sent " << sent << " bytes" << std::endl;

                std::string response = client_socket.receiveData();
                std::cout << "[" << i << "] Received: " << response << std::endl;
            }
            catch (const std::exception &e)
            {
                std::cerr << "[" << i << "] Error: " << e.what() << std::endl;
                break;
            }

            std::cout << std::string(40, '-') << std::endl;

            if (i < iterations)
            {
                std::this_thread::sleep_for(std::chrono::seconds(delay));
            }
        }

        std::cout << "\nClient finished. Sent " << iterations << " messages." << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
