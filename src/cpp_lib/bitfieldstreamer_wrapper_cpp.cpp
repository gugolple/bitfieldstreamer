#include "bitfieldstreamer_wrapper_cpp.h"

#include <memory>
#include <math.h>


/* BitFieldStreamerWrapper */
BitFieldStreamerWrapper::BitFieldStreamerWrapper(int size,WORD_TYPE* storage)
{
    this->size = size;
    this->storage = storage;
    init_bitfieldstream_clean(&this->bfs,this->size,this->storage);
}

enum BITFIELDSTREAM_RESULT BitFieldStreamerWrapper::resetPosition(void)
{
    return reset_bitfieldstream(&this->bfs);
}

std::unique_ptr<WORD_TYPE[]> 
    BitFieldStreamerWrapper::readBits(unsigned int const bitCount)
{
    std::unique_ptr<WORD_TYPE[]> local;
    if(bitCount > 0)
    {
        local = std::make_unique<WORD_TYPE[]>(calculateBytes(bitCount));
        read_bitfieldstream(&this->bfs,bitCount,local.get());
    }
    return local;
}

enum BITFIELDSTREAM_RESULT BitFieldStreamerWrapper::readBits(
    unsigned int const bitCount,WORD_TYPE* buffer)
{
    return read_bitfieldstream(&this->bfs,bitCount,buffer);
}

enum BITFIELDSTREAM_RESULT BitFieldStreamerWrapper::copyFrom(
    class BitFieldStreamerWrapper & org,
    int const bit_count)
{
    return memory_copy_bitfieldstream(&org.bfs,&this->bfs,bit_count);
}

enum BITFIELDSTREAM_RESULT BitFieldStreamerWrapper::writeBuffer(
    int const bit_count,
    WORD_TYPE *buffer)
{
    return write_bitfieldstream(&this->bfs,bit_count,buffer);
}

enum BITFIELDSTREAM_RESULT BitFieldStreamerWrapper::writeWord(
    int const bit_count,
    WORD_TYPE value)
{
    return write_word_bitfieldstream(&this->bfs,bit_count,value);
}