// =============================================================================
// module: muduo.base.fileUtil
// file:   modules/base/fileUtil.cppm
//
// 作用:
//   小文件工具，作为原版 muduo/base/FileUtil.h 的现代替代，基于
//   std::fstream / std::filesystem，不直接使用 POSIX 文件 API。
//
// 计划导出:
//   namespace FileUtil {
//     std::expected<std::string, std::error_code> readFile(std::string_view path);
//     std::expected<void, std::error_code> writeFile(std::string_view path,
//                                                    std::string_view data);
//     std::expected<void, std::error_code> appendFile(std::string_view path,
//                                                     std::string_view data);
//     bool exists(std::string_view path);
//     std::expected<std::uintmax_t, std::error_code> fileSize(std::string_view path);
//   }
//
// 依赖:
//   C++ 标准库：<fstream>、<filesystem>、<expected>、<string>、<string_view>
//
// 实现说明:
//   - 失败时返回 std::expected，不抛异常。
//   - 适合读配置、写小文件、日志轮转等场景。
//
// TODO:
//   补全 FileUtil 命名空间和函数声明。
// =============================================================================

export module muduo.base.fileUtil;
import muduo.base.noncopyable;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。
namespace FileUtil {
// 读取文件内容到 std::string，失败时返回 std::error_code。
class ReadSmallFile : nocopyable {};
} //namespace FileUtil
} // namespace muduo
