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
        BitFieldStreamer(std::shared_ptr<BitFieldStreamerWrapper>);
        BitFieldStreamer(std::shared_ptr<BitFieldStreamerWrapper>,
            std::vector<BitField> const &);
        BitFieldStreamer(int,WORD_TYPE*);
        BitFieldStreamer(int,WORD_TYPE*,
            std::vector<BitField> const &);
        BitFieldStreamer(BitFieldStreamer const &) = default;
        ~BitFieldStreamer() = default;
        BitField const & getBitField(int) const; 
        void writeToStream(void);
        void readFromStream(void);
        void resetPositionStream(void);
    private:
        void calculateBitSize(void);
        int totalBits;
        std::shared_ptr<BitFieldStreamerWrapper> stream;
        std::vector<BitField> bitFields;
};

#endif