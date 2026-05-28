# 编码标准

本文件定义了 Lens Recognition 项目的编码标准，旨在提高代码的可读性、可维护性和一致性。

## 1. 命名约定

### 1.1 类和结构体
- 使用 `UpperCamelCase` 命名法。类名使用名词或名词短语。
- 例如：`ImageProcessor`, `ConfigManager`, `ThresholdOperation`

### 1.2 函数和方法
- 使用 `snake_case` 命名法。
- 例如：`load_image()`, `apply_threshold()`, `save_image()`

### 1.3 变量
- 使用 `snake_case` 命名法。
- 尽量使用描述性名称，避免单字符变量。
- 例如：`image_data`, `threshold_value`, `output_path`

### 1.4 常量
- 使用全大写字母，并用下划线分隔单词。
- 例如：`MAX_IMAGE_SIZE`, `DEFAULT_THRESHOLD`

### 1.5 枚举
- 使用 `CamelCase` 命名法，枚举值使用全大写。
- 例如：
  ```cpp
  enum class Color { RED, GREEN, BLUE };

## 2. 代码格式

### 2.1 缩进

- 使用 4 个空格进行缩进，不使用制表符（Tab）。

### 2.2 行长度

- 每行代码不应超过 80 个字符。若超过，请考虑分行。

### 2.3 空行

- 在函数之间添加一个空行，增加可读性。
- 在文件开头和结尾不需要空行。

### 2.4 大括号

- 大括号应与控制语句在同一行。

- 例如：

  ```c++
  if (condition) {
      // do something
  }
  ```

### 2.5 空格

- 操作符（如 `+`, `-`, `*`, `/`）前后应加空格。
- 函数参数列表中的逗号后应加空格。
- 例如：

```c++
void process_image(const Image& img, int threshold);
```

## 3. 注释

### 3.1 代码注释

- 对于复杂的逻辑或算法，添加必要的注释。
- 避免注释显而易见的代码，保持注释简洁明了。

### 3.2 文件注释

```c++
/**
 * @file ImageProcessor.h
 * @brief 图像处理器的头文件。
 *
 * 提供图像加载、保存和处理功能的接口。
 * 包含 ImageProcessor 类的声明。
 *
 * @author Your Name
 * @date 2023-10-25
 */
```

### 3.3 类注释

```c++
/**
 * @class ImageProcessor
 * @brief 处理图像的类，提供多种图像操作功能。
 *
 * 该类支持图像的加载、保存、阈值处理及翻转操作。
 *
 * 示例用法：
 * @code
 * ImageProcessor processor;
 * processor.load("input.png");
 * processor.apply_threshold(128);
 * processor.save("output.png");
 * @endcode
 */
class ImageProcessor {
public:
    void load(const std::string& filename);
    void save(const std::string& filename);
    void apply_threshold(int threshold);
    void flip();
};
```

### 3.4 函数注释

- 每个函数应有注释，描述其功能、参数和返回值。
- 例如：

```c++
/**
 * @brief Applies a threshold to the image.
 * 
 * @param img The input image.
 * @param threshold The threshold value.
 * @return The binary image after thresholding.
 */
cv::Mat apply_threshold(const cv::Mat& img, int threshold);
```

### 3.5 TODO 注释

- 使用 `TODO:` 标记未完成的任务。

```c++
// TODO: Implement error handling
```

## 4. 错误处理

### 4.1 异常处理

- 使用 C++ 异常处理机制（`try`, `catch`）。
- 对于可能失败的操作，确保捕获并处理异常。
- 例如：

```c++
try {
    // Some operation
} catch (const std::exception& e) {
    Logger::error(e.what());
}
```

### 4.2 返回值检查

- 对于返回值表示成功或失败的函数，确保检查返回值。

```c++
if (!image.save("output.png")) {
    Logger::error("Failed to save image.");
}
```

## 5. 其他注意事项

- 保持代码的一致性，尽量遵循项目内已有的风格。
- 定期进行代码审查，以确保标准的遵循和代码质量的提升。

## 6. 联系方式

如有任何疑问或建议，请在 GitHub issue 中反馈。