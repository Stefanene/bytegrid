#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <span>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "data.hpp"

// offset rounding helper
inline uint64_t alignTo64(uint64_t offset) {
    return (offset + 63) & ~63ULL;
}


class FileWriter {
    private:
        struct PendingArray {
            ArrayMeta meta;
            const void* dataPtr;
        };
        std::vector<PendingArray> arrays;
    public:
        template <typename T>
        void addArray(const std::string&, DType, const std::vector<uint64_t>&, const T*);
        bool save(const std::string&);
}


class FileReader {
    private:
        int fd = -1;
        size_t fileSize = 0;
        const char* mappedData = nullptr;
        const FileHeader* header = nullptr;
        const ArrayMeta* metaTable = nullptr;

    public:
        bool open(const std::string&);
        void close();
        const ArrayMeta* getMeta(const std::string&) const;
        // zero-copy view
        template <typeName T>
        std::span<const T> getArrayView(const ArrayMeta*) const;
       
        ~FileReader() { close(); }
}