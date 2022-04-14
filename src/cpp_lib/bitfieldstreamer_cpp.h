#ifndef BITFIELDSTREAMER_CPP_H
#define BITFIELDSTREAMER_CPP_H

#include <memory>
#include <vector>
#include "bitfieldstreamer_wrapper_cpp.h"
#include <map>
#include <tuple>

/* Class of a bitfield declaration */
class BitField
{
    public:
        BitField(void);
        BitField(int bitSize,WORD_TYPE*);
        BitField(BitField const &);
        BitField(BitField &&);
        ~BitField() = default;
        void operator=(BitField const &);
        WORD_TYPE* getStorage() const;
        WORD_TYPE getData() const;
        int getBitSize() const;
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
        BitFieldStreamer(int streamSize,
            std::vector<std::tuple<int,BitField>> const &);
        BitFieldStreamer(BitFieldStreamer const &) = default;
        ~BitFieldStreamer() = default;
        BitField const & getBitField(int) const; 
    private:
        BitFieldStreamerWrapper stream;
        std::map<int,BitField> bitFields;
};

#endif