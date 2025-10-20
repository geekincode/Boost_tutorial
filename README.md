# Boost.Asio 网络通信示例项目

本项目展示了如何使用 Boost.Asio 库进行底层网络通信控制。提供了 TCP 客户端和服务器的实现，演示了同步和异步操作模式。

## 项目结构

- `src/tcp_client.cpp`: TCP 客户端实现
- `src/tcp_server.cpp`: 基础 TCP 服务器实现
- `src/async_tcp_server.cpp`: 异步 TCP 服务器实现
- `CMakeLists.txt`: CMake 构建配置文件

## 编译要求

1. C++14 或更高版本编译器
2. Boost 库 (需要 boost-system 组件)
3. CMake 3.10 或更高版本

## Ubuntu/Debian 系统安装依赖

```bash
sudo apt-get update
sudo apt-get install cmake libboost-all-dev
```

## 构建项目

```bash
cd boost_ws
mkdir build
cd build
cmake ..
make
```

## 运行示例

### 运行基础 TCP 服务器

在第一个终端窗口中运行：

```bash
./bin/tcp_server
```

默认监听 8080 端口。

### 运行 TCP 客户端

在第二个终端窗口中运行：

```bash
./bin/tcp_client 127.0.0.1 8080
```

这将连接到本地运行的服务器，并发送测试消息。

### 运行异步 TCP 服务器

```bash
./bin/async_tcp_server 8080
```

如果8080端口已被占用，可以使用其他端口：

```bash
./bin/async_tcp_server 8081
```

也可以指定特定的IP地址：

```bash
./bin/async_tcp_server 8081 127.0.0.1
```

## 功能特点

### 精细控制网络通信

1. **底层套接字操作**: 直接使用 Boost.Asio 的 socket 类进行网络通信
2. **异步 I/O**: 使用 async_read_some 和 async_write 实现非阻塞操作
3. **自定义缓冲区管理**: 手动管理数据缓冲区大小和生命周期
4. **错误处理**: 完整的 Boost.System 错误码处理机制
5. **连接管理**: 显示客户端连接和断开信息

### 代码示例说明

#### tcp_server.cpp
- 展示基本的同步 TCP 服务器实现
- 使用 `async_accept` 接受客户端连接
- 使用 `async_read_some` 和 `async_write` 处理数据

#### tcp_client.cpp
- 展示 TCP 客户端实现
- 演示连接建立、数据发送和接收
- 提供交互式命令行界面

#### async_tcp_server.cpp
- 更高级的异步服务器实现
- 使用 `std::enable_shared_from_this` 管理会话生命周期
- 展示完整的异步操作链
- 支持指定监听地址和端口
- 更完善的错误处理机制

## Boost.Asio 关键特性演示

1. **io_context**: ASIO 的核心 I/O 上下文
2. **async_* 函数**: 异步操作接口
3. **CompletionHandler**: 异步操作完成回调
4. **套接字编程**: 原始套接字操作控制
5. **端点解析**: IP 地址和端口处理

## 常见问题解决

### Address already in use 错误

当您看到 "Address already in use" 错误时，表示指定的端口已被其他程序占用。解决方法：

1. 使用不同的端口号：
   ```bash
   ./async_tcp_server 8081
   ```

2. 查找并终止占用端口的进程：
   ```bash
   lsof -i :8080
   kill -9 <进程ID>
   ```

3. 等待之前的服务器进程完全退出后再启动新实例

这些示例展示了如何利用 Boost.Asio 对网络通信进行精细控制，包括连接管理、数据传输、错误处理等底层细节。