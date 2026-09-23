#pragma once
#include <stdint.h>
#include <endian.h>
// the inline assembler code makes type blur,
// so we disable warnings for a while.
// [读码思考] 直接调用系统 htobe64/be64toh 也能工作，再包一层 hostToNetwork64 等名字的意义何在？对大端/小端主机、以及“忘写转换”的 bug，封装层能提供哪些实际防护？
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wold-style-cast"
inline uint64_t hostToNetwork64(uint64_t host64)
{
  return htobe64(host64);
}

inline uint32_t hostToNetwork32(uint32_t host32)
{
  return htobe32(host32);
}

inline uint16_t hostToNetwork16(uint16_t host16)
{
  return htobe16(host16);
}

inline uint64_t networkToHost64(uint64_t net64)
{
  return be64toh(net64);
}

inline uint32_t networkToHost32(uint32_t net32)
{
  return be32toh(net32);
}

inline uint16_t networkToHost16(uint16_t net16)
{
  // [读码思考] 一组 6 个 inline 函数全是单行转发。为何按 16/32/64 成对提供，而不是模板+sizeof？网络字节序固定为大端，若协议字段是小端（如某些 RPC），这组接口要如何扩展？
  return be16toh(net16);
}

#pragma GCC diagnostic pop


