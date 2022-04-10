#include "bitfieldstreamer_cpp.h"
#include <cstring>

/* BitField */
BitField::BitField(int bitSize, WORD_TYPE* storage) : bitSize(bitSize),
    storage(storage) 
{

}

BitField::BitField(BitField const & source) : bitSize(source.bitSize),
    storage(source.storage) 
{
}

BitField::BitField(BitField && source) : bitSize(source.bitSize),
    storage(source.storage) 
{
}

/* BitFieldStreamer */
BitFieldStreamer::BitFieldStreamer(int streamSize) : stream(streamSize)
{

}

/* ID BIT_SIZE STORAGE */
BitFieldStreamer::BitFieldStreamer(int streamSize,
    std::vector<std::tuple<int,int,WORD_TYPE*>> const & sizes) :
    stream(streamSize), bitFields()
{
    for(auto const & it : sizes)
    {
        bitFields.emplace(std::piecewise_construct,
            std::forward_as_tuple(std::get<0>(it)),
            std::forward_as_tuple(std::get<1>(it),std::get<2>(it)));
    }
}

