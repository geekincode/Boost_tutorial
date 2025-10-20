#include <boost/asio.hpp>
#include <iostream>
#include <thread>
#include <memory>

using boost::asio::ip::tcp;

class TcpServer {
public:
    TcpServer(short port) 
        : acceptor_(io_context_, tcp::endpoint(tcp::v4(), port)) {
        std::cout << "服务器启动，监听端口: " << port << std::endl;
    }

    void start_accept() {
        auto new_connection = std::make_shared<Connection>(io_context_);
        
        acceptor_.async_accept(new_connection->socket(),
            [this, new_connection](boost::system::error_code ec) {
                if (!ec) {
                    std::cout << "新客户端连接" << std::endl;
                    new_connection->start();
                }
                start_accept(); // 继续接受新连接
            });
    }

    void run() {
        start_accept();
        io_context_.run();
    }

private:
    class Connection : public std::enable_shared_from_this<Connection> {
    public:
        Connection(boost::asio::io_context& io_context) : socket_(io_context) {}

        tcp::socket& socket() {
            return socket_;
        }

        void start() {
            do_read();
        }

    private:
        void do_read() {
            auto self(shared_from_this());
            socket_.async_read_some(boost::asio::buffer(data_, max_length),
                [this, self](boost::system::error_code ec, std::size_t length) {
                    if (!ec) {
                        std::cout << "收到数据: " << std::string(data_, length) << std::endl;
                        
                        // 回显数据给客户端
                        do_write(length);
                    }
                });
        }

        void do_write(std::size_t length) {
            auto self(shared_from_this());
            boost::asio::async_write(socket_, boost::asio::buffer(data_, length),
                [this, self](boost::system::error_code ec, std::size_t /*length*/) {
                    if (!ec) {
                        do_read(); // 继续读取数据
                    }
                });
        }

        tcp::socket socket_;
        enum { max_length = 1024 };
        char data_[max_length];
    };

    boost::asio::io_context io_context_;
    tcp::acceptor acceptor_;
};

int main() {
    try {
        TcpServer server(8080);
        server.run();
    } catch (std::exception& e) {
        std::cerr << "异常: " << e.what() << std::endl;
    }

    return 0;
}