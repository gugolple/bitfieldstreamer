#ifndef BITFIELDSTREAMER_CPP_H
#define BITFIELDSTREAMER_CPP_H

#include <memory>
#include <vector>
#include "bitfieldstreamer_wrapper_cpp.h"

class BitField
{
    public:
        BitField(int bitSize);
        BitField(BitField const &);
        BitField(BitField &&);
        ~BitField() = default;
        int operator=(const BitField &);
    private:
        int const bitSize;
        std::unique_ptr<WORD_TYPE> storage;
};

class BitFieldStreamer
{
    public:
        BitFieldStreamer();
        BitFieldStreamer(std::vector<int> const &);
        ~BitFieldStreamer() = default;
    private:
        std::vector<BitField> bitFields;
};

#endif