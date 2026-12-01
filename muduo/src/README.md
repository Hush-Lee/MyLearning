# src/

这个目录预留给**模块实现单元（module implementation unit）**。

约定：

- `modules/` 下只放模块接口单元（`.cppm`），负责声明、导出和模块边界。
- `src/` 下放对应的实现单元（`.cpp`），文件开头写：

  ```cpp
  module muduo.net.buffer;
  ```

  然后实现 `modules/net/buffer.cppm` 中声明的函数。
- 平台模块的实现放在 `platform/posix/`，和平台接口保持在一起，避免平台代码散落。
- 也可以把小型模块直接内联在 `.cppm` 中，但较大的模块建议接口与实现分离。
- 新增实现单元后，需要把文件加入对应的 `CMakeLists.txt`：
  - 库实现：`src/CMakeLists.txt`
  - 平台实现：`platform/CMakeLists.txt`

当前为了保持“只搭框架、不写实现”的目标，`src/` 下的 `.cpp` 都只有职责说明和模块声明，没有函数实现。

完整文件清单见项目根目录的 [FILES.md](../FILES.md)。
