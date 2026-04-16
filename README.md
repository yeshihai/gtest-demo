# gtest-demo

一个用于演示 **GTest 单元测试 + Jenkins CI + SonarQube 代码检查**的极简 C++ 项目。

## 项目结构

```
gtest-demo/
├── src/
│   ├── calculator.h        # 计算器类声明
│   └── calculator.cpp      # 计算器类实现（加减乘除）
├── tests/
│   └── calculator_test.cpp # GTest 单元测试（11 个用例）
├── CMakeLists.txt          # CMake 构建配置（含 GTest 自动下载）
├── Jenkinsfile             # Jenkins Pipeline（构建→测试→覆盖率→SonarQube）
├── sonar-project.properties # SonarQube 扫描配置
└── README.md
```

## 快速上手

### 1. 本地构建 & 运行测试

```bash
# 构建
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel

# 运行测试
cd build && ctest --output-on-failure

# 或者直接运行测试二进制
./build/calculator_test
```

预期输出：
```
[==========] Running 11 tests from 1 test suite.
[----------] 11 tests from CalculatorTest
[ RUN      ] CalculatorTest.AddPositiveNumbers
[       OK ] CalculatorTest.AddPositiveNumbers
...
[  PASSED  ] 11 tests.
```

### 2. 生成测试报告（给 Jenkins 用）

```bash
./build/calculator_test --gtest_output=xml:test_results.xml
```

### 3. 代码覆盖率

```bash
# 需要先用 -DENABLE_COVERAGE=ON 编译
cmake -S . -B build -DENABLE_COVERAGE=ON
cmake --build build --parallel
./build/calculator_test

# 生成 HTML 覆盖率报告
lcov --capture --directory build --output-file coverage.info
lcov --remove coverage.info '*/googletest/*' '/usr/*' --output-file coverage_filtered.info
genhtml coverage_filtered.info --output-directory coverage_html
# 打开 coverage_html/index.html 查看
```

### 4. SonarQube 代码扫描

```bash
# 前提：本地已启动 SonarQube（默认 http://localhost:9000）
# 需要先生成 compile_commands.json
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build

sonar-scanner
```

### 5. Jenkins 接入

1. Jenkins 安装插件：**JUnit**、**HTML Publisher**、**SonarQube Scanner**
2. `Manage Jenkins → Configure System` 配置 SonarQube Server 地址
3. 新建 Pipeline 项目，SCM 指向本仓库，Jenkins 自动读取 `Jenkinsfile`
4. 构建完成后可在 Jenkins 界面查看：
   - 测试结果趋势图（JUnit 报告）
   - 代码覆盖率 HTML 报告
   - SonarQube 代码质量面板

## GTest 核心概念对应

| 概念 | 本项目示例 |
|------|-----------|
| `TEST_F` + 测试夹具 | `CalculatorTest` 类，共享 `calc` 实例 |
| `EXPECT_DOUBLE_EQ` | 浮点数精确比较断言 |
| `EXPECT_THROW` | 验证除以 0 抛出异常 |
| XML 报告输出 | `--gtest_output=xml:test_results.xml` |
