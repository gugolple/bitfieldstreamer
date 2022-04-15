#include "bitfieldstreamer_cpp.h"
#include <cstring>
#include <stdio.h>
#include <utility>

/* BitField */
BitField::BitField(void):bitSize(0), storage(nullptr){}

BitField::BitField(int bitSize, WORD_TYPE* storage) : bitSize(bitSize),
    storage(storage) { }

BitField::BitField(BitField const & source) : bitSize(source.bitSize),
    storage(source.storage) { }

BitField::BitField(BitField && source) : bitSize(source.bitSize),
    storage(source.storage) { }

void BitField::operator=(BitField const & source)
{
    *this = source;
}

WORD_TYPE* BitField::getStorage() const
{
    return storage;
}

WORD_TYPE BitField::getData() const
{
    return *storage;
}

int BitField::getBitSize() const
{
    return bitSize;
}

/* BitFieldStreamer */
BitFieldStreamer::BitFieldStreamer(
    std::shared_ptr<BitFieldStreamerWrapper> stream) :
    stream(stream), bitFields()
{
    calculateBitSize();
}

/* ID BIT_SIZE STORAGE */
BitFieldStreamer::BitFieldStreamer(
    std::shared_ptr<BitFieldStreamerWrapper> stream,
    std::vector<BitField> const & sizes) :
    stream(stream), bitFields(sizes)
{
    calculateBitSize();
}

BitFieldStreamer::BitFieldStreamer(int size,WORD_TYPE* buffer):BitFieldStreamer(
    std::make_shared<BitFieldStreamerWrapper>(size,buffer)) 
{}
BitFieldStreamer::BitFieldStreamer(int size,WORD_TYPE* buffer,
            std::vector<BitField> const & sizes):BitFieldStreamer(
    std::make_shared<BitFieldStreamerWrapper>(size,buffer),sizes)
{}

void BitFieldStreamer::writeToStream(void)
{
    for(auto const & it : bitFields)
    {
        stream->writeBuffer(it.getBitSize(),it.getStorage());
    }
}

void BitFieldStreamer::readFromStream(void)
{
    for(auto const & it : bitFields)
    {
        stream->readBits(it.getBitSize(),it.getStorage());
    }
}

void BitFieldStreamer::resetPositionStream(void)
{
    auto res = stream->resetPosition();
    printf("resetPosition %d\n",res);
}

void BitFieldStreamer::calculateBitSize(void)
{
    totalBits = 0;
    for(auto const & it : bitFields)
    {
        totalBits+=it.getBitSize();
    }
}