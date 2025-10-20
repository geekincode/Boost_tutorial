#include <boost/asio.hpp>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

using boost::asio::ip::tcp;

const size_t MAX_BUFFER_SIZE = 1024;

class Session : public std::enable_shared_from_this<Session> {
public:
    Session(tcp::socket socket) : socket_(std::move(socket)) {}

    void start() {
        do_read();
    }

private:
    void do_read() {
        auto self(shared_from_this());
        socket_.async_read_some(
            boost::asio::buffer(data_, MAX_BUFFER_SIZE),
            [this, self](boost::system::error_code ec, std::size_t length) {
                if (!ec) {
                    // 处理接收到的数据
                    handle_data(length);
                    do_read();
                } else {
                    // 客户端断开连接或发生错误
                    std::cout << "客户端断开连接" << std::endl;
                }
            });
    }

    void handle_data(std::size_t length) {
        std::string message(data_, length);
        std::cout << "接收数据 (" << length << " 字节): " << message << std::endl;
        
        // 简单处理: 将消息转换为大写作为响应
        for (size_t i = 0; i < length; ++i) {
            if (data_[i] >= 'a' && data_[i] <= 'z') {
                data_[i] = data_[i] - 'a' + 'A';
            }
        }
        
        do_write(length);
    }

    void do_write(std::size_t length) {
        auto self(shared_from_this());
        boost::asio::async_write(
            socket_, boost::asio::buffer(data_, length),
            [this, self](boost::system::error_code ec, std::size_t /*length*/) {
                if (ec) {
                    std::cout << "写入错误: " << ec.message() << std::endl;
                }
            });
    }

    tcp::socket socket_;
    char data_[MAX_BUFFER_SIZE];
};

class Server {
public:
    Server(boost::asio::io_context& io_context, tcp::endpoint endpoint)
        : acceptor_(io_context, endpoint) {
        std::cout << "异步服务器启动，监听地址: " << endpoint.address().to_string() 
                  << " 端口: " << endpoint.port() << std::endl;
        do_accept();
    }

private:
    void do_accept() {
        acceptor_.async_accept(
            [this](boost::system::error_code ec, tcp::socket socket) {
                if (!ec) {
                    std::cout << "新客户端连接: " 
                              << socket.remote_endpoint().address().to_string() 
                              << ":" << socket.remote_endpoint().port() << std::endl;
                    
                    std::make_shared<Session>(std::move(socket))->start();
                } else {
                    std::cout << "接受连接失败: " << ec.message() << std::endl;
                }
                
                do_accept();
            });
    }

    tcp::acceptor acceptor_;
};

int main(int argc, char* argv[]) {
    try {
        if (argc != 2 && argc != 3) {
            std::cerr << "用法: " << argv[0] << " <端口> [可选:IP地址]\n";
            std::cerr << "例如: " << argv[0] << " 8080\n";
            std::cerr << "     " << argv[0] << " 8081 127.0.0.1\n";
            return 1;
        }

        boost::asio::io_context io_context;
        
        short port = std::atoi(argv[1]);
        tcp::endpoint endpoint;
        
        if (argc == 3) {
            // 指定特定IP地址
            boost::asio::ip::address address = boost::asio::ip::make_address(argv[2]);
            endpoint = tcp::endpoint(address, port);
        } else {
            // 绑定所有接口
            endpoint = tcp::endpoint(tcp::v4(), port);
        }
        
        Server server(io_context, endpoint);
        
        std::cout << "服务器运行中... 按 Ctrl+C 退出" << std::endl;
        io_context.run();
    } catch (boost::system::system_error& e) {
        if (e.code() == boost::asio::error::address_in_use) {
            std::cerr << "错误: 端口已被占用，请选择其他端口或确保没有其他服务器实例正在运行" << std::endl;
        } else {
            std::cerr << "Boost系统错误: " << e.what() << std::endl;
        }
        return 1;
    } catch (std::exception& e) {
        std::cerr << "异常: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}