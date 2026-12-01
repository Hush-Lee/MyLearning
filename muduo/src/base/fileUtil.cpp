// =============================================================================
// file: src/base/fileUtil.cpp
// module implementation: muduo.base.fileUtil
//
// 作用:
//   实现小文件读取、写入、追加、存在性和大小查询。
//
// 计划实现:
//   - readFile：std::ifstream 一次性读入
//   - writeFile / appendFile：std::ofstream
//   - exists / fileSize：std::filesystem
//   - 错误统一用 std::error_code / std::expected 返回
//
// TODO:
//   在此文件补全 FileUtil 的实现。
// =============================================================================

module muduo.base.fileUtil;
