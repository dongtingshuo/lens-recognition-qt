# Coding Standards / 编码标准

English | 中文

This document defines the coding standards for Lens Recognition to improve readability, maintainability, and consistency. / 本文件定义 Lens Recognition 项目的编码标准，旨在提高代码的可读性、可维护性和一致性。

## 1. Naming / 命名约定

### 1.1 Classes and Structs / 类和结构体

- Use `UpperCamelCase`. Class names should be nouns or noun phrases. / 使用 `UpperCamelCase` 命名法，类名使用名词或名词短语。
- Examples / 例如：`ImageProcessor`, `ConfigManager`, `ThresholdOperation`

### 1.2 Functions and Methods / 函数和方法

- Use `snake_case`. / 使用 `snake_case` 命名法。
- Examples / 例如：`load_image()`, `apply_threshold()`, `save_image()`

### 1.3 Variables / 变量

- Use `snake_case`. / 使用 `snake_case` 命名法。
- Prefer descriptive names and avoid single-character variables. / 尽量使用描述性名称，避免单字符变量。
- Examples / 例如：`image_data`, `threshold_value`, `output_path`

### 1.4 Constants / 常量

- Use uppercase letters separated by underscores. / 使用全大写字母，并用下划线分隔单词。
- Examples / 例如：`MAX_IMAGE_SIZE`, `DEFAULT_THRESHOLD`

### 1.5 Enums / 枚举

- Use `CamelCase` for enum names and uppercase for enum values. / 枚举名使用 `CamelCase`，枚举值使用全大写。

```cpp
enum class Color { RED, GREEN, BLUE };
```

## 2. Formatting / 代码格式

### 2.1 Indentation / 缩进

- Use 4 spaces. Do not use tabs. / 使用 4 个空格缩进，不使用制表符。

### 2.2 Line Length / 行长度

- Keep lines within 80 characters when practical. If a line becomes too long, split it clearly. / 每行尽量不超过 80 个字符，过长时应清晰分行。

### 2.3 Blank Lines / 空行

- Add one blank line between functions. / 在函数之间添加一个空行。
- Avoid unnecessary blank lines at the beginning or end of files. / 文件开头和结尾避免不必要空行。

### 2.4 Braces / 大括号

- Put braces on the same line as the control statement. / 大括号与控制语句保持在同一行。

```cpp
if (condition) {
    // do something
}
```

### 2.5 Spaces / 空格

- Add spaces around operators such as `+`, `-`, `*`, and `/`. / 操作符前后添加空格。
- Add a space after commas in parameter lists. / 参数列表中的逗号后添加空格。

```cpp
void process_image(const Image& img, int threshold);
```

## 3. Comments / 注释

### 3.1 Code Comments / 代码注释

- Add comments for complex logic or algorithms. / 对复杂逻辑或算法添加必要注释。
- Avoid comments that only repeat obvious code. / 避免注释显而易见的代码。

### 3.2 File Comments / 文件注释

```cpp
/**
 * @file ImageProcessor.h
 * @brief Header file for image processing utilities. / 图像处理器头文件。
 *
 * Provides interfaces for image loading, saving, and processing. / 提供图像加载、保存和处理接口。
 */
```

### 3.3 Class Comments / 类注释

```cpp
/**
 * @class ImageProcessor
 * @brief Provides common image operations. / 提供常见图像处理操作。
 *
 * Supports loading, saving, thresholding, and flipping images. / 支持图像加载、保存、阈值处理和翻转。
 */
class ImageProcessor {
public:
    void load(const std::string& filename);
    void save(const std::string& filename);
    void apply_threshold(int threshold);
    void flip();
};
```

### 3.4 Function Comments / 函数注释

- Public or complex functions should describe purpose, parameters, and return values. / 公共函数或复杂函数应说明功能、参数和返回值。

```cpp
/**
 * @brief Applies a threshold to the image. / 对图像执行阈值处理。
 *
 * @param img The input image. / 输入图像。
 * @param threshold The threshold value. / 阈值。
 * @return The binary image after thresholding. / 阈值处理后的二值图像。
 */
cv::Mat apply_threshold(const cv::Mat& img, int threshold);
```

### 3.5 TODO Comments / TODO 注释

- Use `TODO:` for unfinished work. / 使用 `TODO:` 标记未完成任务。

```cpp
// TODO: Implement error handling
```

## 4. Error Handling / 错误处理

### 4.1 Exceptions / 异常处理

- Use C++ exception handling when appropriate. / 在合适场景使用 C++ 异常处理机制。
- Catch and handle failures for operations that may fail. / 对可能失败的操作进行捕获和处理。

```cpp
try {
    // Some operation
} catch (const std::exception& e) {
    Logger::error(e.what());
}
```

### 4.2 Return Value Checks / 返回值检查

- Check return values when they indicate success or failure. / 对表示成功或失败的返回值进行检查。

```cpp
if (!image.save("output.png")) {
    Logger::error("Failed to save image.");
}
```

## 5. Additional Notes / 其他注意事项

- Keep code consistent with the existing project style. / 保持代码与项目现有风格一致。
- Review code regularly to improve quality and ensure standards are followed. / 定期进行代码审查，以提升质量并确保规范被遵循。

## 6. Contact / 联系方式

If you have questions or suggestions, please open a GitHub issue. / 如有疑问或建议，请在 GitHub issue 中反馈。
