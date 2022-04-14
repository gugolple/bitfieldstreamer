#ifndef BITFIELDSTREAMER_WRAPPER_CPP_H
#define BITFIELDSTREAMER_WRAPPER_CPP_H

#include <memory>

extern "C"
{
    #include "bitfieldstreamer.h"
}

class BitFieldStreamerWrapper
{
    public:
        BitFieldStreamerWrapper(int size);
        BitFieldStreamerWrapper(BitFieldStreamerWrapper const &) = default;
        virtual ~BitFieldStreamerWrapper() = default;
        enum BITFIELDSTREAM_RESULT resetPosition(void);
        std::unique_ptr<WORD_TYPE[]> readBits(unsigned int const);
        enum BITFIELDSTREAM_RESULT  copyFrom(
            class BitFieldStreamerWrapper * const org, int const bit_count);
        enum BITFIELDSTREAM_RESULT writeBuffer( int const bit_count,
            WORD_TYPE *buffer);
        enum BITFIELDSTREAM_RESULT writeWord( int const bit_count,
            WORD_TYPE value);
    private:
        struct bitfieldstream bfs;
        std::unique_ptr<WORD_TYPE[]> storage;
};

#endif
