# RaftKV

RaftKV 是一个基于 Raft 的键值存储实验。当前实现了第一阶段的单节点内存状态机，支持 `Put`、`Get` 和 `Delete`。选主、日志复制和持久化仍在设计阶段。

## 构建与验证

需要 CMake 3.16+ 和支持 C++17 的编译器。以下命令使用 Ninja：

```sh
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

[测试用例](tests/state_machine_test.cpp)演示覆盖写入、删除、空值读取和确定性重放。[设计草案](docs/design.md)记录三节点选主、复制和故障恢复的验收场景。
