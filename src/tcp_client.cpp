#include <boost/asio.hpp>
#include <iostream>
#include <istream>
#include <ostream>
#include <string>
#include <thread>
#include <chrono>

using boost::asio::ip::tcp;

class TcpClient {
public:
    TcpClient(const std::string& host, const std::string& port)
        : resolver_(io_context_), socket_(io_context_) {
        
        // 解析主机名和端口号
        tcp::resolver::results_type endpoints = resolver_.resolve(host, port);
        
        // 连接到服务器
        boost::asio::connect(socket_, endpoints);
        std::cout << "已连接到服务器 " << host << ":" << port << std::endl;
    }

    void send_message(const std::string& message) {
        // 发送消息到服务器
        boost::asio::write(socket_, boost::asio::buffer(message));
        std::cout << "发送: " << message << std::endl;
        
        // 等待接收回复
        char reply[1024];
        boost::system::error_code error;
        size_t reply_length = socket_.read_some(boost::asio::buffer(reply), error);
        
        if (error && error != boost::asio::error::eof) {
            throw boost::system::system_error(error);
        } else if (error == boost::asio::error::eof) {
            std::cout << "连接已关闭" << std::endl;
        } else {
            std::cout << "接收: " << std::string(reply, reply_length) << std::endl;
        }
    }

    void run_interactive_mode() {
        std::string line;
        std::cout << "输入消息 (输入 'quit' 退出): " << std::endl;
        
        while (std::getline(std::cin, line) && line != "quit") {
            if (!line.empty()) {
                send_message(line);
            }
        }
    }

    ~TcpClient() {
        socket_.close();
    }

private:
    boost::asio::io_context io_context_;
    tcp::resolver resolver_;
    tcp::socket socket_;
};

int main(int argc, char* argv[]) {
    try {
        if (argc != 3) {
            std::cerr << "用法: " << argv[0] << " <主机> <端口>" << std::endl;
            return 1;
        }

        TcpClient client(argv[1], argv[2]);
        
        // 发送测试消息
        client.send_message("Hello, Boost.Asio Server!");
        
        // 演示延迟发送
        std::this_thread::sleep_for(std::chrono::seconds(1));
        client.send_message("这是另一条测试消息");
        
        // 启动交互模式
        client.run_interactive_mode();
        
    } catch (std::exception& e) {
        std::cerr << "异常: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}