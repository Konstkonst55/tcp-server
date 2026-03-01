#include "tcp_socket.hpp"
#include <csignal>
#include <sys/wait.h>
#include <cctype>
#include <algorithm>

volatile bool running = true;

void signal_handler(int sig)
{
    if (sig == SIGINT)
    {
        running = false;
    }
    else if (sig == SIGCHLD)
    {
        while (waitpid(-1, nullptr, WNOHANG) > 0)
            ;
    }
}

void setup_signal_handlers()
{
    struct sigaction sa;
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;

    sigaction(SIGINT, &sa, nullptr);
    sigaction(SIGCHLD, &sa, nullptr);
}

int main()
{
    try
    {
        std::cout << "TCP Multi-process Server starting..." << std::endl;

        TCPSocket server_socket;
        server_socket.create();

        int server_port = server_socket.bindToAnyPort();
        std::cout << "Server is running on port: " << server_port << std::endl;

        server_socket.listen();

        setup_signal_handlers();

        std::cout << "Waiting for clients... (Press Ctrl+C to stop)" << std::endl;
        std::cout << std::string(50, '=') << std::endl;

        while (running)
        {
            try
            {
                auto [client_socket, client_info] = server_socket.accept();

                std::cout << "\n[Main Process] New connection accepted" << std::endl;
                client_info.print();

                pid_t pid = fork();

                if (pid < 0)
                {
                    std::cerr << "Fork failed" << std::endl;
                    client_socket.close();
                }
                else if (pid == 0)
                {
                    server_socket.close();

                    TCPSocket::handleClient(std::move(client_socket), client_info);
                }
                else
                {
                    client_socket.close();
                    std::cout << "[Main Process] Created child process " << pid << " for client" << std::endl;
                }
            }
            catch (const std::exception &e)
            {
                if (running)
                {
                    std::cerr << "Error accepting client: " << e.what() << std::endl;
                }
            }
        }

        std::cout << "\nServer shutting down..." << std::endl;

        while (waitpid(-1, nullptr, 0) > 0)
            ;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
