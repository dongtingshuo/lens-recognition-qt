#ifndef ASYNC_LOGGER_H
#define ASYNC_LOGGER_H

#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/async.h>
#include <string_view>
#include <string>
/**
 * @brief AsyncLogger 类实现了一个异步日志记录器。
 *
 * 该类使用 spdlog 库提供的异步日志记录功能，支持多种日志级别。
 */
class AsyncLogger {
public:
    /**
     * @brief 获取 AsyncLogger 的单例实例。
     *
     * @param filename 日志文件的名称，默认值为 "app.log"。
     * @return AsyncLogger 的唯一实例。
     */
    static AsyncLogger& getInstance(const std::string& filename = "logs/app.log") {
        static AsyncLogger instance(filename); // 创建单例实例
        return instance;
    }

    /**
     * @brief 记录信息级别的日志。
     *
     * @param message 要记录的日志消息。
     */
    void info(std::string_view message);

    /**
     * @brief 记录调试级别的日志。
     *
     * @param message 要记录的日志消息。
     */
    void debug(std::string_view message);

    /**
     * @brief 记录警告级别的日志。
     *
     * @param message 要记录的日志消息。
     */
    void warn(std::string_view message);

    /**
     * @brief 记录错误级别的日志。
     *
     * @param message 要记录的日志消息。
     */
    void error(std::string_view message);

    /**
     * @brief 记录严重错误级别的日志。
     *
     * @param message 要记录的日志消息。
     */
    void critical(std::string_view message);

private:
    /**
     * @brief 私有构造函数。
     *
     * @param filename 日志文件的名称。
     */
    AsyncLogger(const std::string& filename);

    // 禁止复制和移动构造函数
    AsyncLogger(const AsyncLogger&) = delete; // 禁止拷贝构造
    AsyncLogger& operator=(const AsyncLogger&) = delete; // 禁止赋值构造

    std::shared_ptr<spdlog::logger> logger_; // spdlog 日志记录器的智能指针
};

#endif // ASYNC_LOGGER_H
