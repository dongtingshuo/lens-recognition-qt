# Contributing / 贡献指南

English | 中文

Thanks for your interest in contributing. This project is a Qt/OpenCV desktop app with optional camera SDK integrations. / 感谢你参与贡献。本项目是一个 Qt/OpenCV 桌面应用，并支持可选相机 SDK 集成。

## How to Contribute / 如何贡献

1. Fork the repo and create a feature branch such as `feature/<short-name>`. / Fork 仓库并创建功能分支，例如 `feature/<short-name>`。
2. Keep changes focused and add clear commit messages. / 保持改动聚焦，并编写清晰的提交信息。
3. Update documentation when behavior changes. / 行为变化时同步更新文档。

## Build & Test / 构建与测试

```bash
cmake -S . -B build -DQT_ROOT="/Users/dts/Qt/6.2.3/macos"
cmake --build build
```

## Code Style / 代码风格

- Follow [CodingStandards.md](CodingStandards.md). / 遵循 [CodingStandards.md](CodingStandards.md)。
- Prefer readable, self-contained functions. / 优先编写可读、职责清晰的函数。

## Pull Requests / Pull Request

- Describe the problem and the solution. / 说明问题与解决方案。
- Include screenshots if UI is changed. / 如果修改了界面，请附上截图。
- Call out new dependencies or SDK requirements. / 明确说明新增依赖或 SDK 要求。
