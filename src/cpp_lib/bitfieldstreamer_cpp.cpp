#include "bitfieldstreamer_cpp.h"
#include <cstring>

/* BitField */
BitField::BitField(int bitSize) : bitSize(bitSize),
    storage(std::make_unique<WORD_TYPE>(calculateBytes(bitSize))) 
{

}

/* BitField */
BitField::BitField(BitField const & source) : bitSize(source.bitSize),
    storage(std::make_unique<WORD_TYPE>(calculateBytes(bitSize))) 
{
    std::memcpy(this->storage.get(),source.storage.get(),
        calculateBytes(bitSize));
}

/* BitField */
BitField::BitField(BitField && source) : bitSize(source.bitSize),
    storage(std::move(source.storage)) 
{

}

/* BitFieldStreamer */
BitFieldStreamer::BitFieldStreamer()
{

}

BitFieldStreamer::BitFieldStreamer(std::vector<int> const & sizes)
{
    bitFields.reserve(sizes.size());
    for(int it : sizes)
    {
        bitFields.emplace_back(it);
    }
}

