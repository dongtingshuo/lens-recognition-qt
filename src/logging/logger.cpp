#include "logger.h"

#include <filesystem>

/**
 * @brief AsyncLogger 构造函数。
 *
 * 初始化日志记录器并设置线程池参数。
 *
 * @param filename 日志文件的名称。
 */
AsyncLogger::AsyncLogger(const std::string& filename) {
    const std::filesystem::path logPath(filename);
    if (logPath.has_parent_path()) {
        std::filesystem::create_directories(logPath.parent_path());
    }
    spdlog::init_thread_pool(8192, 1); // 初始化线程池
    logger_ = spdlog::basic_logger_mt<spdlog::async_factory>(
        "async_logger", filename); // 创建异步日志记录器
    logger_->set_pattern("%Y-%m-%d %H:%M:%S [%l] %v"); // 设置日志格式
    logger_->flush_on(spdlog::level::info); // 设置刷新条件
    logger_->set_level(spdlog::level::debug);
}

/**
 * @brief 记录信息级别的日志。
 *
 * @param message 要记录的日志消息。
 */
void AsyncLogger::info(std::string_view message) {
    if (logger_) {
        logger_->info(message);
    }
}

/**
 * @brief 记录调试级别的日志。
 *
 * @param message 要记录的日志消息。
 */
void AsyncLogger::debug(std::string_view message) {
    if (logger_) {
        logger_->debug(message);
    }
}

/**
 * @brief 记录警告级别的日志。
 *
 * @param message 要记录的日志消息。
 */
void AsyncLogger::warn(std::string_view message) {
    if (logger_) {
        logger_->warn(message);
    }
}

/**
 * @brief 记录错误级别的日志。
 *
 * @param message 要记录的日志消息。
 */
void AsyncLogger::error(std::string_view message) {
    if (logger_) {
        logger_->error(message);
    }
}

/**
 * @brief 记录严重错误级别的日志。
 *
 * @param message 要记录的日志消息。
 */
void AsyncLogger::critical(std::string_view message) {
    if (logger_) {
        logger_->critical(message);
    }
}
