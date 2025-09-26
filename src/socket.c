// #include <sys/types.h>
#include "types.h"
#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

typedef struct {
    int fd;
    bool connected;
} TcpClient;




void tcp_client_close(TcpClient* c) {
    if (c->fd != -1) {
        close(c->fd);
        c->fd = -1;
    }
    c->connected = false;
}

bool tcp_client_init(TcpClient* c, const char* ip, unsigned short port) {
    c->fd = socket(AF_INET, SOCK_STREAM, 0);
    if (c->fd == -1) return false;

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &addr.sin_addr) <= 0) {
        tcp_client_close(c);
        return false;
    }

    if (connect(c->fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        printf("Connection failed to %s:%d\n", ip, port);
        tcp_client_close(c);
        return false;
    }

    printf("Connected to %s:%d\n", ip, port);
    c->connected = true;
    return true;
}



ssize_t tcp_client_recv(TcpClient* c, void* buf, size_t len) {
    if (!c->connected) return -1;
    ssize_t bytes_received = recv(c->fd, buf, (int)len, 0); 
    return bytes_received;
}

// tcp_recv(TcpClient* c, std::array<char, TCP_BUFFER_LENGTH> recv_buf, Ring_Buffer<char, TCP_BUFFER_LENGTH * 2> &ring)
// {
//
//     if (fd == -1) {
//         std::cerr << "Socket is closed" << std::endl;
//         return false;
//     }
//
//     ssize_t bytes_received;
//
//     bytes_received = ::recv(fd, recv_buf.data(), recv_buf.size(), 0);
//     std::cout << "bytes received: " << bytes_received << std::endl;
//     std::cout << recv_buf.data() << std::endl;
//     // bytes_received = read(fd, recv_buf.data(), recv_buf.size());
//     ring.write(std::span(recv_buf.data(), bytes_received));
//
//     if (bytes_received == 0) {
//         std::cerr << "socket closed" << std::endl;
//         ::close(fd);
//         return false;
//     }
//     if (bytes_received < 0) {
//         std::cerr << "recv failed" << std::endl;
//         ::close(fd);
//         return false;
//     }
//
//     return true;
// }


bool
tcp_send(TcpClient* c, const char *buf, size_t length)
{
    size_t total_sent = 0;
    while (total_sent < length) {
        ssize_t bytes_sent = send(c->fd, buf + total_sent, length - total_sent, 0);
        if (bytes_sent <= 0) {
            if (errno == EINTR) continue; // Retry if interrupted
            printf("Send error: %s\n", strerror(errno));
            return false;
        }
        total_sent += bytes_sent;
    }
    return false;
}

