#ifndef BITFIELDSTREAMER_CPP_H
#define BITFIELDSTREAMER_CPP_H

#include <memory>
#include <vector>
#include "bitfieldstreamer_wrapper_cpp.h"
#include <map>
#include <tuple>

class BitField
{
    public:
        BitField(int bitSize,WORD_TYPE*);
        BitField(BitField const &);
        BitField(BitField &&);
        virtual ~BitField() = default;
        int operator=(const BitField &);
    private:
        int const bitSize;
        WORD_TYPE* storage;
};

class BitFieldStreamer
{
    public:
        BitFieldStreamer(int streamSize);
        BitFieldStreamer(int streamSize,
            std::vector<std::tuple<int,int,WORD_TYPE*>> const &);
        ~BitFieldStreamer() = default;
    private:
        BitFieldStreamerWrapper stream;
        std::map<int,BitField> bitFields;
};

#endif