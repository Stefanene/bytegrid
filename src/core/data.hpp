#include <cstdint>
#include <cstring>

// supported numerical data types
enum class DType : uint8_t {
    UNKNOWN = 0,
    FLOAT32 = 1,
    FLOAT64 = 2,
    INT32   = 3,
    INT64   = 4,
    UINT8   = 5
};

// helper for byte size of a DType
inline size_t dtypeSize(DType dt) {
    switch (dt){
        case DType::FLOAT32: return 4;
        case DType::FLOAT64: return 8;
        case DType::INT32:   return 4;
        case DType::INT64:   return 8;
        case DType::UINT8:   return 1;
        default:             return 0;
    }
}


// 1. file header (64 bytes)
struct alignas(64) FileHeader {
    char magic[8] = {'B', 'Y', 'T', 'E', 'G', 'R', 'I', 'D'};
    uint32_t version = 1;
    uint32_t count = 0;
    uint64_t dataOffset = 0;
    char reserved[40] = {0};
};

// 2. metadata for a single N-dim array (128 bytes)
struct alignas(64) ArrayMeta {
    char name[48] = {0};            // identifier
    DType dtype = DType::UNKNOWN;
    uint8_t ndim = 0;               // number of dims (up to 8)
    uint8_t padding[6] = {0};       // exact padding for 8-byte aligment
    uint64_t shape[8] = {0};        // dims
    uint64_t byteOffset = 0;        // offset from start of file
    uint64_t byteLength = 0;        // total bytes of array
};